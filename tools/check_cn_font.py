#!/usr/bin/env python3
"""Verify every non-ASCII character used in the firmware UI exists in the
generated font_cn.hpp glyph table. Run after editing translated strings.
"""
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
HEADER = ROOT / "include/retrogo/font_cn.hpp"
SOURCES = [ROOT / "src/main.cpp", ROOT / "include/retrogo/controls.hpp"]

text = HEADER.read_text(encoding="utf-8")
covered = set()
for line in text.splitlines():
    m = re.match(r"\s*\{0x([0-9a-fA-F]+),", line)
    if m:
        covered.add(int(m.group(1), 16))

used = set()
for src in SOURCES:
    for line in src.read_text(encoding="utf-8").splitlines():
        for lit in re.findall(r'"([^"\\]*(?:\\.[^"\\]*)*)"', line):
            for ch in lit:
                if ord(ch) >= 128:
                    used.add(ord(ch))

missing = sorted(used - covered)
unused = sorted(covered - used)
print(f"covered by font : {len(covered)}")
print(f"used in UI      : {len(used)}")
print(f"missing glyphs  : {len(missing)} "
      + "".join(f"U+{c:04X}({chr(c)}) " for c in missing))
print(f"extra glyphs    : {len(unused)} (harmless)")

if missing:
    sys.exit("ERROR: add the missing characters to STRINGS in tools/gen_cn_font.py and regenerate")
print("OK: all UI characters are covered by the font")
