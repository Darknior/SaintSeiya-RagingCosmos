"""Build the French dialogue and HUD sprites for engines that load fonts before fontmbs."""
import json
import unicodedata
from functools import lru_cache
from pathlib import Path

from PIL import Image

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "sprites/localization/fr-text"
GLYPHS = json.loads((ROOT / "translations/native-glyphs.json").read_text(encoding="utf-8"))
# Match the narrowest text column in dialog_panel.c after portrait and margins.
DIALOGUE_WIDTH = 221
CUSTOM_DIALOGUE_LINES = {
    "temple0-tremi-ending-3": ["Nous devons nous dépêcher", "et trouver de l’aide !"],
    "temple0-tremi-ending-4": ["Le temps joue contre nous,", "et la vie de Saori dépend", "de nous !"],
    "libra-intro-2": ["Il est vivant !", "Je sens encore son cosmos."],
    "temple2A-coliseum-1": ["C’est à cet endroit que tu as", "obtenu l’armure de Pégase,", "pas vrai ?"],
    "temple2A-coliseum-3": ["C’est ce jour-là que j’ai", "ressenti toute la puissance", "du Cosmos !"],
    "temple2A-seiya-intro-1": ["Dépêchons-nous les amis,", "il ne nous reste que 11 heures", "pour sauver Athéna !"],
}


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


@lru_cache(maxsize=None)
def hud_dialogue_glyph(character):
    substitutions = {"’": "'", "‘": "'", "…": "...", "–": "-", "—": "-", "œ": "oe", "Œ": "OE", "«": '"', "»": '"'}
    value = unicodedata.normalize("NFD", substitutions.get(character, character))
    letters = [c for c in value if c.isascii() and 32 <= ord(c) < 127]
    if not letters or character.isspace():
        return None, 4
    with Image.open(ROOT / "sprites/font.gif") as font:
        cell = font.width // 16
        parts = []
        for letter in letters:
            index = ord(letter)
            x, y = index % 16 * cell, index // 16 * cell
            glyph = font.crop((x, y, x + cell, y + cell))
            opacity = glyph.point([0] + [255] * 255, mode="L")
            bounds = opacity.getbbox()
            if bounds is None:
                continue
            glyph = glyph.convert("RGBA")
            glyph.putalpha(opacity)
            parts.append(glyph.crop((0, 0, bounds[2], cell)))
    if not parts:
        return None, 4
    width = sum(part.width + 1 for part in parts)
    glyph = Image.new("RGBA", (width, 12))
    x = 0
    for part in parts:
        glyph.alpha_composite(part, (x, 2))
        x += part.width + 1
    accents = {
        "\u0300": ((0, 0), (1, 1)), "\u0301": ((1, 0), (0, 1)),
        "\u0302": ((0, 1), (1, 0), (2, 1)), "\u0308": ((0, 0), (2, 0)),
        "\u0327": ((1, 10), (0, 11)),
    }
    for accent in value:
        for px, py in accents.get(accent, ()):
            glyph.putpixel((min(width - 1, (width - 2) // 2 + px), py), (255, 255, 255, 255))
    return glyph, width


def render(lines, destination, bank="font6", spacing=18):
    rows = [[hud_dialogue_glyph(character) if bank == "hud-pixel" else glyph(bank, character)
             for character in line] for line in lines]
    if bank == "hud-pixel":
        for line, row in zip(lines, rows):
            overflow = sum(advance for _, advance in row) - DIALOGUE_WIDTH
            spaces = [i for i, character in enumerate(line) if character.isspace()]
            trailing_space = [
                i for i, (image, advance) in enumerate(row)
                if image is not None and image.getbbox(alpha_only=True)[2] < advance
            ]
            # Adjust advances only. Every pixel of each glyph and accent is kept.
            positions = spaces * 2 + trailing_space
            for index in positions:
                if overflow <= 0:
                    break
                image, advance = row[index]
                row[index] = image, advance - 1
                overflow -= 1
            if overflow > 0:
                raise ValueError(f"{destination.name}: dialogue line is too wide: {line!r}")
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


def dialogue_layouts(layouts):
    french = {key[3:].replace(":", "-"): layout["lines"]
              for key, layout in layouts.items() if key.startswith("fr:")}
    return french | CUSTOM_DIALOGUE_LINES


def main():
    layouts = json.loads((ROOT / "reports/native-localization-layouts.json").read_text(encoding="utf-8"))
    OUT.mkdir(parents=True, exist_ok=True)
    for name, lines in dialogue_layouts(layouts).items():
        render(lines, OUT / (name + ".png"), bank="hud-pixel")
    render_hud_energy()


if __name__ == "__main__":
    main()
