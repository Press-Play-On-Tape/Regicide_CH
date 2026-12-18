#!/usr/bin/env python3
"""Makes the first art/*.png from the Pokitto originals (original/src/images).

    python3 scripts/convert_pokitto_art.py [--force] [Name ...]

The Pokitto drew on 220 x 176; CHGame has 128 x 128. Each image is either
kept as it was (small icons), shrunk (pictures: each new pixel takes the
colour that covers most of the old pixels under it), or rebuilt from its
edges at a new size (frames: the corners and borders kept, the middle
refilled). The pictures' lettering on the play screen (captions, labels,
numbers) is not converted: the game writes it in the 3 x 5 font.

It reads the Pokitto's .h files (exact palette indices, colour 14 = clear)
and writes indexed PNGs in the game's palette (scripts/make_art.py's PAL,
where the Pokitto's 14 and 15 change places: 15 is clear).

A PNG already in art/ is left alone, so your edits are safe, unless you
name it or pass --force. Then run python3 scripts/make_art.py.
"""
import re
import sys
from pathlib import Path

from PIL import Image

ROOT = Path(__file__).resolve().parent.parent
SRC = ROOT / "original" / "src" / "images"
ART = ROOT / "art"

sys.path.insert(0, str(ROOT / "scripts"))
from make_art import PAL, CLEAR  # noqa: E402

KEEP, SCALE, SLICE, CROP = "keep", "scale", "slice", "crop"

# name: (how, ...). SCALE: new w, h. SLICE: new w, h, border, (x, y) of the
# fill colour, clear the middle of lettering. CROP: x, y, w, h. A name maps to
# the Pokitto image of the same name unless "from" says otherwise.
SPECS = {
    # Cards: 40 x 70 on the Pokitto, 24 x 40 here.
    "Card_Front_Normal":    (SLICE, 24, 40, 3, (20, 35)),
    "Card_Front_Highlight": (SLICE, 24, 40, 3, (20, 35)),
    "Card_Back":            (SCALE, 24, 40),
    "Card_Placeholder":     (SCALE, 24, 40, "Card_Placeholder", (1, 0, 40, 70)),
    "Logo":                 (SCALE, 13, 13),

    # The court, about 0.55 of their size.
    **{f"{r}_{s}": (SCALE, w, h) for r, w, h in (("Jack", 20, 34), ("Queen", 19, 35), ("King", 20, 36))
       for s in ("Spades", "Clubs", "Diamonds", "Hearts")},

    # Suits and the cards' big numbers: small enough to keep.
    **{f"{s}_{k}": (KEEP,) for s in ("Spades", "Clubs", "Diamonds", "Hearts")
       for k in ("Coloured", "Coloured_Rot", "Disabled")},
    **{f"Number_Large_{i:02d}": (KEEP,) for i in range(11)},

    # The attack's swooshes over the enemy.
    **{f"Swoosh_{i:02d}": (SCALE, 11, 11) for i in range(4)},

    # The play screen's panels and buttons (the buttons' words are drawn in the font).
    "RightSidePanel":       (CROP, 0, 0, 40, 32),
    "LegendPanel":          (SLICE, 38, 37, 2, (30, 20)),
    "Button_Normal":        (SLICE, 39, 9, 2, (6, 6), "Button_Attack"),
    "Button_Grey":          (SLICE, 39, 9, 2, (6, 6), "Button_Attack_Grey"),
    "Button_Highlight":     (SLICE, 39, 9, 2, (6, 6), "Button_Attack_Highlight"),

    # Title, menus and the ends of the game (0.58 across; the background is
    # stretched down to fill the taller screen).
    "Background":           (SCALE, 64, 128),
    **{n: (SCALE, 72, 47) for n in ("Title_01_Top", "Title_01_F1_Top", "Title_01_F2_Top", "Title_01_F3_Top", "Title_01_F4_Top")},
    **{n: (SCALE, 100, 31) for n in ("Title_01_Bot", "Title_01_F2_Bot", "Title_01_F3_Bot", "Title_01_F4_Bot", "Title_01_F5_Bot")},
    "Title_02":             (SCALE, 98, 17),
    "SwapPlayers":          (SCALE, 99, 16),
    "Winner":               (SCALE, 113, 13),
    "HowToPlay":            (SCALE, 72, 12),
    "NumberOfPlayers":      (SCALE, 54, 16),
    **{f"NumberOfPlayers_{i:02d}": (SCALE, 9, 13) for i in range(1, 5)},
    "Arrow_Left":           (KEEP,),
    "Arrow_Right":          (KEEP,),
    **{f"Sound_{k}": (KEEP,) for k in ("Both", "Music", "SFX", "None")},
    "Blood":                (SCALE, 128, 49),
    "YouDiedText":          (SCALE, 80, 20),
}


def read_h(name):
    """A Pokitto image (w, h, then 4 bpp rows, high nibble first) as rows of game colours."""
    hits = list(SRC.rglob(f"{name}.h"))
    if not hits:
        sys.exit(f"no {name}.h under {SRC.relative_to(ROOT)}")
    text = hits[0].read_text()
    body = text[text.index("{") + 1:text.rindex("}")]
    nums = [int(v, 0) for v in re.findall(r"0x[0-9a-fA-F]+|\d+", body)]
    w, h, data = nums[0], nums[1], nums[2:]
    stride = (w + 1) // 2
    swap = {14: CLEAR, 15: 14}               # the Pokitto's clear 14, and its 15 (peach) as 14
    rows = []
    for y in range(h):
        row = []
        for x in range(w):
            b = data[y * stride + x // 2]
            c = b >> 4 if x % 2 == 0 else b & 15
            row.append(swap.get(c, c))
        rows.append(row)
    return rows


def crop(px, x, y, w, h):
    return [row[x:x + w] for row in px[y:y + h]]


def scale(px, nw, nh):
    """Each new pixel: the colour covering most of the source area under it."""
    h, w = len(px), len(px[0])
    sx, sy = w / nw, h / nh
    out = []
    for j in range(nh):
        y0, y1 = j * sy, (j + 1) * sy
        row = []
        for i in range(nw):
            x0, x1 = i * sx, (i + 1) * sx
            weight = {}
            for yy in range(int(y0), min(h, int(y1 + 0.999))):
                wy = min(y1, yy + 1) - max(y0, yy)
                if wy <= 0:
                    continue
                for xx in range(int(x0), min(w, int(x1 + 0.999))):
                    wx = min(x1, xx + 1) - max(x0, xx)
                    if wx <= 0:
                        continue
                    c = px[yy][xx]
                    # Dark outlines and lettering are thin: weigh them up a little
                    # so they survive the shrink.
                    k = 1.35 if c in (0, 1, 2) else 1.0
                    weight[c] = weight.get(c, 0) + wx * wy * k
            row.append(max(weight, key=lambda c: (weight[c], c != CLEAR)))
        out.append(row)
    return out


def slice9(px, nw, nh, b, fill_at):
    """The corners and edges (b wide) kept, the edges cut to fit, the middle one colour."""
    h, w = len(px), len(px[0])
    fill = px[fill_at[1]][fill_at[0]]
    out = [[fill] * nw for _ in range(nh)]

    def src(i, n_new, n_old):
        if i < b:
            return i
        if i >= n_new - b:
            return n_old - (n_new - i)
        return None                         # the middle

    for y in range(nh):
        sy = src(y, nh, h)
        for x in range(nw):
            sx = src(x, nw, w)
            if sx is not None and sy is not None:
                out[y][x] = px[sy][sx]
            elif sy is not None:
                out[y][x] = px[sy][b]       # top / bottom edge
            elif sx is not None:
                out[y][x] = px[b][sx]       # left / right edge
    return out


def save(name, px):
    im = Image.new("P", (len(px[0]), len(px)))
    flat = [c for p in PAL for c in p]
    im.putpalette(flat + [0] * (768 - len(flat)))
    im.putdata([c for row in px for c in row])
    im.info["transparency"] = CLEAR
    im.save(ART / f"{name}.png", transparency=CLEAR)


def convert(name, spec):
    how = spec[0]
    if how == KEEP:
        return read_h(name)
    if how == CROP:
        return crop(read_h(name), *spec[1:5])
    if how == SCALE:
        px = read_h(spec[3] if len(spec) > 3 else name)
        if len(spec) > 4:
            px = crop(px, *spec[4])
        return scale(px, spec[1], spec[2])
    if how == SLICE:
        return slice9(read_h(spec[5] if len(spec) > 5 else name), *spec[1:5])
    raise ValueError(how)


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    force = "--force" in sys.argv
    names = args or list(SPECS)
    ART.mkdir(exist_ok=True)
    made = kept = 0
    for name in names:
        if name not in SPECS:
            sys.exit(f"{name}: not one of the converted images")
        if (ART / f"{name}.png").exists() and not (force or args):
            kept += 1
            continue
        save(name, convert(name, SPECS[name]))
        made += 1
    print(f"{made} written, {kept} already in art/ (kept)")


if __name__ == "__main__":
    main()
