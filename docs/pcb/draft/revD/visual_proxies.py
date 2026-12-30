"""Optional render fixtures only. Build low-detail proxies under a NEW scratch folder.

Use the vendor or KiCad models for real mechanical work. Does not edit the project.
Pass the output folder as KICAD10_3DMODEL_DIR for one KiCad invocation only.
"""
from pathlib import Path as P
import sys
from check_review import children as allc, parse
D = P(__file__).resolve().parent
if len(sys.argv) != 2:
    raise SystemExit('Usage: python3 visual_proxies.py NEW_DIRECTORY')
dest = P(sys.argv[1]).resolve()
dest.mkdir(exist_ok=False)
import cadquery as q
gold = (0.82, 0.58, 0.17)
metal = (0.64, 0.68, 0.7)
dark = (0.115, 0.13, 0.16)
white = (0.89, 0.88, 0.84)
silv = (0.79, 0.8, 0.81)

def box(w, h, sz, x=0, y=0, z=0):
    return q.Workplane('XY').box(w, h, sz).translate((x, y, z + sz / 2))

def put(s, co):
    a.add(s, color=q.Color(*co))

def out(path):
    path.parent.mkdir(parents=True, exist_ok=True)
    a.export(str(path))
board = parse((D / 'RePlug.kicad_pcb').read_text())
paths = {k[1] for fp in allc(board, 'footprint') for k in allc(fp, 'model') if 'KICAD10' in k[1]}
for path in sorted(paths):
    name = P(path).stem
    a = q.Assembly(name='visual')
    if name.startswith(('C_', 'LED', 'R_', 'L_', 'D_')):
        w, h, z, co = (1, 0.5, 0.47, (0.59, 0.45, 0.31)) if name.startswith('C_') else (1, 0.5, 0.35, dark)
        if name.startswith('LED'):
            w, h, z, co = (1.6, 0.8, 0.8, (0.98, 0.83, 0.4))
        if name.startswith('D_'):
            w, h, z = (2.1, 1.25, 1)
        if '_2512_' in name:
            w, h, z = (6.35, 3.2, 0.62)
        if '_1206_' in name:
            w, h, z = (3.2, 1.6, 0.5)
        if name.startswith('L_'):
            w, h, z = (2, 1.6, 1)
        put(box(w * 0.72, h, z), co)
        for j in [-1, 1]:
            put(box(w * 0.14, h, z, w * 0.43 * j), metal)
    elif name.startswith('JST_'):
        if 'SM04' in name:
            put(box(6, 4.25, 2.9, 0, -0.45).cut(box(4.7, 4, 1.9, 0, -1.4, 0.5)), white)
            for i in range(4):
                put(box(0.23, 4.1, 0.25, i - 1.5, 0.05, 1.1), gold)
        else:
            w, h, z, cx, cy, n, p = (5, 2.9, 4.25, 0, 0.45, 3, 1) if 'BM03' in name else (5.9, 4.5, 6, 1, -0.12, 2, 2)
            put(box(w, h, z, cx, cy).cut(box(w - 1.1, h - 0.9, z, cx, cy, 1)), white)
            for i in range(n):
                put(box(p * 0.23, p * 0.23, z - 0.6, cx + (i - (n - 1) / 2) * p, cy), gold)
    elif name.startswith('USB_A'):
        put(box(13.1, 5.72, 14.6, 3.5, 1.9).cut(box(12.5, 5.12, 14.6, 3.5, 1.9, 2.4)), metal)
        put(box(11.8, 1.7, 13.65, 3.5, 3.03, 0.3), dark)
        for i in (0, 2.5, 4.5, 7):
            put(box(1, 0.25, 10, i, 2.15, 3.2), gold)
    elif name.startswith('Relay'):
        put(box(7.4, 14.8, 9.2, 0, 0, 0.15), (0.9, 0.86, 0.74))
    elif name.startswith('PinHeader'):
        put(box(2.54, 7.62, 2.54, 0, -2.54).edges('|Z').chamfer(0.27), dark)
        for i in range(3):
            put(box(0.64, 0.64, 11.54, 0, -i * 2.54, -3).edges('>Z').chamfer(0.11), gold)
    elif name.startswith('Crystal'):
        put(box(3.2, 2.5, 0.8).edges('|Z').fillet(0.35), metal)
    elif name.startswith(('QFN', 'SOT', 'SMDIP', 'TSSOP', 'SOIC')):
        if name.startswith('QFN'):
            w = h = 7 if '60-' in name else 6
            z = 0.9
            n = 0
        elif name.startswith('SMDIP'):
            w, h, z, n, sp = (6.4, 4.6, 3.6, 2, 2.54)
        elif name.startswith('TSSOP'):
            w, h, z, n, sp = (3, 3, 1, 5, 0.5)
        elif name.startswith('SOIC'):
            w, h, z, n, sp = (3.9, 4.9, 1.5, 4, 1.27)
        elif '583' in name:
            w, h, z, n, sp = (1.2, 1.6, 0.6, 4, 0.5)
        else:
            w, h, z, n, sp = (1.45, 2.9, 1, 3, 0.95)
        put(box(w, h, z, 0, 0, 0.1).edges('|Z').chamfer(0.07), dark)
        put(q.Workplane('XY').circle(min(w * 0.08, 0.22)).extrude(0.018).translate((-w * 0.32, h * 0.34, z + 0.1)), metal)
        for i in range(n):
            for j in [-1, 1]:
                if j > 0 and n == 3 and (name == 'SOT-23' and i != 1 or ('23-5' in name and i == 1)):
                    continue
                put(box(1.1, sp * 0.42, 0.2, (w / 2 + 0.3) * j, sp * (i - (n - 1) / 2)), metal)
    else:
        raise Exception(name)
    out(dest / path.split('/', 1)[1])
