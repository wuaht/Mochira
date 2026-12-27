"""Offline composition, not a screenshot of the Windows desktop."""
import subprocess
import sys
from pathlib import Path
from struct import unpack_from
from PIL import Image, ImageDraw

root = Path(__file__).resolve().parents[1]
out = root / 'dist/Windows'
frames = []
payload = bytearray()
for path in sorted(out.glob('*.cur')) + sorted(out.glob('*.ani')):
    data = path.read_bytes()
    if path.suffix == '.ani':
        # The exporter emits one LIST/fram containing icon chunks.
        data = data[data.index(b'framicon')+12:]
    for i in range(5):
        n, _, _, _, x, y, _, offset = unpack_from('<4BHHII', data, 6+i*16)
        image = Image.frombytes('RGBA', (n, n), data[offset+40:offset+40+4*n*n],
                                'raw', 'BGRA', 0, -1)
        payload.extend(bytes((n, x, y)) + image.tobytes('raw', 'BGRA'))
        frames.append((path.stem, n, (x, y), image))

raw = subprocess.check_output([sys.argv[1]], input=payload)
pos = 0


def rendered():
    global pos
    w, h, x, y = unpack_from('<4i', raw, pos)
    end = pos + 16 + 4*w*h
    image = Image.frombytes('RGBA', (w, h), raw[pos+16:end], 'raw', 'BGRA')
    pos = end
    assert 0 <= x < w and 0 <= y < h
    return image, (x, y)


def visible(image):
    # Colour below full transparency is meaningless.
    return Image.composite(image, Image.new('RGBA', image.size), image.getchannel('A').point(bool, '1')).tobytes()


def place(image, hot, color):
    base = Image.new('RGBA', (88, 88), color)
    base.alpha_composite(image, (44-hot[0], 44-hot[1]))
    return base


keys = ['default', 'pointer', 'text', 'ew-resize', 'wait']
sheet = Image.new('RGB', (840, 88*len(keys)), '#25232c')
draw = ImageDraw.Draw(sheet)
for key, n, (x, y), image in frames:
    (rest, a), (held, b), (turned, c), (dragged, d) = (rendered() for _ in range(4))
    crop = rest.crop((a[0]-x, a[1]-y, a[0]-x+n, a[1]-y+n))
    assert visible(crop) == visible(image), (key, n)
    assert bool(held.getchannel('A').getbbox()) == (key != 'none'), (key, n)
    # A quarter turn is lossless and pivots on the hotspot.
    quarter = image.transpose(Image.Transpose.ROTATE_270)
    left, top = c[0]-(n-1-y), c[1]-x
    crop = turned.crop((left, top, left+n, top+n))
    assert visible(crop) == visible(quarter), (key, n)
    if key == 'default':
        # Like lazer, the body is osu! pink at 50 % and the outline stays white. Only 96 px has unblended outline pixels.
        pixels = held.tobytes()
        pixels = [pixels[i:i+4] for i in range(0, len(pixels), 4)]
        pink = sum(all(abs(a-b) < 3 for a, b in zip(p, (255, 102, 170, 128))) for p in pixels)
        assert pink >= n/3, (n, pink)
        # Averaging leaves few pixels at exactly 255.
        assert n < 96 or sum(min(p) >= 250 for p in pixels) >= n, n
    if n == 32 and key in keys:
        row = keys.index(key)*88
        draw.text((18, row+35), key, fill='white')
        for j, color in enumerate(('#25232c', '#fafafa')):
            for i, (img, hot) in enumerate(((rest, a), (held, b), (turned, c), (dragged, d))):
                sheet.paste(place(img, hot, color).convert('RGB'), (120+j*360+i*88, row))
assert pos == len(raw) and len(frames) == 245
sheet.save(root / 'dist/windows-comparison.png')
print('PASS: timing, short release, two buttons, drag rotation, 245 images, tint and hotspots')
