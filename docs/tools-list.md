# Tools list: every program needed to make Radici

Checked on 2026-12-07. Everything is for a Windows PC with an RTX 4090 unless noted. Versions move: when a newer hotfix of the same version appears (for example 5.8.5), take it; do **not** jump to a new major version (5.9, a new Visual Studio) without checking with Claude first.

Legend: **Now** = install before the first Unreal build. **Later** = install only when the phase that needs it starts; Claude will say when.

## 1. Install now

| # | Program | Version | What it is for | Cost |
|---|---|---|---|---|
| 1 | **Epic Games Launcher** | latest | Downloads and updates Unreal Engine | Free |
| 2 | **Unreal Engine** | **5.8** (latest hotfix, 5.8.4 on 2026-12-07) | The game engine: graphics, physics, animation, audio (MetaSounds), the character editors | Free; Epic takes 5% only on revenue above $1M per game, and Radici is free |
| 3 | **Visual Studio Community 2026** | 18.x, with the **MSVC Build Tools v14.50** component | Compiles the C++ code of the game. Workloads: *Game development with C++* (tick *Unreal Engine installer*) and *Desktop development with C++* (tick the latest *Windows 11 SDK*). In *Individual components* also tick *MSVC Build Tools for x64/x86 (v14.50)* | Free |
| 4 | **GitHub Desktop** | latest | Downloads the project from GitHub and sends back changes with clicks. It includes Git and Git LFS (needed for big 3D files) | Free |
| 5 | **NVIDIA Studio Driver** | latest | Stable graphics driver for Unreal and Blender on the 4090 | Free |

Why the v14.50 compiler: Epic recommends Visual Studio 2026 with MSVC 14.50 for Unreal 5.8 (14.50 is the toolset 5.8 was mastered with). From Visual Studio 18.6 the default compiler is 14.51, which fails to compile Unreal 5.8 (a header was removed) and Epic did not fix it in 5.8 hotfixes. So install 14.50 alongside it. At the first Unreal build Claude pins the build to 14.50 (and checks it is the one used). Visual Studio 2022 17.14 (MSVC 14.44) also works if ever needed.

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
| A Mac with Apple Silicon + **Xcode** (the version Epic lists for 5.8) | Building and testing the macOS version | Xcode free; the Mac is hardware |
| **Apple Developer Program** | Signing and notarizing the Mac build so it opens without warnings | $99 per year |

## 4. Not needed

- **Consoles** (PlayStation, Xbox, Switch): deferred; their SDKs require approval from Sony, Microsoft, Nintendo.
- **MetaHuman, Quixel Megascans, Marketplace/Fab asset packs**: not used, because every asset must be original.
- **Perforce**: Git + LFS on GitHub is enough for one person.
- **Shipping an LLM to players**: Ollama is used only during development.

## Hardware reminder

RTX 4090 (target), 64 GB RAM, fast NVMe SSD of 2 TB or more. Plan for at least 200 GB free for Unreal 5.8, Visual Studio and the project together.

## Sources

- [Unreal Engine 5.8 released](https://forums.unrealengine.com/t/unreal-engine-5-8-released/2729274), [5.8.4 hotfix](https://forums.unrealengine.com/t/5-8-4-hotfix-released/2842775)
- [MSVC 14.51 is the default from VS 18.6](https://devblogs.microsoft.com/cppblog/msvc-version-1451-available/)
- [MSVC 14.51 breaks UE 5.8 (Epic recommends 14.44 or 14.50)](https://forums.unrealengine.com/t/msvc-removes-hash-map-in-14-51/2743134)
- [Setting up Visual Studio for Unreal (5.8: VS 2026 recommended, MSVC 14.50)](https://dev.epicgames.com/documentation/en-us/unreal-engine/setting-up-visual-studio-development-environment-for-cplusplus-projects-in-unreal-engine)
- [Blender 5.3 released](https://www.gamingonlinux.com/2026/11/the-incredible-open-source-3d-creation-suite-blender-5-3-is-out-with-vulkan-by-default/)
- [Steamworks SDK](https://partner.steamgames.com/doc/sdk), [SDK 1.65](https://gamedev.net/news/4663-steamworks-sdk-165-has-been-released/)
- [Git LFS and GitHub Desktop](https://docs.github.com/en/desktop/configuring-and-customizing-github-desktop/about-git-large-file-storage-and-github-desktop)
