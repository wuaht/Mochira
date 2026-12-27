"""Generate version, native language tables and installation resources."""
import json
from pathlib import Path
import shutil
import subprocess
import wave
from PIL import Image

BASE = Path(__file__).resolve().parents[1]
LANGS = {'en':'Default', 'zh-CN':'ChineseSimplified', 'zh-TW':'ChineseTraditional',
         'ja':'Japanese', 'ko':'Korean'}


def icon(name, sizes, small=None):
    svg = Path('assets/branding') / (name+'.svg')
    png = Path('build') / (name+'.png')
    if shutil.which('inkscape'):
        subprocess.run(['inkscape',svg,'-o',png], check=True)
    else:
        import gi
        gi.require_version('Rsvg','2.0')
        gi.require_foreign('cairo')
        import cairo
        from gi.repository import Rsvg
        side = 1024 if name == 'mochira' else 128
        surface = cairo.ImageSurface(cairo.FORMAT_ARGB32,side,side)
        bounds = Rsvg.Rectangle()
        bounds.width = bounds.height = side
        Rsvg.Handle.new_from_file(str(svg)).render_document(cairo.Context(surface),bounds)
        surface.write_to_png(str(png))
    image = Image.open(png).convert('RGBA')
    # Explorer and the installer also display 16–32 px versions of the app icon.
    frames = {}
    for n in sizes:
        frame = small[n] if small and n <= 32 else image.resize((n,n), Image.Resampling.LANCZOS)
        frame.save(f'build/{name}-{n}.png')
        if n <= 256:
            frames[n] = frame
    image.save(png.with_suffix('.ico'), sizes=[f.size for f in frames.values()],
               append_images=list(frames.values()))
    return frames


def generate(version):
    Path('build').mkdir(exist_ok=True)
    small = icon('tray', [16,20,24,32,40,48,64])
    icon('mochira', [16,20,24,32,40,48,64,128,256,512,1024], small)
    loc = [json.loads((BASE/'locales'/f'{tag}.json').read_text(encoding='utf-8')) for tag in LANGS]
    lines = [f'#define VERSION L"{version}"', 'enum { '+', '.join('TXT_'+k for k in loc[0])+' };',
             'static const wchar_t *const text[5]['+str(len(loc[0]))+'] = {']
    for lang in loc:
        lines.append('    {'+', '.join('L'+json.dumps(lang[k],ensure_ascii=False) for k in loc[0])+'},')
    Path('build/text.h').write_text('\n'.join(lines+['};','']),encoding='utf-8')
    strings = ['[CustomMessages]']
    for tag, lang in zip(LANGS,loc):
        for k in ('start','notice','launch','apply','close'):
            strings.append(f'{tag.replace("-","")}.{k}={lang[k]}')
    Path('build/messages.iss').write_text('\n'.join(strings)+'\n',encoding='utf-8-sig')
    with wave.open('assets/upstream/cursor-tap.wav') as tap:
        assert tap.getparams()[:3] == (2, 2, 44100)
        Path('build/cursor-tap.pcm').write_bytes(tap.readframes(tap.getnframes()))
    # Raw images spare the app an image decoder. The spinner is plain black.
    upstream = Path('assets/upstream')
    Path('build/spin.raw').write_bytes(
        Image.open(upstream/'disc-spin.png').convert('RGBA').getchannel('A').tobytes())
    # The @2x glow lies over the medal, which lazer draws at .41 scale.
    side = (454, 481)
    medal = Image.new('RGBA', side)
    art = Image.open(upstream/'medal-hamsterwheel.png').convert('RGBA')
    art = art.resize([round(v * .41 * side[0]/186) for v in art.size], Image.Resampling.LANCZOS)
    medal.alpha_composite(art, ((side[0]-art.width)//2, (side[1]-art.height)//2))
    medal.alpha_composite(Image.open(upstream/'medal-glow.png').convert('RGBA').resize(
        side, Image.Resampling.LANCZOS))
    Path('build/medal.raw').write_bytes(medal.convert('RGBa').tobytes('raw', 'BGRa'))
    mp3 = (upstream/'medal-get.mp3').read_bytes()
    assert mp3[:3] == b'ID3'
    tag = 10 + sum((b & 127) << s for b, s in zip(mp3[6:10], (21, 14, 7, 0)))
    assert mp3[tag:tag+3] == bytes.fromhex('fffbd0')
    Path('build/medal.mp3').write_bytes(mp3[tag:])
    numeric = version.split('-')[0]
    Path('build/app.rc').write_text(f'''1 ICON "mochira.ico"
2 ICON "tray.ico"
3 RCDATA "cursor-tap.pcm"
4 RCDATA "spin.raw"
5 RCDATA "medal.raw"
6 RCDATA "medal.mp3"
1 VERSIONINFO
 FILEVERSION {numeric.replace(".",",")},0
 PRODUCTVERSION {numeric.replace(".",",")},0
 FILEOS 0x40004
 FILETYPE 1
 BEGIN
 BLOCK "StringFileInfo"
 BEGIN
 BLOCK "040904B0"
 BEGIN
 VALUE "FileDescription", "Mochira"
 VALUE "ProductName", "Mochira"
 VALUE "CompanyName", "Malsa (dm192) and contributors"
 VALUE "OriginalFilename", "Mochira.exe"
 VALUE "FileVersion", "{version}"
 VALUE "ProductVersion", "{version}"
 END
 END
 BLOCK "VarFileInfo"
 BEGIN
 VALUE "Translation", 0x409, 1200
 END
 END
''',encoding='ascii')
