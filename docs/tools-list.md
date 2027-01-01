# Tools list: every program needed to make Radici

Checked on 2026-12-07; Unreal and its compiler checked again on 2027-01-01, when the project moved to 5.9. Everything is for a Windows PC that meets the hardware section at the end. Versions move: when a newer hotfix of the same version appears (for example 5.9.1), take it; do **not** jump to a new major version (5.10, a new Visual Studio) without checking with Claude first.

Legend: **Now** = install before the first Unreal build. **Later** = install only when the phase that needs it starts; Claude will say when.

## 1. Install now

| # | Program | Version | What it is for | Cost |
|---|---|---|---|---|
| 1 | **Epic Games Launcher** | latest | Downloads and updates Unreal Engine | Free |
| 2 | **Unreal Engine** | **5.9** (5.9.0 on 2027-01-01). The models and materials in `Radici/Content` were saved with 5.9, so 5.8 cannot open them | The game engine: graphics, physics, animation, audio (MetaSounds), the character editors | Free; Epic takes 5% only on revenue above $1M per game, and Radici is free |
| 3 | **Visual Studio Community 2026** | 18.x, with the **MSVC Build Tools v14.50** component | Compiles the C++ code of the game. Workloads: *Game development with C++* (tick *Unreal Engine installer*) and *Desktop development with C++* (tick the latest *Windows 11 SDK*). In *Individual components* also tick *MSVC Build Tools for x64/x86 (v14.50)* | Free |
| 4 | **GitHub Desktop** | latest | Downloads the project from GitHub and sends back changes with clicks. It includes Git and Git LFS (needed for big 3D files) | Free |
| 5 | **Graphics driver** | latest | NVIDIA cards: *NVIDIA Studio Driver* (via the NVIDIA App). AMD cards: *AMD Software: Adrenalin Edition*. Old integrated graphics: Windows Update | Free |

Why the v14.50 compiler: Unreal 5.9 asks for MSVC 14.50 (Visual Studio 2026) or 14.44 (Visual Studio 2022 17.14), and refuses 14.51, the default from Visual Studio 18.6, because it makes wrong code (the list is in the engine, `Engine/Config/Windows/Windows_SDK.json`). So install 14.50 alongside it. Either of the two is fine: the build of 2027-01-01 was made and tested with Visual Studio 2022 and 14.44. Unreal picks the right one by itself and writes it at the start of the build log.

Already installed: **Ollama** (drafting text such as character backstories during development) and **Node.js** (content scripts in `tools/`).

## 2. Install later, when the phase starts

| # | Program | When | What it is for | Cost |
|---|---|---|---|---|
| 6 | **Blender** (5.3, latest) | When modeling the base bodies, the elf and the first props | 3D modeling, sculpting, rigging, animation of original assets | Free |
| 7 | **Krita** | With Blender | Painting textures and concept art | Free |
| 8 | **Material Maker** + **ArmorPaint** | With Blender | Original materials and painting textures directly on 3D models. Alternative: *Substance 3D Painter* (industry standard, paid subscription) | Free (ArmorPaint: small one-time fee for the ready-made build, free if compiled) |
| 9 | **CMake** (3.28 or newer) | Only to build and test the simulation core outside Unreal | Builds the `sim/` code and its tests | Free |
| 10 | **Python 3.12** + **PyTorch** (CUDA build) + **ONNX** | When training the photo-to-character model | Trains the AI that turns a photo into slider values; the result runs in the game through Unreal NNE | Free |
| 11 | **Audacity** or **Reaper** | When sound and voice work starts | Editing sound effects and voice lines | Audacity free; Reaper $60 personal license after 60-day trial |
| 12 | **Steamworks account + Steamworks SDK** (1.65 or newer) | Before Early Access | Steam store page, achievements, cloud saves, uploading builds. Unreal includes a Steam plugin; the SDK is downloaded from the Steamworks site | $100 Steam Direct fee per game (one time) |

## 3. Only for the macOS version

| Program | What it is for | Cost |
|---|---|---|
| A Mac with Apple Silicon + **Xcode** (the version Epic lists for 5.9) | Building and testing the macOS version | Xcode free; the Mac is hardware |
| **Apple Developer Program** | Signing and notarizing the Mac build so it opens without warnings | $99 per year |

## 4. Not needed

- **Consoles** (PlayStation, Xbox, Switch): deferred; their SDKs require approval from Sony, Microsoft, Nintendo.
- **MetaHuman, Quixel Megascans, Marketplace/Fab asset packs**: not used, because every asset must be original.
- **Perforce**: Git + LFS on GitHub is enough for one person.
- **Shipping an LLM to players**: Ollama is used only during development.

## Hardware needed to run the Unreal editor

Epic's recommendation for Unreal 5 on Windows: quad-core CPU at 2.5 GHz or faster, 32 GB RAM, a DirectX 12 graphics card with 8 GB VRAM or more. Radici's graphics (Lumen, Nanite, virtual shadow maps) need at least an AMD Radeon RX 6000, NVIDIA RTX 2000 or Intel Arc A-series card. The RTX 4090 is the graphics target. Plan for at least 200 GB free on a fast SSD.

Laptops with integrated graphics (for example AMD A8 with Radeon R5) cannot run the editor usefully. On such a PC, the tools above can stay installed for when a suitable PC is available.

## Sources

- [Unreal Engine 5.8 released](https://forums.unrealengine.com/t/unreal-engine-5-8-released/2729274), [5.8.4 hotfix](https://forums.unrealengine.com/t/5-8-4-hotfix-released/2842775)
- [MSVC 14.51 is the default from VS 18.6](https://devblogs.microsoft.com/cppblog/msvc-version-1451-available/)
- [MSVC 14.51 breaks UE 5.8 (Epic recommends 14.44 or 14.50)](https://forums.unrealengine.com/t/msvc-removes-hash-map-in-14-51/2743134)
- [Setting up Visual Studio for Unreal (5.8: VS 2026 recommended, MSVC 14.50)](https://dev.epicgames.com/documentation/en-us/unreal-engine/setting-up-visual-studio-development-environment-for-cplusplus-projects-in-unreal-engine)
- [Blender 5.3 released](https://www.gamingonlinux.com/2026/11/the-incredible-open-source-3d-creation-suite-blender-5-3-is-out-with-vulkan-by-default/)
- [Steamworks SDK](https://partner.steamgames.com/doc/sdk), [SDK 1.65](https://gamedev.net/news/4663-steamworks-sdk-165-has-been-released/)
- [Unreal Engine hardware and software specifications](https://dev.epicgames.com/documentation/unreal-engine/hardware-and-software-specifications-for-unreal-engine)
- [Git LFS and GitHub Desktop](https://docs.github.com/en/desktop/configuring-and-customizing-github-desktop/about-git-large-file-storage-and-github-desktop)
