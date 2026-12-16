import { readdirSync, readFileSync, writeFileSync, mkdirSync } from "node:fs";
const [src, dst] = process.argv.slice(2);
mkdirSync(dst, { recursive: true });
for (const f of readdirSync(src).filter((n) => n.endsWith(".json"))) {
	const msgs = JSON.parse(readFileSync(`${src}/${f}`, "utf8"));
	const out = {};
	for (const id of Object.keys(msgs).sort()) out[id] = msgs[id].defaultMessage;
	writeFileSync(`${dst}/${f}`, `${JSON.stringify(out, null, 2)}\n`);
}
