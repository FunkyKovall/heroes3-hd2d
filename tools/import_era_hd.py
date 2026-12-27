"""Build a local graphics pack from the user's HD Edition ERA installation."""
import argparse
from io import BytesIO
from pathlib import Path
import re
import struct
from tempfile import NamedTemporaryFile
from zipfile import ZipFile

from PIL import Image

ARCHIVES = """Artifacts BattlefieldObjects Castle CastleBildings Dwellings
ForestLandscape Heroes Mines MonstrBattle Object ObjectFlags ObjectMonstrs
Portals Resources Ships SoilRoads Spels Treasuries""".split()
FRAME = re.compile(r"Data/Defs/([a-z0-9_-]{1,12})(?:\.def)?/(\d{1,3})_(\d{1,3})\.png", re.I | re.ASCII)
HEADER = struct.Struct("<8sI")
ENTRY = struct.Struct("<12s8HI")  # name, group/frame, canvas w/h, tile x/y/w/h, offset


def build(mod, output):
    data = mod / "Data"
    sources = {}
    for stem in ARCHIVES:
        path = data / f"H3HD{stem}.zip"
        if not path.is_file():
            continue
        with ZipFile(path) as archive:
            for info in archive.infolist():
                m = FRAME.fullmatch(info.filename)
                if m and info.file_size < 8 * 1024**2:
                    key = (m[1].lower().encode("ascii"), int(m[2]), int(m[3]))
                    sources.setdefault(key, (path, info.filename))
    if not 0 < len(sources) <= 50000:
        raise ValueError("Expected HD Edition graphics archives in the mod's Data folder")
    tmp = NamedTemporaryFile(dir=output.parent, delete=False)
    try:
        with tmp:
            tmp.seek(HEADER.size + len(sources) * ENTRY.size)
            index = []
            current = None
            try:
                for key, (path, name) in sources.items():
                    if path != current:
                        if current:
                            archive.close()
                        archive = ZipFile(path)
                        current = path
                    with Image.open(BytesIO(archive.read(name)), formats=["PNG"]) as source:
                        if source.width > 1200 or source.height > 1000:
                            continue
                        rgba = source.convert("RGBA")
                    box = rgba.getbbox()
                    if not box:
                        continue
                    tile = rgba.crop(box)
                    index.append(ENTRY.pack(*key, *rgba.size, *box[:2], *tile.size, tmp.tell()))
                    tmp.write(tile.tobytes())
                    if tmp.tell() >= 2**31:
                        raise ValueError("Graphics pack exceeds the 32-bit file limit")
            finally:
                if current:
                    archive.close()
            if not index:
                raise ValueError("No compatible frames")
            tmp.seek(0)
            tmp.write(HEADER.pack(b"ERAHD001", len(index)))
            tmp.writelines(index)
        Path(tmp.name).replace(output)
        print(f"{len(index)} frames, {output.stat().st_size / 1024**2:.1f} MiB in {output}")
    finally:
        Path(tmp.name).unlink(missing_ok=True)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("mod", type=Path)
    parser.add_argument("destination", type=Path, help="Existing game or build directory")
    args = parser.parse_args()
    build(args.mod, args.destination / "era_hd.pack")
