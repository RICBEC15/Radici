# Era 1 opening, playable in a browser

The first two missions of era 1, *First Light* (E1-M01) and *The Cold Night* (E1-M02), as a 3D prototype that runs without Unreal. It exists to try the rules, the pacing and the mood before the Unreal version.

| File | Contents |
|---|---|
| `world.js` | The valley: ground, river, crag, hollow, things to gather, collisions. No drawing |
| `game.js` | The rules: needs, gathering, shelter, wind, the hyena pack, falling and checkpoints. No drawing |
| `view.js` | Everything seen, with three.js |
| `audio.js` | Every sound, synthesized |
| `sky.mjs` | Draws `menu.jpg`, the black hole behind the main screen, by following light around it |
| `index.html` | Menu, screen texts, controls, short films, saving |

The Immortal is built by [`character/web/body.js`](../../character/web/body.js), so a code exported from the character editor works here.

    node build.mjs    # writes dist/first-light.html, one file
    node check.mjs    # bots play both missions: careful, careless and idle
