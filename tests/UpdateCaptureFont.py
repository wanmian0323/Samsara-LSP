"""Regenerate the existing Chinese subset with the capture-setting label glyphs.
Usage: py tests/UpdateCaptureFont.py SOURCE_VARIABLE_TTF OUTPUT_SUBSET_TTF
Requires fonttools. SOURCE is the upstream Google Fonts Noto Sans SC variable font.
"""
import sys
from fontTools.ttLib import TTFont
from fontTools.varLib.instancer import instantiateVariableFont
from fontTools import subset
source_path, output_path = sys.argv[1:]
existing = TTFont(output_path)
unicodes = set(existing.getBestCmap()) | {0x9632, 0x5F55, 0x5C4F}
existing.close()
font = instantiateVariableFont(TTFont(source_path), {"wght": 400}, inplace=True)
subsetter = subset.Subsetter(options=subset.Options())
subsetter.populate(unicodes=unicodes)
subsetter.subset(font)
assert unicodes.issubset(font.getBestCmap()), "Upstream font is missing required glyphs"
font.save(output_path)
print(f"Verified {len(unicodes)} glyph mappings, including capture-setting label")
