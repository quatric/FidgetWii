"""Shared drawing for icons and banners.

A banner is a lockup: icon | name in Rodin NTLG Bold (not included), with a divider, one "W"
either side of it and one "W" of padding, text and divider in one colour with a small white
glow so it stays readable on dark screens. Backgrounds are transparent unless given."""

import os

from PIL import Image, ImageDraw, ImageFilter, ImageFont

FONT = os.environ.get("BANNER_FONT", os.path.expanduser("~/Library/Fonts.old/FOT-RodinNTLGPro-B.otf"))
CLEAR = (0, 0, 0, 0)
WHITE = (255, 255, 255, 255)  # for formats that cannot be transparent


def trim(image):
    image = image.convert("RGBA")
    return image.crop(image.getchannel("A").getbbox())


def fit(art, width, height, pixel=False):
    """Scaled to fit a box; pixel art is enlarged in whole steps first, to stay sharp."""
    if pixel:
        n = max(1, -(-int(max(width, height)) // max(art.size)))
        art = art.resize((art.width * n, art.height * n), Image.NEAREST)
    scale = min(width / art.width, height / art.height)
    size = (max(1, round(art.width * scale)), max(1, round(art.height * scale)))
    return art.resize(size, Image.LANCZOS)


def square(art, side, margin=0.04, background=CLEAR, pixel=False):
    out = Image.new("RGBA", (side, side), background)
    inner = fit(art, side * (1 - 2 * margin), side * (1 - 2 * margin), pixel)
    out.alpha_composite(inner, ((side - inner.width) // 2, (side - inner.height) // 2))
    return out


def lockup(width, height, art, lines, background=CLEAR, pixel=False):
    H = 1600  # drawn large and scaled down
    art = fit(art, H * 2, H, pixel)
    font = ImageFont.truetype(FONT, 100)
    cap = -font.getbbox("H", anchor="ls")[1]
    leading = 1.12
    text_h = (0.66 if len(lines) > 1 else 0.42) * H
    size = round(100 * text_h / (cap * (1 + leading * (100 / cap) * (len(lines) - 1))))
    font = ImageFont.truetype(FONT, size)
    cap = -font.getbbox("H", anchor="ls")[1]
    step = leading * size
    block = cap + step * (len(lines) - 1)
    w = font.getlength("W")
    text_w = max(font.getlength(line) for line in lines)
    rule = max(2, round(0.035 * H))

    canvas = Image.new("RGBA", (round(art.width + 4 * w + rule + text_w), round(H + 2 * w)), CLEAR)
    ink = Image.new("RGBA", canvas.size, CLEAR)
    draw = ImageDraw.Draw(ink)
    x, mid = w, canvas.height / 2
    canvas.alpha_composite(art, (round(x), round(mid - art.height / 2)))
    x += art.width + w
    rule_h = (H + max(block, text_h)) / 2
    draw.rectangle([x, mid - rule_h / 2, x + rule, mid + rule_h / 2], fill="black")
    x += rule + w
    for i, line in enumerate(lines):
        draw.text((x, mid - block / 2 + cap + i * step), line, font=font, fill="black", anchor="ls")

    reach = 0.022 * H
    glow = ink.getchannel("A").resize((ink.width // 4, ink.height // 4), Image.BILINEAR)
    glow = glow.filter(ImageFilter.MaxFilter(2 * round(reach / 4) + 1))
    glow = glow.filter(ImageFilter.GaussianBlur(reach / 8)).resize(ink.size, Image.BILINEAR)
    halo = Image.new("RGBA", ink.size, (255, 255, 255, 0))
    halo.putalpha(glow.point(lambda v: v * 9 // 10))
    canvas.alpha_composite(halo)
    canvas.alpha_composite(ink)

    out = Image.new("RGBA", (width, height), background)
    scale = min(width / canvas.width, height / canvas.height)
    small = canvas.resize((round(canvas.width * scale), round(canvas.height * scale)), Image.LANCZOS)
    out.alpha_composite(small, ((width - small.width) // 2, (height - small.height) // 2))
    return out


def ds_palette(image):
    """A 16-colour picture whose colour 0 is see-through, as a DS banner wants."""
    alpha = image.getchannel("A")
    flat = Image.new("RGB", image.size, "white")
    flat.paste(image, mask=alpha)
    colours = flat.quantize(15, method=Image.Quantize.MAXCOVERAGE)
    out = Image.new("P", image.size, 0)
    out.putpalette([255, 0, 255] + (colours.getpalette() + [0] * 45)[:45])
    out.putdata([0 if a < 128 else c + 1 for c, a in zip(colours.getdata(), alpha.getdata())])
    return out
