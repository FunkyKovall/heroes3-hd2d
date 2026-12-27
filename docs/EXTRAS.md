# Extras

Things most players never need. The [readme](../README.md) has the rest.

## DLSS and FSR

If your card can use DLSS or FSR and the files are missing, the settings (**Ctrl+O**) have a button at the top: **Get NVIDIA DLSS** or **Get AMD FSR**.
It downloads them once from NVIDIA's or AMD's own GitHub page, checks that they are exactly the files tested here, and switches them on right away. Nothing
is downloaded until you click. *Upscaler* under *Picture* chooses between the two.

To do it by hand, put these into the game folder, or for ERA into `Runtime\Heroes3D` in the game folder:

- **NVIDIA RTX cards:** `nvngx_dlss.dll` from [NVIDIA's DLSS repository](https://github.com/NVIDIA/DLSS) (`lib/Windows_x86_64/rel`)
- **Other cards:** `amd_fidelityfx_loader_dx12.dll` and `amd_fidelityfx_upscaler_dx12.dll` from the
  [AMD FSR SDK](https://github.com/GPUOpen-LibrariesAndSDKs/FidelityFX-SDK) (`Kits/FidelityFX/signedbin`, version 2.4)

## DLSS 5 (unofficial)

NVIDIA offers no download of its DLSS 5 file, `nvngx_dlssnr.dll`, so it isn't included here and the mod can't get it for you. If you have a copy, press **Ctrl+O**
during a game and click **Add DLSS 5 file...** under *Picture*. Pick the file, read the short notice and say yes: the mod copies it to the right place and switches
DLSS 5 on. The button is there when DLSS itself works and the DLSS 5 file is missing or doesn't run.

The notice also says whether NVIDIA's signature on your copy is intact. Copies made for cards older than the RTX 50 series are changed files, so theirs isn't: only
use one if you trust the place you got it from. Everything about this is at your own risk, and NVIDIA can't help with it.

To do it by hand, put the file into the game folder (ERA: into `Runtime\Heroes3D` there) and switch *DLSS 5 neural rendering* on under *Picture*.

## HD Edition artwork from ERA

If you have the *HD Edition* mod for ERA, the renderer can show its artwork for the map, the towns and the spells, in any of the games. Nothing of it is included
here: you make the pack yourself, from your own copy.

1. Install [Python](https://www.python.org/downloads/) 3.10 or newer, then `pip install pillow`.
2. Download [import_era_hd.py](../tools/import_era_hd.py) and run
   `python import_era_hd.py "path/to/the mod" "path/to/the game"`. The mod's folder is the one with `Data` in it. This writes `era_hd.pack` (about 340 MB)
   into the game folder.
3. Switch *ERA HD graphics* on under *Picture* (**Ctrl+O**) and restart the game.

The pictures keep the size of the originals, so it is other artwork and not a higher resolution. What the mod doesn't have, such as most creatures in battles, stays as it is.
