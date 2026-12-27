"""Independently walk the exported CUR directories and RIFF chunk boundaries."""
import json
from pathlib import Path
from struct import unpack_from

root = Path(__file__).resolve().parents[1]
out = root / 'dist/Windows'
states = json.loads((root / 'build/states.json').read_text())


def chunks(data):
    while data:
        tag, size = unpack_from('<4sI', data)
        end = 8 + size
        assert end + size % 2 <= len(data)
        yield tag, data[8:end]
        data = data[end + size % 2:]


def check_cur(data, state):
    assert unpack_from('<3H', data) == (0, 2, 5)
    offset = 86
    for i, n in enumerate((24, 32, 48, 64, 96)):
        entry = unpack_from('<4BHHII', data, 6 + i*16)
        hot = tuple(round(v*n/24) for v in state['hotspot_at_24px'])
        size = 40 + 4*n*n + ((n+31)//32)*4*n
        assert entry == (n, n, 0, 0, *hot, size, offset)
        assert unpack_from('<3I2H', data, offset) == (40, n, 2*n, 1, 32)
        offset += size
    assert offset == len(data)


for key, state in states.items():
    if state['frames'] == 1:
        check_cur((out / (key+'.cur')).read_bytes(), state)
    else:
        [(tag, body)] = chunks((out / (key+'.ani')).read_bytes())
        assert tag == b'RIFF' and body[:4] == b'ACON'
        fields = dict(chunks(body[4:]))
        assert unpack_from('<9I', fields[b'anih']) == (36, 48, 48, 0, 0, 0, 0, 1, 1)
        assert fields[b'LIST'][:4] == b'fram'
        frames = list(chunks(fields[b'LIST'][4:]))
        assert len(set(frames)) == len(frames) == state['frames']
        for tag, data in frames:
            assert tag == b'icon'
            check_cur(data, state)

inf = (out/'Install.inf').read_text(encoding='utf-16')
scheme = inf.split('0x00000000,"')[1].split('"')[0].split(',')
assert len(scheme) == 17
for path in scheme:
    assert (out / path.split('\\')[-1]).is_file()
assert (out/'Mochira.exe').read_bytes()[:2] == b'MZ'
print('PASS: 49 Windows cursors, five sizes, 48 frames per ANI, 17 scheme slots')


def embedded_icons(name, expected):
    ico = (root/'build'/f'{name}.ico').read_bytes()
    assert unpack_from('<3H', ico) == (0, 1, len(expected))
    frames = {}
    for i in range(len(expected)):
        w, h, _, _, _, _, size, offset = unpack_from('<4BHHII', ico, 6+16*i)
        assert w == h and size > 0
        frame = ico[offset:offset+size]
        assert len(frame) == size and frame in executable
        frames[w or 256] = frame
    assert frames.keys() == expected
    return frames


executable = (out/'Mochira.exe').read_bytes()
tray_sizes = {16,20,24,32,40,48,64}
app = embedded_icons('mochira', tray_sizes | {128,256})
tray = embedded_icons('tray', tray_sizes)
for n in tray_sizes:
    assert (app[n] == tray[n]) == (n <= 32)
print('PASS: embedded app and tray icons, including dedicated small artwork')
for name, size in (('cursor-tap.pcm',12032),('spin.raw',754*756),('medal.raw',454*481*4),('medal.mp3',239907)):
    data = (root/'build'/name).read_bytes()
    assert len(data) == size and data in executable, name
