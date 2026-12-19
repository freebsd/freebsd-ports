// Print a zsh completion function for the paseo CLI, generated from its
// commander definition.  Usage: node gen-zsh-completion.mjs <cli dist dir>
import { EventEmitter } from "node:events";
import path from "node:path";
import { pathToFileURL } from "node:url";

const dist = path.resolve(process.argv[2]);
const { runCli } = await import(pathToFileURL(path.join(dist, "run.js")).href);

// The CLI loads only the command it runs: ask for each top-level command's
// help and take the command from commander's "beforeAllHelp" event.  The
// stub program the CLI uses to find the command name sets its own
// formatHelp; let its help events through.
let found;
const realEmit = EventEmitter.prototype.emit;
EventEmitter.prototype.emit = function (event, context) {
  if (event !== "beforeAllHelp" || context.command.configureHelp().formatHelp)
    return realEmit.apply(this, arguments);
  found = context.command;
  throw new Error("stop before the help is printed");
};
process.exit = (code) => { throw new Error(`unexpected exit ${code}`); };
async function load(...names) {
  const { write } = process.stderr;
  process.stderr.write = () => true; // hide runCli()'s report of the abort
  found = undefined;
  try {
    await runCli([...names, "--help"]);
  } finally {
    process.stderr.write = write;
  }
  if (found?.name() !== (names.at(-1) ?? "paseo")) throw new Error(`cannot load paseo ${names.join(" ")}`);
  return found;
}
// Subcommands can be loaded lazily too (e.g. "daemon start"): load each
// one that has neither an action nor subcommands of its own.
async function loadTree(cmd, names) {
  for (const [i, c] of cmd.commands.entries()) {
    if (c._hidden) continue;
    const sub = [...names, c.name()];
    if (!c._actionHandler && !c.commands.length) cmd.commands[i] = await load(...sub);
    await loadTree(cmd.commands[i], sub);
  }
}
const program = await load();
for (const [i, c] of program.commands.entries())
  if (!c._hidden) program.commands[i] = await load(c.name());
await loadTree(program, []);

const oneLine = (s) => (s || "").replace(/\s+/g, " ").trim();
const q = (s) => oneLine(s).replace(/\\/g, "\\\\").replace(/'/g, "'\\''").replace(/:/g, "\\:")
  .replace(/\[/g, "\\[").replace(/\]/g, "\\]");
const qd = (s) => oneLine(s).replace(/'/g, "'\\''").replace(/:/g, "\\:");
const fn = (names) => "_paseo" + names.map((n) => "_" + n.replace(/[^A-Za-z0-9]/g, "_")).join("");

// Completion action for an argument, from its name or its choices.
function action(name, choices) {
  if (choices) return `(${choices.map(q).join(" ")})`;
  if (/(^|[-_])(dir|directory|cwd|folder)$/i.test(name)) return "_files -/";
  if (/(^|[-_])(path|file|filename)$/i.test(name)) return "_files";
  return " ";
}

function optionSpecs(cmd) {
  const specs = [];
  let ownHelp = false;
  for (const o of cmd.options) {
    if (o.hidden) continue;
    if (o.short === "-h" || o.long === "--help") ownHelp = true;
    const takesArg = o.required || o.optional;
    const repeatable = o.variadic || Array.isArray(o.defaultValue);
    // "--name=" takes the argument either after "=" or as the next word.
    const flags = [o.short, o.long && takesArg ? `${o.long}=` : o.long].filter(Boolean);
    const desc = q(o.description);
    const argName = (o.flags.match(/[<[]([^>\]]+?)(\.\.\.)?[>\]]/) || [, "value"])[1];
    // --cwd <path> and --dir <path> name a directory.
    const actName = /^--(cwd|dir|directory|folder)$/.test(o.long) ? "dir" : argName;
    const arg = takesArg
      ? `${o.optional ? "::" : ":"}${q(argName)}:${action(actName, o.argChoices)}`
      : "";
    const plain = [o.short, o.long].filter(Boolean);
    const excl = repeatable ? "*" : plain.length > 1 ? `(${plain.join(" ")})` : "";
    const names = flags.length > 1 ? `{${flags.join(",")}}` : flags[0];
    specs.push(flags.length > 1
      ? `'${excl}'${names}'[${desc}]${arg}'`
      : `'${excl}${names}[${desc}]${arg}'`);
  }
  if (!ownHelp) specs.push("'(- *)'{-h,--help}'[display help for command]'");
  return specs;
}

const out = ["#compdef paseo", "", "# Generated from the paseo CLI's commander definition.", ""];
const seen = new Map();
const stubs = [];
function emit(cmd, names) {
  const where = ["paseo", ...names].join(" ");
  const name = fn(names);
  if (seen.has(name)) throw new Error(`${where} and ${seen.get(name)} both map to ${name}`);
  seen.set(name, where);
  const subs = cmd.commands.filter((c) => !c._hidden && c.name() !== "help");
  const lines = [`${name}() {`];
  if (subs.length) {
    if (cmd.registeredArguments.length)
      throw new Error(`${where} has both subcommands and arguments, which this generator does not handle`);
    lines.push("  local curcontext=\"$curcontext\" state line ret=1", "  typeset -A opt_args");
    lines.push("  _arguments -C \\");
    for (const s of optionSpecs(cmd)) lines.push(`    ${s} \\`);
    lines.push("    '1: :->cmds' \\", "    '*:: :->args' && ret=0", "  case $state in", "    cmds)");
    lines.push("      local -a cmds", "      cmds=(");
    for (const c of subs) {
      for (const n of [c.name(), ...c.aliases()]) lines.push(`        '${n}:${qd(c.description())}'`);
    }
    lines.push("      )", "      _describe -t commands 'paseo command' cmds && ret=0", "      ;;", "    args)", "      case $line[1] in");
    for (const c of subs) {
      lines.push(`        ${[c.name(), ...c.aliases()].join("|")}) ${fn([...names, c.name()])} && ret=0 ;;`);
    }
    lines.push("      esac", "      ;;", "  esac", "  return ret", "}", "");
  } else {
    if (!cmd._actionHandler) stubs.push(where);
    lines.push("  _arguments \\");
    for (const s of optionSpecs(cmd)) lines.push(`    ${s} \\`);
    for (const [i, a] of cmd.registeredArguments.entries()) {
      // "*::" would change $words rather than mark the argument optional.
      const pos = a.variadic ? "*:" : `${i + 1}${a.required ? ":" : "::"}`;
      lines.push(`    '${pos}${q(a.name())}:${action(a.name(), a.argChoices)}' \\`);
    }
    lines[lines.length - 1] = lines[lines.length - 1].replace(/ \\$/, "");
    lines.push("}", "");
  }
  out.push(...lines);
  for (const c of subs) emit(c, [...names, c.name()]);
}
emit(program, []);
// Fail the build rather than ship a near-empty completion; a command that
// was not loaded has no action.
if (!program.commands.some((c) => c.name() === "daemon") || seen.size < 20 || stubs.length > 3)
  throw new Error(`${seen.size} commands found, not loaded: ${stubs.join(", ")}; has the CLI changed?`);
out.push('_paseo "$@"', "");
process.stdout.write(out.join("\n"));
