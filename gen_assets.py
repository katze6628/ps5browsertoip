
#!/usr/bin/env python3
"""Generates build/param.json (with deeplinkUri = URL) and build/icon0.png.

Usage: gen_assets.py <url> <title_id> <name> <output_directory>
"""
import json
import re
import sys
from pathlib import Path


def fail(msg):
    sys.exit(f"gen_assets: {msg}")


def make_param(url, title_id, name):
    label = (re.sub(r"[^A-Z0-9]", "", name.upper()) + "0" * 16)[:16]
    return {
        "addcont": {"serviceIdForSharing": [" " * 19] * 7},
        "ageLevel": {"US": 0, "default": 0},
        "applicationCategoryType": 65536,  # 65536 = Media tab
        "applicationDrmType": "free",
        "attribute": 0,
        "attribute2": 0,
        "attribute3": 0,
        "conceptId": "0",
        "contentBadgeType": 2,
        "contentId": f"IV9999-{title_id}_00-{label}",
        "contentVersion": "01.000.000",
        "deeplinkUri": url,
        "localizedParameters": {
            "defaultLanguage": "en-US",
            "en-US": {"titleName": name},
            "nl-NL": {"titleName": name},
        },
        "masterVersion": "01.00",
        "pubtools": {"creationDate": "2026-12-10 12:00:00", "toolVersion": "1.21"},
        "requiredSystemSoftwareVersion": "0x0000000000000000",
        "sdkVersion": "0x0000000000000000",
        "titleId": title_id,
        "versionFileUri": " " * 255,
    }


def make_icon(path, caption):
    try:
        from PIL import Image, ImageDraw, ImageFont
    except ImportError:
        fail("Pillow is missing. Install it using: pip install pillow")

    size = 512
    img = Image.new("RGBA", (size, size), (0, 0, 0, 255))
    d = ImageDraw.Draw(img)

    # Vertical gradient, dark blue to bright blue
    for y in range(size):
        t = y / (size - 1)
        d.line([(0, y), (size, y)],
               fill=(int(10 + 10 * t), int(30 + 60 * t), int(80 + 130 * t), 255))

    # Globe
    cx, cy, r = size // 2, 215, 120
    white = (255, 255, 255, 255)
    d.ellipse([cx - r, cy - r, cx + r, cy + r], outline=white, width=12)
    d.ellipse([cx - r // 2, cy - r, cx + r // 2, cy + r], outline=white, width=8)
    d.line([(cx, cy - r), (cx, cy + r)], fill=white, width=8)
    d.line([(cx - r, cy), (cx + r, cy)], fill=white, width=8)

    for dy in (-r // 2, r // 2):
        half = int((r * r - dy * dy) ** 0.5)
        d.line([(cx - half, cy + dy), (cx + half, cy + dy)], fill=white, width=6)

    font = None
    for f in ("DejaVuSans-Bold.ttf",
              "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf"):
        try:
            font = ImageFont.truetype(f, 44)
            break
        except OSError:
            pass

    font = font or ImageFont.load_default()
    w = d.textlength(caption, font=font)

    while w > size - 40 and getattr(font, "size", 0) > 16:
        font = font.font_variant(size=font.size - 2)
        w = d.textlength(caption, font=font)

    d.text(((size - w) / 2, 380), caption, font=font, fill=white)
    img.save(path, "PNG")  # 512x512, 32-bit RGBA


def main():
    if len(sys.argv) != 5:
        fail(__doc__)

    url, title_id, name, out = sys.argv[1:]

    if not re.fullmatch(r"https?://[A-Za-z0-9.\-\[\]:]+(/[A-Za-z0-9._~:/?#@!$&'()*+,;=%\-]*)?", url):
        fail(f"Invalid URL: {url!r} (expected, for example, http://YOUR_SERVER_IP:8080/)")

    if len(url) > 255:
        fail("URL exceeds 255 characters")

    if not re.fullmatch(r"[A-Z]{4}[0-9]{5}", title_id):
        fail("TITLE_ID must contain 4 uppercase letters followed by 5 digits, e.g. IPBR00001")

    out = Path(out)
    out.mkdir(parents=True, exist_ok=True)

    (out / "param.json").write_text(
        json.dumps(make_param(url, title_id, name), indent=2, ensure_ascii=False) + "\n",
        encoding="utf-8"
    )

    host = re.sub(r"^https?://", "", url).split("/")[0]
    make_icon(out / "icon0.png", host)


if __name__ == "__main__":
    main()
