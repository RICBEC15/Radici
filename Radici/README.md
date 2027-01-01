# Radici, the Unreal project

The game itself, in Unreal Engine 5 (C++). For now it holds the **character editor** for the Immortal and
for Saelith, the elf (design doc section 9, architecture doc section 12), and the **first five missions** of
Era 1 with their opening film.

## Open it (Windows)

1. Install what the [architecture doc, section 1](../docs/02-technical-architecture.md#what-riccardo-must-install-windows-pc)
   lists: Unreal Engine 5.8 from the Epic Games Launcher and Visual Studio 2022 with "Game development with C++".
2. Clone this repository (GitHub Desktop works).
3. Double-click `Radici/Radici.uproject`. Unreal asks to build the missing `Radici` module: answer **Yes**.
   The first build takes a few minutes, and the first launch compiles shaders for a while longer.
4. When the editor is open, press **Play** (or Alt+P).

If Unreal says the module could not be built, open the project folder, right-click `Radici.uproject`,
choose *Generate Visual Studio project files*, open `Radici.sln` and build `RadiciEditor`
(Development Editor, Win64): the error list shows what failed.

## The character editor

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

While a slider moves, the body is rebuilt as a quick 1 cm draft; when it rests it is rebuilt at 0.5 cm.

The body is a **placeholder**: a smooth figure made of simple shapes, in the engine's plain material.
The sculpted base bodies, the skin, eye and hair materials, and the morph targets (architecture doc
12.1 to 12.3) replace it later; the sliders, presets and limits stay.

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

- The player is the Immortal made in the character editor, in a hide tunic. Everything else is a placeholder
  made of the engine's basic shapes. There is no sound yet: films show what would be heard in brackets.
- Progress is saved at every checkpoint in `Saved/Story/story.radici`, the simulation's own save format. To start
  over, hold N in the pause menu (the old story is kept as `.bak`).
- The rules are in [`../sim`](../sim/README.md), the content in [`../data/missions/era1`](../data/missions/README.md):
  changing a text, a distance or a goal needs no C++.
- Unattended check, standalone: `UnrealEditor.exe Radici.uproject
  /Engine/Maps/Entry?game=/Script/Radici.RadiciMissionGameMode -game -RadiciAutoplay -RadiciSpeed=20
  -RadiciShots=<folder>`. The bot plays everything, takes a screenshot of every phase, and quits.

## How it is built

| File | What it does |
|---|---|
| `Source/Radici/RadiciCharacterEditorGameMode.*` | The game starts in the character editor (set in `Config/DefaultEngine.ini`) |
| `Source/Radici/RadiciCharacterEditorController.*` | Builds the stage, shows the panel, gives the mouse to the interface |
| `Source/Radici/RadiciCharacterStage.*` | The studio: floor, dome, four lights, camera, and the body on a turntable as a procedural mesh |
| `Source/Radici/RadiciCharacterEditorState.*` | The slider table, one preset per character, save and load, the view controls |
| `Source/Radici/SRadiciCharacterEditor.*` | The panel and the mouse area, in Slate |
| `Source/Radici/RadiciMissionGameMode.*`, `RadiciMissionController.*` | The story: film, mission, result, next; input, saving, hints |
| `Source/Radici/RadiciMissionStage.*` | The world of a mission, built at runtime from its script: ground, grass, things, people, sky, camera |
| `Source/Radici/SRadiciMissionHud.*`, `RadiciMissionView.h` | Goals, subtitles, prompts, choices, film bars and cards, in Slate |
| `Source/Radici/RadiciBodyMesh.*` | Turns a body from the character core into a mesh, for the editor and the missions |
| `Source/Radici/SimCore*.cpp` | Compile the simulation core in [`../sim`](../sim/README.md) into the module |
| `Source/Radici/CharacterCore*.cpp` | Compile the engine-independent core in [`../character`](../character/README.md) into the module |

The sliders, presets, adult-only limits and the body generator live in `character/`, plain C++ with
its own tests that run on GitHub for Windows, macOS and Linux. The editor reads the slider table from
`data/character/params.json` at the repository root, so the project must stay in this repository's
`Radici/` folder for now. Packaged builds will copy the table into the game later.

The editor has no map of its own yet: it builds its studio at runtime inside the engine's empty map
(`/Engine/Maps/Entry`).
