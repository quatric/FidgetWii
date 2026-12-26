#!/usr/bin/env python3
"""Makes every console's icon from assets/spinner.png.

usage: make_icons.py [font file]    (needs Pillow and, for the wide icon, Rodin NTLG Bold)
"""

import os
import sys
from pathlib import Path

if len(sys.argv) > 1:
    os.environ["BANNER_FONT"] = sys.argv[1]
sys.dont_write_bytecode = True
from PIL import Image

from lockup import WHITE, ds_palette, lockup, square, trim

ROOT = Path(__file__).resolve().parent.parent
APP = ROOT / "apps/FidgetWii"
art = trim(Image.open(ROOT / "assets/spinner.png"))

lockup(128, 48, art, ("Fidget", "Wii")).save(APP / "icon.png")  # Homebrew Channel
square(art, 128).save(APP / "icon-wiiu.png")
ds_palette(square(art, 32, 0)).save(APP / "icon-nds.bmp")
# these two formats cannot be transparent
square(art, 48, 0.02, WHITE).convert("RGB").save(APP / "icon-3ds.png")
square(art, 256, 0.06, WHITE).convert("RGB").save(APP / "icon-switch.jpg", quality=95)
