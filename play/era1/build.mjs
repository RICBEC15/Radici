// Joins the page, the rules, the drawing and the character editor's body into dist/first-light.html, one file that
// opens in a browser. Usage: node play/era1/build.mjs
import { mkdirSync, readFileSync, writeFileSync } from "node:fs";
import { dirname, join } from "node:path";
import { fileURLToPath } from "node:url";

const here = dirname(fileURLToPath(import.meta.url)), read = (path) => readFileSync(join(here, path), "utf8");
let page = read("index.html");
const parts = { PARAMS: JSON.stringify(JSON.parse(read("../../data/character/params.json"))), BODY: read("../../character/web/body.js"), LAND: read("land.js"), WORLD: read("world.js"), GAME: read("game.js"), AUDIO: read("audio.js"), VIEW: read("view.js"), EDITOR: JSON.stringify(read("../../character/web/index.html")).replaceAll("<", "\\u003c"), SKY: `data:image/jpeg;base64,${readFileSync(join(here, "menu.jpg")).toString("base64")}` };
for (const [name, text] of Object.entries(parts)) {
  const mark = `/*${name}*/`;
  if (page.split(mark).length !== 2) throw new Error(`index.html must contain ${mark} exactly once`);
  if (/<\/script/i.test(text)) throw new Error(`${name} would close its script element`);
  page = page.replace(mark, () => text);
}
mkdirSync(join(here, "dist"), { recursive: true });
writeFileSync(join(here, "dist/first-light.html"), page);
console.log(`dist/first-light.html, ${Math.round(page.length / 1024)} KB`);
