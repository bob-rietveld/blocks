"""Makes resources/fonts from the fonts of Substance (src/lib/pdf/fonts and site/website there).

    uv run --with fonttools --with brotli tools/fonts.py PATH/TO/substance

Keeps Latin, punctuation, arrows and mathematical signs, and Greek for code; macOS has the rest.
"""
import sys
from pathlib import Path
from fontTools.subset import Options, Subsetter
from fontTools.ttLib import TTFont
from fontTools.varLib.instancer import instantiateVariableFont

root = Path(sys.argv[1])
fonts = root / "src/lib/pdf/fonts"
out = Path(__file__).parent.parent / "resources/fonts"
RANGES = [(0x20, 0x17F), (0x18F, 0x18F), (0x192, 0x192), (0x1A0, 0x1B0), (0x218, 0x21B), (0x2B0, 0x2FF), (0x300, 0x36F),
          (0x1E80, 0x1E9E), (0x1EA0, 0x1EF9), (0x2000, 0x206F), (0x2070, 0x209F), (0x20A0, 0x20BF), (0x2100, 0x214F),
          (0x2190, 0x21FF), (0x2200, 0x22FF), (0x2300, 0x23FF), (0x2500, 0x25FF), (0xFB01, 0xFB02)]


def cut(font, name, tighter=0.0):
    keep = Options()
    more = []
    keep.hinting = False
    keep.layout_features = ["kern", "mark", "mkmk", "ccmp", "locl", "liga", "calt", "tnum"]
    if name.startswith("JetBrains"):
        more = [(0x370, 0x3FF)]
        # Without its ligatures, which draw <- as an arrow that nobody can type.
        keep.layout_features = ["mark", "mkmk", "ccmp", "locl"]
    keep.name_IDs = [0, 1, 2, 3, 4, 5, 6, 13, 14, 16, 17]
    s = Subsetter(keep)
    s.populate(unicodes=[c for a, z in RANGES + more for c in range(a, z + 1)])
    s.subset(font)
    if tighter:
        # The window can't set letters closer, so the font for large titles does.
        by = round(font["head"].unitsPerEm * tighter)
        for g, (wide, left) in font["hmtx"].metrics.items():
            if wide > by:
                font["hmtx"].metrics[g] = (wide - by, left)
        for n in font["name"].names:
            if n.nameID in (1, 4, 6, 16):
                old = n.toUnicode()
                n.string = old.replace("Inter Tight", "Inter Tight Title").replace("InterTight", "InterTightTitle")
    font.save(out / name)
    print(name, (out / name).stat().st_size)


out.mkdir(parents=True, exist_ok=True)
for name in ["Newsreader-Regular", "Newsreader-Italic", "Newsreader-SemiBold", "Newsreader-SemiBoldItalic", "JetBrainsMono-Regular"]:
    cut(TTFont(fonts / f"{name}.ttf"), f"{name}.ttf")
for name, weight, tighter in [("Regular", 400, 0), ("Medium", 500, 0), ("SemiBold", 600, 0), ("Title", 600, 0.03)]:
    wide = TTFont(root / "site/website/inter-tight.woff2")
    wide.flavor = None
    cut(instantiateVariableFont(wide, {"wght": weight}, updateFontNames=True), f"InterTight-{name}.ttf", tighter)
