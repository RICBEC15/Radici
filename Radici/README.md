# Radici, the Unreal project

The game itself, in Unreal Engine 5 (C++). For now it holds the **character editor** for the Immortal and
for Saelith, the elf (design doc section 9, architecture doc section 12), and the **first five missions** of
Era 1 with their opening film.

## Open it (Windows)

1. Install what the [architecture doc, section 1](../docs/02-technical-architecture.md#what-riccardo-must-install-windows-pc)
   lists: Unreal Engine 5.9 from the Epic Games Launcher and Visual Studio 2022 or 2026 with "Game development with C++".
2. Clone this repository with GitHub Desktop, which also brings the models and sounds (Git LFS). With plain Git, run
   `git lfs install` first. Do not use *Download ZIP*: it leaves those files out.
3. Double-click `Radici/Radici.uproject`. Unreal asks to build the missing `Radici` module: answer **Yes**.
   The first build takes a few minutes, and the first launch compiles shaders for a while longer.
4. When the editor is open, press **Play** (or Alt+P).

If Unreal says the module could not be built, open the project folder, right-click `Radici.uproject`,
choose *Generate Visual Studio project files*, open `Radici.sln` and build `RadiciEditor`
(Development Editor, Win64): the error list shows what failed.

## The character editor

![The creation screen with the Immortal](../docs/images/creation-screen-immortal.png)

More pictures: [Saelith](../docs/images/creation-screen-saelith.png), [both faces](../docs/images/creation-screen-faces.png),
[both with all the sliders at their lowest, where they start, and at their highest](../docs/images/creation-screen-sliders.png).

- **The Immortal / Saelith, the elf**: switch character. Each keeps its own sliders while you switch.
- **Name**, then the sliders by group: overall, torso, arms and legs, head and neck, eyes, nose and
  mouth, colors, hair, the elf features and, after Ctrl+S, the intimate sliders. Every slider spans only the range allowed for that
  character, so no position gives a child-like body (design doc 9.1); the line under the buttons shows
  the proportion check the core's tests run.
- **Randomize**, **Reset**, **Save** and **Load**. Presets are JSON files in `Radici/Saved/Characters/`
  (`immortal.json`, `elf.json`), the format of architecture doc 12.4, including the permanent
  `fromPhoto` mark.
- **Content**: tick *I am 18 or older*, then choose the level of intimate scenes (Off, Fade, Explicit).
  Explicit stays greyed out until the box is ticked. The choice is not saved yet.
- **Ctrl+S**: shows or hides the hidden *Intimate* sliders at the bottom of the list (breast size for
  both, penis size for the Immortal). Needs the 18+ box.
- **Start story**: saves both characters and ends creation (the sliders lock; *Back to the editor*
  undoes it). **Play** on the card that appears opens the first mission.
- **Ctrl+D** after Start story: opens the intimate scene shortcut with Saelith, even before they meet.
  Only at Explicit, never with a character made from a photo. She is asked first and can say not now;
  either of you can stop, and Skip always works. The scene itself is not built yet: the card shows
  what happens. If Ctrl+S or Ctrl+D do nothing inside the Unreal Editor, run the game as *Standalone*.
- On the stage: drag with the mouse to turn the body and tilt the view, use the wheel to zoom from the
  whole body to the face, or press **Whole body** and **Face**.

Both characters look as in the missions: painted skin, eyes, hair and brows, hands with fingers, and hide
clothes cut to their measure. The Immortal has his beard, the tunic and the fur; Saelith a pale fringed
dress, a deer cape with a collar of winter fur, leg wraps and shoes. They stand at ease and breathe, on bare
earth in front of a dark wall. The code makes all of it from the sliders, so clothes and hair follow every one.

While a slider moves, the character is made again as a quick coarse draft; when it rests, as a fine one.
Both are made on other threads, so the screen never waits. The picture finds the quality this computer can
draw at a good pace, as in the missions (below).

Still to come: sculpted base bodies with morph targets, pores and wrinkles, faces that move (architecture
doc 12.1 to 12.3). The sliders, presets and limits stay.

Unattended check, standalone: `UnrealEditor.exe Radici.uproject -game -RadiciTour -RadiciShots=<folder>`. It
uses the screen like a player, with mouse and keys: it takes pictures of both characters (whole, from behind,
the face, from the side) with all the sliders where they start, at their lowest and at their highest, and two
while a slider moves, tries every button, looks whether each label can be read to the end, and quits. The log
says what worked, how many frames a second it drew, and how often the figure followed a dragged slider.
`-RadiciTour=<parts>`, with commas in between, does only some of it: `speed`, `immortal`, `elf`, `buttons`;
`each-immortal` and `each-elf` move one slider at a time. With `-RadiciAutoplay` it presses Play at the end and
the missions go on by themselves. It saves its characters in `Saved/Characters/Tour`, apart from yours.
Without a window (`-RenderOffscreen`) add `-ExecCmds="t.MaxFPS 20" -RadiciQuality=2`: there nothing else keeps
the game from running ahead of the graphics chip and then standing still until it has caught up.

## The missions

Film *Waking*, then First Light, The Cold Night, Tracks in the Mud, Gifts at the Stone and The Child in the Reeds.

| | Keyboard and mouse | Gamepad |
|---|---|---|
| Move, look | W A S D, mouse | sticks |
| Run, crouch | Shift, C (or hold Ctrl) | left trigger, B |
| Act | hold E | hold X |
| Answer | 1 2 3 | D-pad |
| Continue, skip a film | Enter | A |
| Pause, controls | P | Menu |

- The player is the Immortal made in the character editor, as he looks there. The people, the children, the hyenas,
  the plants, the tools and every sound are original, made by the scripts in
  [`../tools/art`](../tools/art/README.md). Films also say what is heard, in brackets, for who plays without sound.
- The time of day is the mission's own clock, 50 seconds for an hour: the sun, the moon, the frost, the birds and the
  crickets follow it.
- If a computer is too slow for the full picture, the game goes down one step at a time until it runs well; on a
  graphics chip inside the processor it starts two steps down. `-RadiciQuality=<0 to 4>` keeps one step (0 is the
  best).
- Progress is saved at every checkpoint in `Saved/Story/story.radici`, the simulation's own save format. To start
  over, hold N in the pause menu (the old story is kept as `.bak`).
- The rules are in [`../sim`](../sim/README.md), the content in [`../data/missions/era1`](../data/missions/README.md):
  changing a text, a distance or a goal needs no C++.
- Unattended check, standalone: `UnrealEditor.exe Radici.uproject
  /Engine/Maps/Entry?game=/Script/Radici.RadiciMissionGameMode -game -RadiciAutoplay -RadiciSpeed=20
  -RadiciShots=<folder>`. The bot plays everything, takes a screenshot of every phase, and quits. `-RadiciEvery=<seconds>`
  adds pictures in between. The log says how each mission ended and how many frames a second it ran at.

## How it is built

| File | What it does |
|---|---|
| `Source/Radici/RadiciCharacterEditorGameMode.*` | The game starts in the character editor (set in `Config/DefaultEngine.ini`) |
| `Source/Radici/RadiciCharacterEditorController.*` | Builds the stage, shows the panel, gives the mouse to the interface |
| `Source/Radici/RadiciCharacterStage.*` | The studio: earth, a dark wall, sun and sky, the camera, and the character on a turntable, made again on other threads when a slider moves |
| `Source/Radici/RadiciCharacterEditorState.*` | The slider table, one preset per character, save and load, the view controls |
| `Source/Radici/SRadiciCharacterEditor.*` | The panel and the mouse area, in Slate |
| `Source/Radici/RadiciCharacterEditorTour.*` | The unattended check of the character editor |
| `Source/Radici/RadiciMissionGameMode.*`, `RadiciMissionController.*` | The story: film, mission, result, next; input, saving, hints |
| `Source/Radici/RadiciMissionStage.*` | The world of a mission, built at runtime from its script: things, people and what they do, light by the hour, sounds, camera |
| `Source/Radici/RadiciLand.*`, `RadiciMeadow.*` | The shape of the ground, with its water and mud; the grass that grows around the camera |
| `Source/Radici/RadiciPuppet.*` | Movement without recorded animations: walk, run, crouch, dig, sit, lie, get up, for people and animals |
| `Source/Radici/RadiciFigure.*` | A person or an animal of the band's world: its model, moved by a puppet |
| `Source/Radici/RadiciCharacter.*`, `RadiciCharacterHands.cpp`, `RadiciCharacterClothes.cpp` | The Immortal and Saelith, in the editor and in the missions: body and hair from the character core, with hands, feet, clothes and fur made to measure, moved by a puppet |
| `Source/Radici/RadiciPaint.h` | The colors of skin, hide and fur, and how they are written on a mesh |
| `Source/Radici/RadiciQuality.*` | Picture quality, in the editor and in the missions: as high as the computer can draw at a good pace |
| `Source/Radici/Radici.cpp` | The game module. On a display where Windows enlarges everything, a game in a window grows as much |
| `Source/Radici/RadiciSounds.*`, `RadiciArt.*` | Sounds (loops, variants, distance); finding models, materials and sounds by name |
| `Content/Era1` | Models, textures, materials and sounds, made by [`../tools/art`](../tools/art/README.md) |
| `Source/Radici/SRadiciMissionHud.*`, `RadiciMissionView.h` | Goals, subtitles, prompts, choices, film bars and cards, in Slate |
| `Source/Radici/SimCore*.cpp` | Compile the simulation core in [`../sim`](../sim/README.md) into the module |
| `Source/Radici/CharacterCore*.cpp` | Compile the engine-independent core in [`../character`](../character/README.md) into the module |

The sliders, presets, adult-only limits and the body generator live in `character/`, plain C++ with
its own tests that run on GitHub for Windows, macOS and Linux. The editor reads the slider table from
`data/character/params.json` at the repository root, so the project must stay in this repository's
`Radici/` folder for now. Packaged builds will copy the table into the game later.

The editor has no map of its own yet: it builds its studio at runtime inside the engine's empty map
(`/Engine/Maps/Entry`).
