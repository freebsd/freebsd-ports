// Offline smoke tests against the staged deployment, not the build workspace.
const assert = require('node:assert/strict');
const { execFileSync } = require('node:child_process');
const { once } = require('node:events');
const fs = require('node:fs');
const { createRequire } = require('node:module');
const { tmpdir } = require('node:os');
const { dirname, resolve, join } = require('node:path');
const { test } = require('node:test');
const load = createRequire(resolve('package.json'));
const home = fs.mkdtempSync(join(tmpdir(), 'dsh-test-'));
process.env.HOME = process.env.DSH_HOME = home;
process.env.DSH_TELEMETRY_DISABLED = '1';
process.on('exit', () => fs.rmSync(home, { recursive: true, force: true }));

test('CLI version', () => {
  const version = execFileSync(process.argv[3], ['--version']);
  assert.equal(version.toString().trim(), load('./package.json').version);
});

test('official bundles see a released CLI, not a workspace checkout', () => {
  const { dependencies, devDependencies, version } = load('./package.json');
  for (const group of [dependencies, devDependencies ?? {}]) {
    for (const [name, spec] of Object.entries(group))
      assert.doesNotMatch(spec, /^(workspace|file|link):/, name);
  }
  assert.equal(dependencies['@deepseek-ai/dsh-hmr'], version);
  assert.equal(dependencies['@deepseek-ai/cordis'],
    '~' + load('./node_modules/@deepseek-ai/cordis/package.json').version);
});

test('optional bundles and Codex compose without installing profile packages', () => {
  const { initProfile, loadProfileDirectory, composeEntries } = load('@deepseek-ai/dsh-app-boot');
  const { OPTIONAL_BUNDLES, OFFICIAL_ON_DEMAND_CATALOG, PROFILE_TEMPLATES } = load('@deepseek-ai/dsh-official-bundles');
  const codex = '@deepseek-ai/dsh-subagent-codex';
  assert.ok(OFFICIAL_ON_DEMAND_CATALOG.some(entry => entry.packageName === codex));
  const bundles = [...OPTIONAL_BUNDLES, codex];
  const dir = join(home, 'profiles', 'optional');
  initProfile(dir, [...PROFILE_TEMPLATES.web.bundles, ...bundles]);
  const profile = loadProfileDirectory('dsh', dir, resolve('package.json'));
  assert.deepEqual(profile.skippedBundles, []);
  const entries = composeEntries(profile.layers.map(layer => layer.patches));
  for (const name of bundles)
    assert.ok(Object.hasOwn(load('./package.json').dependencies, name), name);
  assert.ok(entries.some(row => row.id === 'subagent-codex'));
  assert.ok(entries.some(row => row.id === 'tool-subagent-codex'));
  assert.ok(!fs.existsSync('node_modules/@anthropic-ai/claude-agent-sdk'));
  assert.ok(fs.existsSync('docs/upgrade-guide/README.md'));

  // Chat must not inherit tools registered by newly enabled plugins (rc.3).
  const chat = entries.find(row => row.id === 'preset-chat');
  const registry = chat.config.plugins.find(row => row.id === 'tool-registry-native');
  let root;
  load(registry.name).apply({ tools: { setRoot(r) { root = r; } } }, registry.config);
  for (const name of ['web_fetch', 'web_search', 'extra']) {
    root.register({ name, description: name, parameters: { type: 'object' }, execute() {},
      output: { schema: { type: 'object' }, render() {} } });
  }
  assert.deepEqual(root.getAll().map(t => t.name).sort(), ['web_fetch', 'web_search']);
  assert.equal(root.get('extra'), undefined);
});

test('codex delegates to the native CLI', async () => {
  // Stop at the managed spawn boundary: no installed CLI or credentials needed.
  let provider, argv;
  load('@deepseek-ai/dsh-subagent-codex').apply({
    subagents: { registerProvider(p) { provider = p; } },
    subprocess: { spawn(spec) { argv = spec.argv; throw new Error('offline probe'); } },
    logger: { warn() {} },
  }, { env: {}, disposeGraceMs: 3000 });
  await assert.rejects(provider.start({
    cwd: home, signal: AbortSignal.timeout(5000), prompt: [{ type: 'text', text: 'test' }],
  }));
  assert.equal(argv[0], join(dirname(process.argv[2]), 'codex'));
  assert.deepEqual(argv.slice(1), ['app-server', '--stdio']);
});

test('config dump resolves shipped profiles without activation', () => {
  const { parseEntryYaml } = load('@deepseek-ai/cordis-plugin-include');
  const options = { encoding: 'utf8', maxBuffer: 8 * 1024 * 1024, timeout: 120000 };
  for (const profile of ['web', 'sdk-preset']) {
    const config = parseEntryYaml(execFileSync(process.execPath, ['lib/bin.js', '--profile', profile, '--dump-config'], options));
    assert.ok(config.some(row => row.id === 'preset-standard'), profile);
  }
});

test('native profile resolution without --expose-internals', () => {
  const { getBindingInfo, requireBuiltin } = load('node-addon-require-builtin');
  assert.equal(getBindingInfo().bindingSource, 'local-build');
  assert.equal(getBindingInfo().platformPackageSuffix, `freebsd-${process.arch}`);
  const esm = requireBuiltin('internal/modules/esm/loader').getOrInitializeCascadedLoader();
  assert.equal(typeof esm.resolveSync, 'function');
  assert.equal(typeof requireBuiltin('internal/modules/esm/resolve').defaultResolve, 'function');
  assert.ok(requireBuiltin('internal/modules/esm/utils').getDefaultConditions().includes('import'));
  assert.equal(typeof requireBuiltin('internal/modules/cjs/loader').Module._resolveFilename, 'function');
  assert.ok(requireBuiltin('internal/modules/helpers').getCjsConditions().has('require'));
});

test('native sharp resizes a PNG', async () => {
  const sharp = load('sharp');
  const png = await sharp({ create: { width: 4, height: 4, channels: 3, background: 'red' } })
    .resize(2, 2).png().toBuffer();
  assert.equal((await sharp(png).metadata()).width, 2);
});

test('flock rejects a second writer', async t => {
  const { tryLockExclusive } = load('@deepseek-ai/node-addon-system/flock');
  const open = () => fs.openSync(join(home, 'lock'), 'a');
  const a = open(), b = open();
  t.after(() => { fs.closeSync(a); fs.closeSync(b); });
  await tryLockExclusive(a);
  await assert.rejects(tryLockExclusive(b), e => ['EAGAIN', 'EWOULDBLOCK'].includes(e.code));
});

test('Bash executes without a description but still asks the model for one', async t => {
  const { Context } = load('@deepseek-ai/cordis');
  const ctx = new Context();
  const subprocess = await ctx.plugin(load('@deepseek-ai/dsh-subprocess-local').default);
  const shell = await ctx.plugin(load('@deepseek-ai/dsh-bash-local').default, { cwd: home });
  t.after(async () => { await shell.dispose(); await subprocess.dispose(); });
  let tool;
  load('@deepseek-ai/dsh-tool-bash').apply({
    shell: ctx.shell, shellEnv: { collect: () => ({}) }, inject() {},
    systemPrompt: { getSectionOrder: () => 1, section() {} },
    tools: { register(def) { tool = def; } },
  }, { enableRunInBackground: false });
  assert.ok(tool.parameters.required.includes('description'));
  const exec = { signal: AbortSignal.timeout(15000) };
  const result = await tool.execute({ command: 'printf ok' }, exec);
  assert.equal(result.exitCode, 0);
  assert.equal(result.stdout.text, 'ok');
  await assert.rejects(tool.execute({ command: 'true', description: ' ' }, exec), /invalid description/);
});

test('PTY process identities and foreground groups ignore COLUMNS', { timeout: 10000 }, async t => {
  const { Context } = load('@deepseek-ai/cordis');
  const ctx = new Context();
  const subprocess = await ctx.plugin(load('@deepseek-ai/dsh-subprocess-local').default);
  const columns = process.env.COLUMNS;
  t.after(() => {
    if (columns === undefined) delete process.env.COLUMNS;
    else process.env.COLUMNS = columns;
    return subprocess.dispose();
  });
  process.env.COLUMNS = '80';
  const child = await ctx.subprocess.spawnTerminal({
    // Keep Bash and its child in the same foreground group until we send input.
    argv: [process.argv[2], '--noprofile', '--norc', '-c', '/bin/sh -c "echo ready; read line"; :'],
    cwd: home, cols: 80, rows: 24, terminalType: 'xterm-256color',
    shellActivity: true, graceMs: 1000, signal: t.signal,
  });
  await once(child.output, 'data', { signal: t.signal });
  process.env.COLUMNS = '32';
  assert.equal((await child.inspectActivity()).state, 'busy');
  process.env.COLUMNS = '1';
  assert.equal((await child.inspectForeground())?.processGroupId, child.pid);
  await child.write('\n');
  assert.equal((await child.done).exitCode, 0);
});

test('an empty PTY session becomes idle after Bash exits', { timeout: 10000 }, async t => {
  const { Context } = load('@deepseek-ai/cordis');
  const ctx = new Context();
  const subprocess = await ctx.plugin(load('@deepseek-ai/dsh-subprocess-local').default);
  t.after(() => subprocess.dispose());
  const child = await ctx.subprocess.spawnTerminal({
    argv: [process.argv[2], '--noprofile', '--norc', '-c', 'test -t 1'],
    cwd: home, cols: 80, rows: 24, terminalType: 'xterm-256color',
    shellActivity: true, graceMs: 1000, signal: t.signal,
  });
  child.output.resume();
  assert.equal((await child.done).exitCode, 0);
  assert.equal((await child.inspectActivity()).state, 'idle');
});

test('native addons load', () => {
  load('sharp');
  load('node-pty');
  load('./node_modules/@deepseek-ai/node-addon-system/bin/system.node');
});
