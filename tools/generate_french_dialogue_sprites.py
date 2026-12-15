"""Build the French dialogue and HUD sprites for engines that load fonts before fontmbs."""
import json
from functools import lru_cache
from pathlib import Path

from PIL import Image

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "sprites/localization/fr-text"
GLYPHS = json.loads((ROOT / "translations/native-glyphs.json").read_text(encoding="utf-8"))


@lru_cache(maxsize=None)
def glyph(bank, character):
    page, index = (0, ord(character)) if character.isascii() else GLYPHS[character]
    path = ROOT / "sprites" / bank / f"{page:02x}.png"
    with Image.open(path) as sheet:
        width, height = sheet.width // 16, sheet.height // 16
        x, y = index % 16 * width, index // 16 * height
        box = (x, y, x + width, y + height)
        image = sheet.crop(box).convert("RGBA")
    bounds = image.getbbox(alpha_only=True)
    mask_bank = bank.replace("font", "fontmask", 1)
    with Image.open(ROOT / "sprites" / mask_bank / path.name) as mask:
        opacity = mask.crop(box).convert("L").point(lambda value: value if value >= 16 else 0)
    image.putalpha(opacity)
    if bounds is None:
        return None, width // 3
    left, _, right, _ = bounds
    return image.crop((left, 0, right, height)), right - left + width // 10


def render(lines, destination, bank="font6", spacing=18):
    rows = [[glyph(bank, character) for character in line] for line in lines]
    width = max(1, max(sum(advance for _, advance in row) for row in rows))
    canvas = Image.new("RGBA", (width, len(rows) * spacing))
    for row_index, row in enumerate(rows):
        x = 0
        for image, advance in row:
            if image is not None:
                canvas.alpha_composite(image, (x, row_index * spacing))
            x += advance

    indexed = canvas.convert("RGB").quantize(colors=255)
    palette = [0, 0, 0] + indexed.getpalette()[:765]
    pixels = bytes(index + 1 if alpha else 0
                   for index, alpha in zip(indexed.tobytes(), canvas.getchannel("A").tobytes()))
    sprite = Image.frombytes("P", canvas.size, pixels)
    sprite.putpalette(palette + [0] * (768 - len(palette)))
    sprite.save(destination, transparency=0, bits=8)

    # OpenBOR reads the palette index of the companion sprite as opacity.
    mask = Image.frombytes("P", canvas.size, canvas.getchannel("A").tobytes())
    mask.putpalette([value for index in range(256) for value in (index, index, index)])
    mask.save(destination.with_name(destination.stem + "-mask.png"), transparency=0, bits=8)


def render_hud_energy():
    # The HUD's Cosmos label uses the original pixel font (font 0).
    with Image.open(ROOT / "sprites/font.gif") as font:
        cell = font.width // 16
        columns = []
        for character in "Energie":
            index = ord(character)
            x, y = index % 16 * cell, index // 16 * cell
            glyph = font.crop((x, y, x + cell, y + cell))
            right = glyph.point([0] + [255] * 255, mode="L").getbbox()[2]
            columns.append(glyph.crop((0, 0, right, cell)))
        width = sum(glyph.width for glyph in columns) + len(columns) - 1
        assert width <= 66
        label = Image.new("P", (width, cell + 2))
        palette = font.getpalette()
        label.putpalette(palette + [0] * (768 - len(palette)))
        x = 0
        for glyph in columns:
            label.paste(glyph, (x, 2))
            x += glyph.width + 1
        # The acute accent follows the one-pixel strokes of the original E.
        white = font.getpalette()[:768]
        ink = next(i for i in range(1, len(white) // 3) if white[3*i:3*i+3] == [255, 255, 255])
        label.putpixel((5, 0), ink)
        label.putpixel((4, 1), ink)
        label.save(OUT / "energy.png", transparency=0, bits=8)
        mask = Image.frombytes("P", label.size, label.point([0] + [255] * 255, mode="L").tobytes())
        mask.putpalette([channel for value in range(256) for channel in (value, value, value)])
        mask.save(OUT / "energy-mask.png", transparency=0, bits=8)


def main():
    layouts = json.loads((ROOT / "reports/native-localization-layouts.json").read_text(encoding="utf-8"))
    OUT.mkdir(parents=True, exist_ok=True)
    for key, layout in layouts.items():
        language, *parts = key.split(":")
        if language == "fr":
            render(layout["lines"], OUT / ("-".join(parts) + ".png"))
    render_hud_energy()


if __name__ == "__main__":
    main()
