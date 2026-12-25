# Era 1 opening, playable in a browser

The first two missions of era 1, *First Light* (E1-M01) and *The Cold Night* (E1-M02), as a 3D prototype that runs without Unreal. It exists to try the rules, the pacing and the mood before the Unreal version.

| File | Contents |
|---|---|
| `land.js`, `land.mjs` | The real ground, and the script that fetches it (see below) |
| `world.js` | The valley: ground, river, crag, hollow, things to gather, collisions. No drawing |
| `game.js` | The rules: needs, gathering, shelter, wind, the hyena pack, falling and checkpoints. No drawing |
| `view.js` | Everything seen, with three.js |
| `audio.js` | Every sound, synthesized |
| `sky.mjs` | Draws `menu.jpg`, the black hole behind the main screen, by following light around it |
| `index.html` | Menu, screen texts, controls, short films, saving |

The Immortal is built by [`character/web/body.js`](../../character/web/body.js), and the Characters screen is the whole editor of
[`character/web`](../../character/web/index.html), placed in the page by `build.mjs`.

## The place

A bend of the river Vézère near La Madeleine, in the Dordogne (France), at true scale with north to the north. The
playable part is 520 × 520 m, one height every 2.6 m; around it the real hills are drawn to 3 km. Heights are from IGN,
RGE ALTI, under the Licence Ouverte Etalab 2.0, which asks for the source to be named (it is, in Settings).
The river bed, the mud, the plants and the crag with the hollow are ours: the data holds only the bare ground.

    node build.mjs    # writes dist/first-light.html, one file
    node check.mjs    # bots play both missions: careful, careless and idle
