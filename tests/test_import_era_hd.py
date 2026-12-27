"""Run with python -m unittest discover -s tests -p test_import_era_hd.py."""
from io import BytesIO
from pathlib import Path
import struct
from tempfile import TemporaryDirectory
import unittest
from zipfile import ZipFile

from PIL import Image

from tools.import_era_hd import build


class GraphicsPackTest(unittest.TestCase):
    def test_only_selected_frames_and_original_canvas_offsets(self):
        with TemporaryDirectory() as root:
            data = Path(root) / "Data"
            data.mkdir()
            image = Image.new("RGBA", (32, 24))
            image.putpixel((7, 9), (33, 55, 66, 255))
            png = BytesIO()
            image.save(png, "PNG")
            with ZipFile(data / "H3HDHeroes.zip", "w") as archive:
                archive.writestr("Data/Defs/AH17_.DeF/2_11.png", png.getvalue())
                archive.writestr("Data/Defs/AH17_.DeF/2_11.dll", b"ignored")
                archive.writestr("Data/Pcx/Logo.png", png.getvalue())
                archive.writestr("../Data/Defs/AH17_.DeF/2_12.png", png.getvalue())
            with ZipFile(data / "H3HDInterface.zip", "w") as archive:
                archive.writestr("Data/Defs/Button.def/0_0.png", png.getvalue())
            output = data.parent / "era_hd.pack"
            build(data.parent, output)
            pack = output.read_bytes()
            self.assertEqual(struct.unpack_from("<8sI", pack), (b"ERAHD001", 1))
            self.assertEqual(struct.unpack_from("<12s8HI", pack, 12),
                             (b"ah17_".ljust(12, b"\0"), 2, 11, 32, 24, 7, 9, 1, 1, 44))
            self.assertEqual(pack[44:], bytes((33, 55, 66, 255)))

    def test_invalid_archive_preserves_existing_pack(self):
        with TemporaryDirectory() as root:
            data = Path(root) / "Data"
            data.mkdir()
            output = data.parent / "era_hd.pack"
            output.write_bytes(b"previous")
            with ZipFile(data / "H3HDHeroes.zip", "w") as archive:
                archive.writestr("Data/Defs/hero.def/0_0.png", b"invalid")
            with self.assertRaises(OSError):
                build(data.parent, output)
            self.assertEqual(output.read_bytes(), b"previous")
            self.assertEqual(set(data.parent.iterdir()), {output, data})
