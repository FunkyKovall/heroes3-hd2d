# Our changes to Heroes III HD-2D (hello-trace.com)

> **Important for 4K monitors.** In 3D, towns fill the whole screen, so buildings look huge on 4K. These changes let you shrink the town and keep the building windows and army panel readable.

Date: 2026-12-27. Upstream: `flamacore/heroes3-hd2d` (MIT licence). Author of the mod: flamacore. Author of these changes: hello-trace.com.

## Version
0.1.14.1, based on upstream 0.1.14. Reported working on a clean installation.

## Town settings (Ctrl+O > Towns)
- **Town size** (`town_size`, 0.4-1, default 1): the town screen is drawn smaller and centred in a black frame.
- **Window and panel size** (`town_ui`, 1-2.5, default 1): enlarges the building windows and the army panel, limited so that a window stays on the screen. They do not shrink with the town.
- Mouse coordinates are mapped back to the full picture. While a window is open, clicks outside it are ignored. A click in the black frame is moved to the edge of the picture.
- The mod's own menu keeps its size.

Files: `config.h`, `config.cpp`, `gfx.cpp` (including the shader, `u_hole`), `input.cpp`, `town.cpp`, `scene.h`, `version.h`.

## Build and install
Visual Studio 2022 Community, run `build.bat`; the result is `build\ddraw.dll`. LNK4099 warnings (no PDB for GLEW) can be ignored.
Close the game, then copy `ddraw.dll` into the game folder. With 0.1.14 use `h3rt.exe` and the forwarder DLL from the same release.
To go back, restore the original `ddraw.dll` from the author's release.

## Tests
- [x] Builds.
- [x] 0.1.14.1 works in the game (user's report).
- [ ] Each function checked separately (scaled windows, clicks in every dialog, right-click popups).
- [ ] The tests in `tools` and `src/test.cpp`: not run.

