// Prints the directories of the given modules and their dependencies.
import fs from 'node:fs';
import path from 'node:path';

const root = process.cwd();
const seen = new Set();

function add(name, from) {
  for (let dir = from; ; dir = path.dirname(dir)) {
    const module = path.join(dir, 'node_modules', name);
    if (fs.existsSync(module)) {
      if (!seen.has(module)) {
        seen.add(module);
        const manifest = JSON.parse(fs.readFileSync(path.join(module, 'package.json')));
        Object.keys(manifest.dependencies ?? {})
          .filter((dependency) => !dependency.startsWith('@types/'))
          .forEach((dependency) => add(dependency, module));
      }
      return;
    }
    if (dir === root) {
      throw new Error(`${name} not found`);
    }
  }
}

process.argv.slice(2).forEach((name) => add(name, root));
[...seen].sort().forEach((module) => console.log(path.relative(root, module)));
