# Heroes3D

**A modern renderer for _Heroes of Might and Magic III_, for _Complete_, _Horn of the Abyss_ and _Wake of Gods_: the adventure map, the battles and
every town as living 3D scenes, with sunlight, real shadows, moving water, ray tracing and DLSS. Every creature, hero, town and
map object is still the picture its artists painted.**

<p align="center">
  <img src="docs/media/hero.webp" alt="Flying over islands, a snowy Tower town, a lava land, a Fortress town lit by fires and a battle on lava" width="820">
</p>

<p align="center">
  <b><a href="https://github.com/flamacore/heroes3-hd2d/releases/latest/download/heroes3-hd2d-setup.exe">⬇ Download the installer</a></b><br>
  <sub>One small file. It finds your game, and takes everything out again if you change your mind.<br><b>Wake of Gods (ERA)?</b> There it is <a href="https://github.com/flamacore/heroes3-hd2d-era">a mod for the Mod Browser</a>.<br>On Linux, a Mac or Android? See <a href="#heroes3d-for-vcmi">Heroes3D for VCMI</a>.</sub>
</p>

## ❤️ Thank you, HotA Crew

This would not exist without the **[HotA Crew](https://h3hota.com)**. For well over a decade they have kept a game from
1999 growing: Cove, Factory and Bulwark, three whole towns that look as if they had been on the original disc, along with new campaigns,
heroes, creatures and lands, an online lobby, and patch after patch of careful fixes and balance work. All of it for free, and all of it with
real respect for the original. If so many people are still playing _Heroes III_ today, a great deal of that is thanks to them.

Everything on this page that wasn't in the original game, the Bulwark town first of all, is their work. This project only shines a light on it.

- 🌊 **Get Horn of the Abyss:** [h3hota.com](https://h3hota.com/en/download) · [Discord](https://discordapp.com/invite/mvKnkVp) · [Mod DB](https://www.moddb.com/mods/horn-of-the-abyss)
- 🖥️ Thanks as well to **Alexander Barinov (baratorch)** for [HD Mod](https://sites.google.com/site/heroes3hd/eng), which brought the game to
  modern screens and which this renderer builds on.

### And thank you, WoG and ERA teams

**Wake of Gods** was there first: commanders, creatures of an eighth level and a script language that let players rebuild the game themselves. The
**[ERA Project](https://github.com/ERA-Projects/era-project-eng)** (its engine is by Berserker) carries it on today, with new mods and steady
updates. Since version 0.1.7 this renderer works with it too.

- ⚔️ **Get Wake of Gods with ERA:** [GitHub](https://github.com/ERA-Projects/era-project-eng/releases) · [Discord](https://discord.gg/bvfJGZe)

<sub>Until version 0.1.12 its name was Heroes III HD-2D. This is an independent fan project. It is not made, endorsed or supported by the HotA Crew, the WoG and ERA teams or HD Mod's author, so please bring its bugs
[here](https://github.com/flamacore/heroes3-hd2d/issues), not to them. None of their files are in this repository or its downloads. The HotA Crew
doesn't take donations: the Sponsor button on this page is for this renderer only.</sub>

## What it does

The game still runs its own engine: the rules, the AI, the maps, your saves. This `ddraw.dll` listens in while the game draws its flat picture,
and draws the scene again on OpenGL 4.6 in 3D.

**What is original, what is new?** Creatures, heroes, map objects, town paintings, buildings, spells and the interface are the game's own
pictures, taken from the running game and smoothed by a shader when they are enlarged. Built in code are the things that had no picture or
only a flat one: the trees, rocks and cliffs around a battlefield, the castles of a siege, the plants in front of a town, the water, the fog,
the smoke and the weather, and the fine grain of the ground. No art was made or upscaled by AI. DLSS is optional: it is NVIDIA's neural network working on the
finished picture, as in any other game.

- 🗺️ **The adventure map in perspective:** hills of trees and rocks with real shadows, lava that glows, camp fires that light their
  surroundings. Zoom with the mouse wheel.
- 🌫️ **A fog of war worth the name:** the unexplored world lies under slow, rolling smoke. Prefer a starry night sky, or the plain black of the
  original? **Ctrl+Shift+F** goes through the three. The stars have settings for number, brightness, twinkle and movement.
- 🌋 **Volcanoes that smoke:** thick, rolling clouds that glow at the crater, drift with the wind and shade the ground.
- 🌊 **A living sea:** waves, foam, clear shallows, and boats and islands mirrored in the water.
- ⚔️ **Battles in a real field:** trees, rocks and cliffs all around, for every kind of ground. Turn the view with the middle mouse button.
- 🏰 **Sieges with real castles:** walls, towers, gate and moat in 3D, in the style of each town, and they break as the siege goes on.
- 🏘️ **Every town, full screen:** depth, sunlight, water, smoke, snow and birds, in all twelve of HotA, with Cove, Factory and Bulwark, and the nine of
  Complete and Wake of Gods. Late in the week
  evening comes, and the windows light up.
- 🌙 **Day and night as you like:** the sun moves with the days of the week. Pull it down to 0, and only fires, lamps and magic light the world.
- 💡 **Ray tracing (optional, DXR 1.1):** traced shadows, ambient occlusion, bounced light and reflections in the water.
- 🟩 **NVIDIA DLSS (optional):** DLAA and upscaling. The installer or a button in the settings gets it for you.
- 🟥 **AMD FSR (optional):** the same for other cards: FSR 4 on RX 6000 and later, FSR 3.1 on the rest. A button in the settings gets it for you.
- 🎚️ **Live settings (Ctrl+O)**, and **Ctrl+Shift+O** switches between the old and the new picture at any time.

### Before & after

<p align="center">
  <img src="docs/media/before-after.webp" width="820" alt="Islands, lava, snow and rough land, each with HD off and then on">
  <br><sub>Played live, with the HD switch (Ctrl+Shift+O).</sub>
</p>

| Fortress, lit by its fires | Bulwark under its northern lights |
|:---:|:---:|
| <img src="docs/media/town.webp" width="400" alt="A swamp town with fires burning, its buildings glowing under the mouse"> | <img src="docs/media/bulwark.webp" width="400" alt="A frozen town at night, northern lights moving and snow falling"> |
| **Turning and zooming a battle** | **A spell lights the field** |
| <img src="docs/media/battle.webp" width="400" alt="A battle on lava ground, the camera turning around it"> | <img src="docs/media/spell.webp" width="400" alt="Angels on a meadow under a rain of burning light"> |

<p align="center">
  <img src="docs/media/volcano.webp" width="640" alt="A volcano with its painted smoke, then with a thick rolling cloud that glows at the crater">
  <br><sub>A volcano, as it was painted and with the new smoke. It has seven settings of its own, and at 0 the painted smoke is back.</sub>
</p>

<p align="center">
  <img src="docs/media/fog.webp" width="400" alt="Rolling grey smoke around a small explored land with a town">
  <br><sub>The unexplored world.</sub>
</p>

### Heroes III Complete

New in version 0.1.8: it works with the original game too, without any add-on. All you need besides it is HD Mod.

| The map | A siege |
|:---:|:---:|
| <img src="docs/media/complete-map.webp" width="400" alt="Coasts with castles, a lighthouse, windmills and a mermaid in a moving sea"> | <img src="docs/media/complete-siege.webp" width="400" alt="An army before the walls, towers and moat of a stone castle"> |

### Wake of Gods

| The map | A battle, with commanders and Lords of Thunder |
|:---:|:---:|
| <img src="docs/media/wog-map.webp" width="400" alt="A Wake of Gods map: forests, snowy mountains, a lake and camp fires"> | <img src="docs/media/wog-battle.webp" width="400" alt="A Wake of Gods battle in a misty swamp"> |

## Scene by scene

| Scene | HD off | HD on |
|---|:---:|:---:|
| **Castle** | <img src="docs/media/fx-castle-off.webp" width="360" alt="Castle, as the game draws it"> | <img src="docs/media/fx-castle-on.webp" width="360" alt="Castle, full screen in 3D"> |
| **Bulwark** (HotA) | <img src="docs/media/fx-bulwark-off.webp" width="360" alt="Bulwark, as the game draws it"> | <img src="docs/media/fx-bulwark-on.webp" width="360" alt="Bulwark, full screen in 3D"> |
| **Battle** | <img src="docs/media/fx-battle-off.webp" width="360" alt="A battle, as the game draws it"> | <img src="docs/media/fx-battle-on.webp" width="360" alt="The same battle in a real field"> |
| **Siege** | <img src="docs/media/fx-siege-off.webp" width="360" alt="A siege, as the game draws it"> | <img src="docs/media/fx-siege-on.webp" width="360" alt="The same siege with a castle in 3D"> |
| **Sea** | <img src="docs/media/fx-sea-off.webp" width="360" alt="Islands, as the game draws them"> | <img src="docs/media/fx-sea-on.webp" width="360" alt="The same islands in a moving sea"> |
| **Lava** | <img src="docs/media/fx-lava-off.webp" width="360" alt="Lava land, as the game draws it"> | <img src="docs/media/fx-lava-on.webp" width="360" alt="The same land lit by its lava"> |

<sub>The town, battle and siege pairs, the volcano, the Complete and the Wake of Gods pictures use the standard settings, with DLSS except for Wake of Gods. The
Bulwark clip and the smoke over the unexplored show the paler standard settings of version 0.1.6. Everything else was filmed in play at 2560×1440, with light
settings close to today's standard ones, ray tracing and DLAA. The unofficial DLSS 5 model is off in every picture on this page.</sub>

## Heroes3D for VCMI

[VCMI](https://vcmi.eu) is the open-source engine that plays _Heroes III_ on Windows, Linux, Mac and Android.
**[Heroes3D for VCMI](https://github.com/flamacore/Heroes3D/tree/3d-graphics)** brings this renderer to it: the adventure map, the battles and the sieges in 3D. It is off
until you switch it on in VCMI's settings, and you can go back to the original picture at any time.

- ✅ **Tried on** Windows, Linux, a Mac with Apple silicon and an Android phone.
- ❌ **Not on iPhone and iPad.** Apple stopped at OpenGL ES 3.0 there and the renderer needs 3.2, so it would have to be rewritten for Apple's Metal.
- 🏘️ **What the version on this page has and the one for VCMI doesn't:** towns in 3D, ray tracing, DLSS and FSR. Its towns are the original pictures.
- 🚧 **There is no download yet**, only the source code. I want to offer it to the VCMI team; whether it becomes a part of VCMI is up to them.

<sub>It is an unofficial fork. The engine is the work of the [VCMI team](https://github.com/vcmi/vcmi): thank you! Please bring bugs of the 3D graphics
[here](https://github.com/flamacore/heroes3-hd2d/issues), not to them.</sub>

---

## Installation

### Complete and Horn of the Abyss

You need one of these two:

- **Heroes III Complete**, with [HD Mod](https://sites.google.com/site/heroes3hd/eng/download) installed into its folder. HD Mod is free.
- **[Horn of the Abyss](https://h3hota.com/en/download)** with HD Mod: your game folder has `h3hota HD.exe` in it.

1. **Download [heroes3-hd2d-setup.exe](https://github.com/flamacore/heroes3-hd2d/releases/latest/download/heroes3-hd2d-setup.exe)** and start it.
2. **Click Install.** It finds the game by itself, and if you have several, you choose. On an RTX card it also offers to get DLSS from NVIDIA.
3. **Play** the way you always do. (Complete: start it with `HD_Launcher.exe`.)

**Windows may say "Windows protected your PC"**, because the file isn't signed: certificates cost money every year, and this is a free hobby
project. Click *More info*, then *Run anyway*. If you'd rather not, `heroes3-hd2d-manual.zip` on the
[release page](https://github.com/flamacore/heroes3-hd2d/releases/latest) has the same files and the steps to do it by hand, and all of the
source code is here.

**What it changes:** it puts three files into the game folder (for Complete also a copy of one of them into `_HD3_Data`, from where HD Mod starts that
game) and switches HD Mod to its 32-bit DirectDraw mode. Saves, maps and the game's own files
are not touched.

**Update:** run the new installer over the old version. **Remove:** run it again and click *Remove*.

### Wake of Gods (ERA)

For the [ERA package](https://github.com/ERA-Projects/era-project-eng) it is a mod, which the launcher keeps up to date:

1. If you used our installer in this game before, run it again and click *Remove*.
2. In the Heroes Launcher, open **ERA > Mod Browser**, install **Heroes3D** and switch it on in the *Mod Manager*. By hand: download
   [heroes3-hd2d-era](https://github.com/flamacore/heroes3-hd2d-era) as a zip and unpack it as `Mods\Heroes3D`.
3. Start the game. HD Mod can stay in any graphics mode.

**DLSS and FSR:** press **Ctrl+O** in the game and click the button at the top. The files are kept in `Runtime\Heroes3D`, so an update of the mod doesn't remove them.

## Requirements

| | |
|---|---|
| **Game** | Heroes III with HD Mod: Complete, Horn of the Abyss or Wake of Gods (ERA). Tested with GOG's Complete and HD Mod 5.8, with HotA 1.8.1 and with the ERA package 2.306, both plain and with the Knightmare Kingdoms mods. If an update changes the parts of the game it depends on, it keeps out of the way and you see the game's own picture until there is a new version here. Ubisoft's _HD Edition_ on Steam doesn't work, because HD Mod doesn't run on it. |
| **GPU** | OpenGL 4.6. Ray tracing needs DirectX Raytracing 1.1 (NVIDIA RTX 20 series or later, AMD RX 6000 or later). DLSS needs an NVIDIA RTX GPU, FSR 4 an AMD RX 6000 or later. On Intel graphics ray tracing stays off, because the Intel driver tested refuses the pictures shared with the ray tracer. Developed on an RTX 4080 SUPER, and AMD FSR also tried on an RX 9070 XT by the one who wrote it; **other graphics cards are untested**, so please report how it goes. |
| **OS** | Windows 10 or 11, 64-bit. |

## Controls

| Keys | What it does |
|---|---|
| **Ctrl+O** | Settings (Esc or Ctrl+O closes them) |
| **Ctrl+Shift+O** | HD off and on, to compare with the original picture |
| **Ctrl+Shift+F** | What lies over the unexplored: smoke, stars or plain black |
| **F4** | Full screen and back, at any resolution. The picture is scaled up to the monitor; other proportions get black bars |
| **Mouse wheel** | Zoom, on the map and in battles |
| **Middle mouse button** | Turns the view in battles; twice puts it back |
| **F11** | Screenshot into the game's `Screenshots` folder |

Everything else is the game's own.

## Settings

Everything is in the menu (**Ctrl+O**) and applies at once.

<p align="center">
  <img src="docs/media/settings-menu.webp" width="620" alt="The settings menu over an island map, its Light and shadow tab open">
</p>

| Tab | What you can change |
|---|---|
| Picture | HD on/off, display mode (windowed, borderless, borderless with the taskbar), ERA HD graphics, v-sync, clearer text, 3D resolution, upscaling (DLSS or FSR), DLSS 5, TAA, sharpening, smooth motion |
| Camera | angle, field of view, zoom, height of things |
| Battles | 3D on/off, angle, field of view, zoom, height of things, hexagons, grass, smoother creature animation |
| Towns | 3D on/off, camera movement, evening, sun direction, birds and snow, smoke and mist |
| Ray tracing | on/off, traced shadows and ambient occlusion, bounced light, water reflections, rays per pixel, resolution |
| DLSS 5 | strength, colour, style, model preset and more |
| Light and shadow | sunlight, sky light, sun height and direction, shadows, ambient occlusion, fire and magic light, relief |
| Ground and water | ground detail, waves, foam, water clarity, reflections |
| Atmosphere | exposure, contrast, saturation, bloom, sun shafts, haze, fog of war (smoke, stars or black, and how they look), volcano smoke (thickness, height, width, puffs, speed, wind, glow), depth of field |

Don't like one of them in 3D? *Battles in 3D* and *Towns in 3D* turn off separately. Every key of `h3hd.ini` and its default is listed in
[docs/HOW_IT_WORKS.md](docs/HOW_IT_WORKS.md#the-ini-file).

**Performance:** an RTX 4080 SUPER ran the map at about 115 frames a second at 2560×1440 with ray tracing on. Integrated graphics are slow: an Intel UHD 750 managed about 10 with a 1757×1058 picture and 21 with 1172×705. If it is slow, turn off *Ray tracing*
first, then lower *3D resolution* or pick a faster DLSS mode.

<details>
<summary><b>DLSS and FSR</b></summary>

If your card can use DLSS or FSR and the files are missing, the settings (**Ctrl+O**) have a button at the top: **Get NVIDIA DLSS** or **Get AMD FSR**.
It downloads them once from NVIDIA's or AMD's own GitHub page, checks that they are exactly the files tested here, and switches them on right away. Nothing
is downloaded until you click. *Upscaler* under *Picture* chooses between the two.

To do it by hand, put these into the game folder, or for ERA into `Runtime\Heroes3D` in the game folder:

- **NVIDIA RTX cards:** `nvngx_dlss.dll` from [NVIDIA's DLSS repository](https://github.com/NVIDIA/DLSS) (`lib/Windows_x86_64/rel`)
- **Other cards:** `amd_fidelityfx_loader_dx12.dll` and `amd_fidelityfx_upscaler_dx12.dll` from the
  [AMD FSR SDK](https://github.com/GPUOpen-LibrariesAndSDKs/FidelityFX-SDK) (`Kits/FidelityFX/signedbin`, version 2.4)

</details>

<details>
<summary><b>DLSS 5 (unofficial)</b></summary>

NVIDIA offers no download of its DLSS 5 file, `nvngx_dlssnr.dll`, so it isn't included here and the mod can't get it for you. If you have a copy, press **Ctrl+O**
during a game and click **Add DLSS 5 file...** under *Picture*. Pick the file, read the short notice and say yes: the mod copies it to the right place and switches
DLSS 5 on. The button is there when DLSS itself works and the DLSS 5 file is missing or doesn't run.

The notice also says whether NVIDIA's signature on your copy is intact. Copies made for cards older than the RTX 50 series are changed files, so theirs isn't: only
use one if you trust the place you got it from. Everything about this is at your own risk, and NVIDIA can't help with it.

To do it by hand, put the file into the game folder (ERA: into `Runtime\Heroes3D` there) and switch *DLSS 5 neural rendering* on under *Picture*.

</details>

<details>
<summary><b>HD Edition artwork from ERA (optional)</b></summary>

If you have the *HD Edition* mod for ERA, the renderer can show its artwork for the map, the towns and the spells, in any of the games. Nothing of it is included
here: you make the pack yourself, from your own copy.

1. Install [Python](https://www.python.org/downloads/) 3.10 or newer, then `pip install pillow`.
2. Download [import_era_hd.py](tools/import_era_hd.py) and run
   `python import_era_hd.py "path/to/the mod" "path/to/the game"`. The mod's folder is the one with `Data` in it. This writes `era_hd.pack` (about 340 MB)
   into the game folder.
3. Switch *ERA HD graphics* on under *Picture* (**Ctrl+O**) and restart the game.

The pictures keep the size of the originals, so it is other artwork and not a higher resolution. What the mod doesn't have, such as most creatures in battles, stays as it is.

</details>

## Known limitations

- **Online play is untested.** It only changes the picture, but please leave it out of ranked and tournament games, where the rules may not allow
  such tools.
- **Sprites are still sprites:** creatures, heroes and buildings are the game's own pictures standing in the scene. Very close up you see the
  original pixels.
- **Towns have a fixed view.** They are paintings with depth, so the camera moves in them only a little.
- **HD Mod is a must.** Started without it, the game keeps its own picture.
- **Wake of Gods needs ERA.** The old stand-alone version (3.58) is untested. There are
  many mods for ERA, and only a few of them were tried. ERA 3.0 isn't out yet, so it is untested too.
- **If you pick another graphics mode in HD Mod's launcher,** this renderer stays off (not with ERA, where the mode doesn't matter). Choose *32-bit DirectDraw* again, or run the installer again.

## 🚩 Bug and crash reports

Open a [GitHub issue](https://github.com/flamacore/heroes3-hd2d/issues) with your GPU, what you were doing, and a screenshot (F11), and attach
`h3hd.log`, `h3rt.log` and `h3hd.ini` from the game folder. The logs contain the path of your game folder, which can include your Windows user
name: change it if you don't want it public.

## How it works

`ddraw.dll` stands in for DirectDraw and hooks the game's drawing functions, over the changes of HD Mod, HotA and ERA. While the game draws, every
picture is recorded with its place in the world, and the renderer builds the scene from that. The mouse goes the other way: a ray from your
cursor finds the spot in the scene, and the game is handed the pixel that means the same place in its own flat view.

More detail and every ini key: [docs/HOW_IT_WORKS.md](docs/HOW_IT_WORKS.md). To build it yourself (Visual Studio 2022, and the DLSS and FSR SDKs for the
helper): [docs/BUILDING.md](docs/BUILDING.md).

## Credits & legal

- **[Horn of the Abyss](https://h3hota.com)** is the work of the HotA Crew, _In the Wake of Gods_ of the WoG Team, and
  **[ERA](https://github.com/ERA-Projects/era-project-eng)** of Berserker and the ERA Project. **[HD Mod](https://sites.google.com/site/heroes3hd/eng)** is the work of
  Alexander Barinov. _Heroes of Might and Magic III_ was made by New World Computing and published by The 3DO Company in 1999.
- Renderer made by flamacore. AMD FSR support by [nomenon](https://github.com/nomenon). The same treatment, for other games: [Median XL HD-2D](https://github.com/flamacore/d2gl-mxl-hd),
  [Red Alert 2 HD-2D](https://github.com/flamacore/redalert2-recomp-hd), [Cossacks HD](https://github.com/flamacore/cossacks-hd),
  [Populous: The Beginning HD](https://github.com/flamacore/poptb-hd), [Unreal Tournament RTX](https://github.com/flamacore/ut-rtx),
  [Space Cadet HD](https://github.com/flamacore/space-cadet-hd), [tpw-rtx](https://github.com/flamacore/tpw-rtx).
- [Dear ImGui](https://github.com/ocornut/imgui) (Omar Cornut), [GLEW](https://github.com/nigels-com/glew), [stb](https://github.com/nothings/stb)
  (Sean Barrett), and [H3API](https://github.com/RoseKavalier/H3API) (RoseKavalier) for documenting the game's structures. Techniques the code
  follows are credited in [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).
- **NVIDIA DLSS:** `h3rt.exe` uses the NVIDIA DLSS / NGX SDK. NVIDIA, DLSS and RTX are trademarks of NVIDIA Corporation; NVIDIA's DLLs are not
  distributed here.

This project is not affiliated with or endorsed by Ubisoft, the HotA Crew, the WoG and ERA teams or HD Mod's author. _Heroes of Might and Magic_ is a trademark of Ubisoft
Entertainment. You need your own copy of the game; no game files are distributed here. The pictures on this page are screenshots of the game.

The source code is under the [MIT licence](LICENSE). Third-party notices are in [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).
