"""Verify APK has no standalone font entries and embeds every source font in each ABI library."""
from pathlib import Path
import sys
import zipfile
apk = Path(sys.argv[1])
fonts = list(Path(sys.argv[2]).glob("*.ttf"))
assert len(fonts) == 8, f"Expected 8 input fonts, got {len(fonts)}"
with zipfile.ZipFile(apk) as archive:
    standalone = [name for name in archive.namelist() if name.lower().endswith((".ttf", ".otf", ".ttc", ".woff", ".woff2"))]
    assert not standalone, standalone
    print("PASS APK contains no standalone font files")
    libraries = [name for name in archive.namelist() if name.endswith("/libsamsara_ui.so")]
    assert len(libraries) == 2, libraries
    for name in libraries:
        data = archive.read(name)
        for font in fonts:
            assert data.find(font.read_bytes()) >= 0, f"Missing embedded font: {name} / {font.name}"
        print(f"PASS {name}: all 8 original font byte sequences embedded")
    for name in ("NotoSansSC-OFL.txt", "googlesans-OFL.txt"):
        assert "assets/licenses/" + name in archive.namelist()
    print("PASS font license notices retained")
