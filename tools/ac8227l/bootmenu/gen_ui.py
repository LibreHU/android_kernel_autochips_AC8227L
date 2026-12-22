#!/usr/bin/env python3
"""
gen_ui.py - interface du menu de demarrage JCAC10003 / AC8227L (couleurs du theme TWRP)
  -> ui_data.h (sprites RLE 0xNNRRGGBB : NN = longueur-1) + apercus PNG (preview/)

Rendus paysage natifs 1024x600, 1280x720 et 1280x800. Cartes empilees : seule la coordonnee Y du tactile
sert au choix, donc un axe X inverse (pointercal.xml de certaines dalles Jancar) ne change rien.
Derive du menu UJC201 / AC8257 (android_device_alps_ac8257_demo, branche twrp, tools/bootmenu).
"""
import math, os, sys
from itertools import groupby
from PIL import Image, ImageDraw, ImageFilter, ImageFont

HERE = os.path.dirname(os.path.abspath(__file__))
AUTOBOOT = int(sys.argv[1]) if len(sys.argv) > 1 else 3
# Logical units. Rasterize fonts and icons at an integer multiple of native resolution.
W = 1024
SIZES = [(1024, 600), (1280, 720), (1280, 800)]
BG, ACC, ACC_D, TXT = (0x1A,) * 3, (0x00, 0x90, 0xCA), (0x00, 0x75, 0xA4), (0xEE,) * 3
CARD, SUB, HINT, TRACK = (0x26,) * 3, (0x9E,) * 3, (0x78,) * 3, (0x33,) * 3
CARDS = [  # (titre, sous-titre) -- de haut en bas : TWRP, Android (defaut), Fastboot
    ('TWRP', 'Recovery'), ('Android', 'Normal boot'), ('Fastboot', 'Bootloader')]
CX, CW, CR = 40, 944, 18
MSGS = ['Starting Android in %d s' % n for n in range(AUTOBOOT, 0, -1)] + [
    'Starting Android…', 'Autoboot paused — tap a card',
    'Rebooting to TWRP…', 'Rebooting to Fastboot…']

def mix(c, a, k):
    return tuple(int(round(x + (y - x) * k)) for x, y in zip(c, a))

def icon(d, kind, cx, cy, col, s):
    """icones dessinees en primitives (pas d'image tierce)"""
    cx, cy = s(cx), s(cy)
    if kind == 0:   # recovery : fleche circulaire
        r, w = s(22), s(7)
        d.arc([cx - r, cy - r, cx + r, cy + r], -5, 295, fill=col, width=w)
        t = math.radians(295); rm = r - w / 2
        px, py = cx + rm * math.cos(t), cy + rm * math.sin(t)
        tx, ty = -math.sin(t), math.cos(t)
        nx, ny = math.cos(t), math.sin(t)
        L, B = s(15), s(11)
        d.polygon([(px + tx * L, py + ty * L), (px + nx * B, py + ny * B), (px - nx * B, py - ny * B)], fill=col)
    elif kind == 1:  # demarrer : triangle "lecture"
        p = [(cx - s(13), cy - s(22)), (cx - s(13), cy + s(22)), (cx + s(24), cy)]
        d.polygon(p, fill=col)
    else:           # bootloader : eclair
        p = [(cx + s(4), cy - s(28)), (cx - s(18), cy + s(4)), (cx - s(2), cy + s(4)),
             (cx - s(6), cy + s(28)), (cx + s(18), cy - s(6)), (cx + s(2), cy - s(6))]
        d.polygon(p, fill=col)

class Layout:
    def __init__(self, width, height):
        self.size = width, height
        self.scale = width / W
        self.h = int(height / self.scale)
        # Distribute the height change over the three cards and the gaps.
        delta = (self.h - 600) // 4
        self.ch = 112 + delta
        self.cy = [104, 230 + delta + delta // 2, 356 + 3 * delta]
        self.prog = (40, self.h - 106, 944, 6)
        self.msg = (40, self.h - 92, 944, 50)

    def pixels(self, box):
        x, y, w, h = box
        px = lambda n: round(n * self.scale)
        return px(x), px(y), px(x + w) - px(x), px(y + h) - px(y)


def render(layout, pressed=-1, msg=None):
    H, CH, CY = layout.h, layout.ch, layout.cy
    PROG, MSG = layout.prog, layout.msg
    S = 3 if layout.scale == 1 else 5
    def s(v): return int(round(v * S))
    def F(n, size):
        return ImageFont.truetype(os.path.join(HERE, 'fonts', 'Roboto-%s.ttf' % n), size * S)

    im = Image.new('RGB', (W * S, H * S), BG)
    d = ImageDraw.Draw(im)
    d.rectangle([0, 0, s(W), s(26)], fill=ACC_D)
    d.text((s(20), s(13)), 'JCAC10003 · AC8227L', font=F('Medium', 15), fill=TXT, anchor='lm')
    d.text((s(W - 20), s(13)), 'bootmenu 1.0', font=F('Medium', 15), fill=TXT, anchor='rm')
    d.rectangle([0, s(26), s(W), s(84)], fill=ACC)
    d.text((s(32), s(55)), 'Boot menu', font=F('Medium', 28), fill=(255, 255, 255), anchor='lm')
    d.text((s(W - 32), s(55)), 'Choose what to start', font=F('Regular', 19),
           fill=mix(ACC, (255, 255, 255), 0.75), anchor='rm')
    sh = Image.new('L', im.size, 0); sd = ImageDraw.Draw(sh)
    for y in CY:
        sd.rounded_rectangle([s(CX), s(y + 4), s(CX + CW), s(y + CH + 4)], s(CR), fill=110)
    sh = sh.filter(ImageFilter.GaussianBlur(s(8)))
    im.paste((0, 0, 0), (0, 0), sh)
    d = ImageDraw.Draw(im)
    for i, y in enumerate(CY):
        main = (i == 1)
        fill = ACC if main else CARD
        if i == pressed: fill = mix(fill, (255, 255, 255), 0.18 if main else 0.10)
        d.rounded_rectangle([s(CX), s(y), s(CX + CW), s(y + CH)], s(CR), fill=fill)
        icx, icy = CX + 70, y + CH / 2
        circ = mix(fill, (255, 255, 255), 0.22) if main else mix(fill, ACC, 0.22)
        d.ellipse([s(icx - 40), s(icy - 40), s(icx + 40), s(icy + 40)], fill=circ)
        icon(d, i, icx, icy, (255, 255, 255) if main else ACC, s)
        d.text((s(CX + 136), s(icy - 14)), CARDS[i][0], font=F('Medium', 34),
               fill=(255, 255, 255) if main else TXT, anchor='lm')
        d.text((s(CX + 136), s(icy + 24)), CARDS[i][1], font=F('Regular', 21),
               fill=mix(fill, (255, 255, 255), 0.8) if main else SUB, anchor='lm')
        if main:
            px, py = CX + CW - 100, y + CH / 2 - 15
            d.rounded_rectangle([s(px), s(py), s(px + 76), s(py + 30)], s(15), fill=mix(fill, (255, 255, 255), 0.25))
            d.text((s(px + 38), s(py + 15)), 'AUTO', font=F('Medium', 15), fill=(255, 255, 255), anchor='mm')
    d.rectangle([s(PROG[0]), s(PROG[1]), s(PROG[0] + PROG[2]) - 1, s(PROG[1] + PROG[3]) - 1], fill=TRACK)
    if msg is not None:
        d.text((s(W / 2), s(MSG[1] + MSG[3] / 2)), msg, font=F('Regular', 25), fill=TXT, anchor='mm')
    d.text((s(W / 2), s(H - 22)), 'Tap a card to choose', font=F('Regular', 17), fill=HINT, anchor='mm')
    return im.resize(layout.size, Image.BOX)

def rle(img, box):
    x, y, w, h = box
    raw = img.crop((x, y, x + w, y + h)).tobytes()  # RGB; getdata() goes away in Pillow 14
    px = zip(raw[0::3], raw[1::3], raw[2::3])
    for (r, g, b), run in groupby(px):
        count = sum(1 for _ in run)
        while count:
            length = min(count, 256)
            yield ((length - 1) << 24) | (r << 16) | (g << 8) | b
            count -= length


def sprites(layout, preview):
    base = render(layout)
    base.save(os.path.join(preview, 'bootmenu.png'))
    render(layout, pressed=0, msg=MSGS[AUTOBOOT + 2]).save(os.path.join(preview, 'bootmenu_twrp.png'))
    yield 'BASE', (0, 0, *layout.size), base
    for i, y in enumerate(layout.cy):
        yield 'CARD%d_P' % i, layout.pixels((CX, y, CW, layout.ch)), render(layout, pressed=i)
    for k, m in enumerate(MSGS):
        yield 'MSG%d' % k, layout.pixels(layout.msg), render(layout, msg=m)


def main():
    data, tables = [], []
    for width, height in SIZES:
        layout = Layout(width, height)
        preview = os.path.join(HERE, 'preview', '%dx%d' % (width, height))
        os.makedirs(preview, exist_ok=True)
        names, entries = [], []
        for name, box, img in sprites(layout, preview):
            offset = len(data)
            data.extend(rle(img, box))
            names.append('SPR_' + name)
            entries.append('{%d,%d,%d,%d,%d,%d}' % (*box, offset, len(data) - offset))
        tables.append('{%d,%d,%d,%d,%d,%d,{' % (width, height, *layout.pixels(layout.prog))
                      + ','.join(entries) + '}}')
    o = ['/* genere par gen_ui.py - ne pas editer */',
         '#define UI_MAX_PIXELS %d' % max(w * h for w, h in SIZES),
         '#define AUTOBOOT_S %d' % AUTOBOOT,
         '#define COL_ACC 0x%02X%02X%02Xu' % ACC,
         'enum{MSG_BOOTING=%d,MSG_PAUSED,MSG_TWRP,MSG_FASTBOOT};' % AUTOBOOT,
         'enum{' + ','.join(names) + ',SPR_COUNT};',
         'struct spr{short x,y,w,h;unsigned int off,n;};',
         'struct layout{int w,h,px,py,pw,ph;struct spr sprites[SPR_COUNT];};',
         'static const struct layout layouts[]={' + ','.join(tables) + '};',
         'static const unsigned int ui_rle[]={'+ ','.join('0x%x' % v for v in data) + '};']
    with open(os.path.join(HERE, 'ui_data.h'), 'w') as f:
        f.write('\n'.join(o) + '\n')
    print('layouts:', SIZES, 'RLE bytes:', len(data) * 4)


if __name__ == '__main__':
    main()
