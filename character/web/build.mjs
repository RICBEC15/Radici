// Joins index.html, body.js and data/character/params.json into dist/character-editor.html, one
// file that opens by itself in a browser. Usage: node character/web/build.mjs
import { mkdirSync, readFileSync, writeFileSync } from "node:fs";
import { dirname, join } from "node:path";
import { fileURLToPath } from "node:url";

const here = dirname(fileURLToPath(import.meta.url));
const read = (path) => readFileSync(join(here, path), "utf8");
let page = read("index.html");
for (const [mark, text] of [["/*PARAMS*/", JSON.stringify(JSON.parse(read("../../data/character/params.json")))], ["/*BODY*/", read("body.js")]]) {
  if (page.split(mark).length !== 2) throw new Error(`index.html must contain ${mark} exactly once`);
  if (/<\/script/i.test(text)) throw new Error("the inlined text would close its script element");
  page = page.replace(mark, () => text);
}
mkdirSync(join(here, "dist"), { recursive: true });
writeFileSync(join(here, "dist/character-editor.html"), page);
console.log(`dist/character-editor.html, ${Math.round(page.length / 1024)} KB`);
