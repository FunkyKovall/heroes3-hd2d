# How it works

HD Mod can draw the game through DirectDraw. In that mode it loads `ddraw.dll`, and ours in the game folder comes first. All HD Mod ever asks of it is one 32-bit picture on the screen; everything else happens in hooks on the game's own functions, placed over HotA's and HD Mod's, which stay in place. Before that, the port compares the code at the addresses it uses. If it isn't the code it knows, it hooks nothing and shows the game's own picture.

`h3rt.exe` is a 64-bit helper, because DLSS and DirectX Raytracing are 64-bit only. It shares the frame's images and triangles with the game through shared memory and shared GPU images, traces rays, runs DLSS and hands the picture back.

Nothing is stored: every picture is taken from the running game after the game has decoded it. No art was made or upscaled by AI. The castles of a siege, the plants and rocks around battlefields and towns, water, fog, smoke and weather are built in code; everything else is the game's own picture.

## The adventure map (`src/record.cpp`, `src/hd.cpp`)
- The game's map painter is replaced by one that collects, for a wider piece of the map than the flat view shows, every tile and object with its place.
- **Ground:** the game's own terrain tiles on a surface with coded fine relief. The unexplored parts are a layer of moving, lit smoke that a ray marches through.
- **Sea and rivers:** an FFT ocean in three cascades, tiled so that nothing repeats, with foam, clear shallows, and what stands at the water mirrored in it.
- **Things** are drawn exactly as their artists painted them, upright and facing the screen, the same height from any angle. A shape worked out from each picture gives them depth, for shadows, light and what covers what.
- **Lights:** fire, lava, magic and lit windows are point lights where they are in the picture. With the sun at 0 it is night, and only they light the map.

## Battles (`src/battle.cpp`, `src/nature.cpp`)
- Creatures, heroes, obstacles, missiles and spells are recorded as the game draws them and stand in a real field. The ground is the game's own. The trees, rocks, castles, moats, ships and torches around it are built in code to match each terrain and each town.
- The walls, towers and gate follow the siege: what falls in the game falls there.

## Towns (`src/town.cpp`, `tools/towns.py`)
- A town is a painting, 800 pixels wide, plus one picture per building. For each of the twelve towns, `tools/towns.py` says how deep every part of the painting is. `src/towns.bin` holds those numbers, and masks for sky, water and windows. It has none of the art in it.
- With that depth, the town becomes a surface which the camera can move over a little. Sun, shadows, water, smoke, snow, birds and evening light are added on it. Buildings light up under the mouse from the game's own shapes.

## Light and picture (`src/passes.h`)
Sun with a shadow map, ambient occlusion, contact shadows, point lights, haze, light shafts, bloom, depth of field, tone mapping, then TAA or DLSS and sharpening.

## Ray tracing (`helper/rt.hlsl`)
Sun shadows, ambient occlusion, one bounce of light and water reflections, traced against the land, the things (alpha-tested) and their shapes.

## The mouse (`src/input.cpp`)
A ray from the cursor finds the thing or the ground it meets. The game is handed the pixel of its own flat view that means the same spot, so walking, fighting and building work as they always did.

**Full screen** (F4, or the tick in HD Mod's launcher) is a window without a frame over the whole monitor. The game's own way changes the display mode, which HD Mod only allows at the monitor's own sizes. So HD Mod is told that the game's size is one of them, and the picture is scaled up instead.

## The ini file

Press **Ctrl+O** in the game. Closing the menu writes `h3hd.ini` in the game folder, which you can also edit by hand while the game is closed. On the first start DLSS is set to Quality instead of DLAA on 4K monitors.

| Tab | Key | Default | Values | |
|---|---|---|---|---|
| Picture | `on` | 1 | 0 or 1 | HD picture. Off: the game's own flat picture (Ctrl+Shift+O switches) |
| Picture | `vsync` | 1 | 0 or 1 | V-sync |
| Picture | `render_scale` | 1 | 0.5 to 2 | 3D resolution. Relative to the window |
| Picture | `dlss` | 1 | 0 off, 1 dlaa, 2 quality, 3 balanced, 4 performance, 5 ultra performance | NVIDIA DLSS. Needs an RTX card |
| Picture | `dlss5` | 0 | 0 or 1 | DLSS 5 neural rendering. Unofficial; needs nvngx_dlssnr.dll in the game folder |
| Picture | `taa` | 1 | 0 or 1 | Anti-aliasing (TAA). When DLSS is off or missing |
| Picture | `sharpen` | 0.3 | 0 to 1 | Sharpening |
| Picture | `smooth` | 1 | 0 or 1 | Smooth motion. Heroes and scrolling between two of the game's steps |
| Camera | `pitch` | 53 | 28 to 75 | Angle. Degrees down |
| Camera | `fov` | 36 | 10 to 60 | Field of view. Larger: stronger perspective |
| Camera | `zoom` | 1.15 | 0.6 to 3 | Zoom. The mouse wheel over the map |
| Camera | `tall` | 1 | 0.6 to 1.4 | Height of things. 1: as the artists drew them |
| Battles | `battle` | 1 | 0 or 1 | Battles in 3D. Off: the game's own picture |
| Battles | `battle_pitch` | 28 | 15 to 75 | Camera angle. Middle mouse button turns the view, twice puts it back; the wheel zooms |
| Battles | `battle_fov` | 46 | 15 to 70 | Field of view |
| Battles | `battle_zoom` | 1 | 0.6 to 3 | Zoom |
| Battles | `battle_tall` | 1 | 0.6 to 1.6 | Height of things. Creatures, heroes, obstacles: 1 as the artists drew them, from every angle |
| Battles | `battle_hexes` | 1 | 0 to 2 | Hexagons. How strongly the grid and reachable hexes shine |
| Battles | `battle_grass` | 1 | 0 to 2 | Grass |
| Towns | `town` | 1 | 0 or 1 | Towns in 3D. Off: the game's own picture |
| Towns | `town_sway` | 1 | 0 to 2 | Slow camera movement. 0: the camera stands still |
| Towns | `town_follow` | 1 | 0 to 2 | Camera follows the mouse. 0: it doesn't |
| Towns | `town_dusk` | 0.7 | 0 to 1 | Evening. How dark the last two days of the week get, with lit windows; 0: always day |
| Towns | `town_sun` | 0 | -180 to 180 | Sun direction. Turned from where each town's painter had it, degrees |
| Towns | `town_life` | 1 | 0 to 2 | Birds, snow, embers |
| Towns | `town_smoke` | 1 | 0 to 2 | Smoke and mist |
| Ray tracing | `rt` | 1 | 0 or 1 | Ray tracing. Needs a card with DirectX ray tracing |
| Ray tracing | `rt_shadows` | 1 | 0 or 1 | Traced sun shadows |
| Ray tracing | `rt_ao` | 1 | 0 or 1 | Traced ambient occlusion |
| Ray tracing | `rt_gi` | 1.0 | 0 to 2 | Bounced light |
| Ray tracing | `rt_reflections` | 1.0 | 0 to 2 | Water reflections |
| Ray tracing | `rt_ao_radius` | 90 | 20 to 300 | Occlusion reach |
| Ray tracing | `rt_rays` | 2 | 1 to 8 | Rays per pixel |
| Ray tracing | `rt_scale` | 0.5 | 0.25 to 1 | Tracing resolution |
| DLSS 5 | `nr_strength` | 1.17 | 0 to 2 | Strength |
| DLSS 5 | `nr_colour` | 1.0 | 0 to 2 | Colour. How much of the model's colour (0: only its detail) |
| DLSS 5 | `nr_guard` | 4.872 | 1 to 8 | Brightening cap |
| DLSS 5 | `nr_style` | 1 | 0 default, 1 natural, 2 cinematic | Style |
| DLSS 5 | `nr_preset` | 2 | 0 to 3 | Model preset |
| DLSS 5 | `nr_intensity` | 1.532 | 0 to 3 | Intensity |
| DLSS 5 | `nr_structure` | 1.84 | 0 to 3 | Structure |
| DLSS 5 | `nr_tone` | 1.989 | 0 to 3 | Tone |
| DLSS 5 | `nr_scale` | 77 | 33 to 100 | Model resolution % |
| Light and shadow | `sun` | 1.4 | 0 to 2 | Sunlight. 0: night, only fires, magic and lamps give light |
| Light and shadow | `sky` | 1 | 0 to 3 | Sky light. What the sun doesn't reach: lower for darker shadows, higher for a bright night |
| Light and shadow | `sun_elevation` | 57 | 10 to 85 | Sun height |
| Light and shadow | `sun_azimuth` | 118 | 0 to 360 | Sun direction. Clockwise from the top of the map |
| Light and shadow | `shadows` | 2 | 0 off, 1 medium, 2 high | Sun shadows |
| Light and shadow | `shadow_strength` | 0.62 | 0 to 1 | Shadow strength |
| Light and shadow | `shadow_softness` | 1.0 | 0.3 to 4 | Shadow softness |
| Light and shadow | `contact` | 0.55 | 0 to 1 | Contact shadows. Where things meet the ground |
| Light and shadow | `ao` | 0.5 | 0 to 2 | Ambient occlusion |
| Light and shadow | `ao_radius` | 60 | 10 to 200 | Occlusion size |
| Light and shadow | `lights` | 1.0 | 0 to 3 | Fire and magic light |
| Light and shadow | `relief` | 0.5 | 0 to 2 | Sprite relief |
| Ground and water | `detail` | 1.0 | 0 to 2 | Ground detail |
| Ground and water | `wave_height` | 1.1 | 0 to 2.5 | Waves |
| Ground and water | `foam` | 1.0 | 0 to 2 | Foam |
| Ground and water | `water_clarity` | 1.0 | 0.2 to 3 | Water clarity |
| Ground and water | `mirror` | 1.0 | 0 to 2 | Things in the water. How clearly the water shows what stands at it and floats on it |
| Atmosphere | `exposure` | 1.0 | 0.5 to 2 | Exposure |
| Atmosphere | `contrast` | 1.0 | 0.7 to 1.5 | Contrast |
| Atmosphere | `saturation` | 1.06 | 0 to 2 | Saturation |
| Atmosphere | `bloom` | 0.35 | 0 to 1.5 | Bloom |
| Atmosphere | `shafts` | 0.35 | 0 to 1.5 | Sun shafts |
| Atmosphere | `haze` | 0.35 | 0 to 1.5 | Haze |
| Atmosphere | `cloud_height` | 70 | 0 to 160 | Smoke over the unexplored |
| Atmosphere | `cloud_light` | 1 | 0.2 to 2 | Its brightness |
| Atmosphere | `cloud_speed` | 1 | 0 to 4 | Its movement |
| Atmosphere | `week` | 1 | 0 or 1 | The sun follows the week. Morning on day 1, evening on day 7 |
| Atmosphere | `dof` | 0.5 | 0 to 2 | Depth of field |
