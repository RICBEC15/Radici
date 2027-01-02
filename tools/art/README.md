# Art tools: models, textures and sounds of the first era

Everything the opening shows and plays is made here, from numbers only: no photos, no recordings, no bought or downloaded assets. The scripts are the source; the files in `Radici/Content/Era1` are their result, ready for the game and kept in Git LFS.

| Script | Makes | Runs in |
|---|---|---|
| `make_nature.py` | Stones, grass, bushes, reeds, trees, tools, shelters, tracks (52 models) | Blender 5.3 |
| `make_creatures.py` | The people of the band, the children, the hyena: shape, clothes, hair, skeleton | Blender 5.3 |
| `make_textures.py` | The grain of stone, wood, hide, soil, water, clouds and stars | Python 3 with numpy and Pillow |
| `make_sounds.py` | Wind, water, steps, voices, animals, the music (88 sounds) | Python 3 with numpy |
| `import_to_unreal.py` | Brings all of it into the project and builds the materials | Unreal 5.9 |
| `shapes.py` | What the two Blender scripts share | |

The player's body is not here: it comes from the character editor (`character/`), and the game cuts the clothes around it (`RadiciCharacter.cpp` and the files next to it). Saelith, who shares the editor, is made the same way. That body builder is for adults only, so the children are models of their own.

## Changing something

From the folder of the repository, in PowerShell. `Radici/Saved/Art` is only a place to work in; Git ignores it.

```powershell
$blender = "C:\Program Files\Blender Foundation\Blender 5.3\blender.exe"
$unreal = "C:\Program Files\Epic Games\UE_5.9\Engine\Binaries\Win64\UnrealEditor-Cmd.exe"

& $blender --background --factory-startup --python tools/art/make_nature.py -- --out Radici/Saved/Art/Models --only Rock1
& $blender --background --factory-startup --python tools/art/make_creatures.py -- --out Radici/Saved/Art/Creatures
python tools/art/make_textures.py --out Radici/Saved/Art/Textures
python tools/art/make_sounds.py --out Radici/Saved/Art/Sounds --only hyena_

& $unreal "$PWD/Radici/Radici.uproject" -run=pythonscript -script="$PWD/tools/art/import_to_unreal.py --art $PWD/Radici/Saved/Art --only models sounds" -EnablePlugins=PythonScriptPlugin,EditorScriptingUtilities -unattended -AllowCommandletRendering
```

- `--only` takes the beginning of one or more names; without it a script makes everything.
- `--pictures DIR` (Blender scripts) and `--sheet FILE` (sounds) draw what was made, to check it without opening Unreal.
- The same script gives the same result on every PC: each model and sound has its own fixed seed.
- Close the Unreal editor before importing.

## Conventions

- Centimeters, origin on the ground, X is north (forward for people and animals), Z is up.
- Vertex colors hold the finished color. Their alpha says how loose a leaf is in the wind, how solid the edge of a mud patch is, or how much an eye shines at night.
- Names match the code: the mission stage (`RadiciMissionStage.cpp`) asks for models and sounds by name, and says in the log which one is missing.
- A sound with variants ends in `_1`, `_2`...: the game never plays the same one twice in a row. Names that start with `amb_` are loops.
- Skeletons use the joint names of `RadiciPuppet.h`; there are no recorded animations.
