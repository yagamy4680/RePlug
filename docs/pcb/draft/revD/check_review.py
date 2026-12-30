"""Run on a KiCad 10 XML netlist. This checks the agreed Rev D interface, not routability."""

import csv
import json
import math
from pathlib import Path
import re
import sys
import xml.etree.ElementTree as ET


def parse(text):
    """Read the lists needed from the KiCad board file."""
    stack = [[]]
    for token in re.findall(r'"(?:\\.|[^"\\])*"|[()]|[^\s()"]+', text):
        if token == '(':
            stack.append([])
        elif token == ')':
            node = stack.pop()
            stack[-1].append(node)
        else:
            stack[-1].append(json.loads(token) if token.startswith('"') else token)
    assert len(stack) == 1
    return stack[0][0]


def children(obj, key):
    return [x for x in obj if isinstance(x, list) and x[0] == key]


def child(obj, key):
    return children(obj, key)[0]


def check(net_xml, pcb):
    source = ET.parse(net_xml)
    board = parse(Path(pcb).read_text(encoding='utf-8'))
    nets = {}
    for net in source.findall('nets/net'):
        for node in net.findall('node'):
            key = node.get('ref') + '.' + node.get('pin')
            assert key not in nets
            nets[key] = net.get('name')
    padnets = {}
    fps = {}
    props = {}
    items = []
    pad_count = 0
    for fp in children(board, 'footprint'):
        fields = {p[1]: p[2] for p in children(fp, 'property')}
        ref = fields['Reference']
        assert ref not in fps
        fps[ref] = fp
        props[ref] = fields
        if not ref.startswith(('H', 'TP')) and ref != 'J12':
            items.append(fields['MPN'])
            assert fields['MPN']
        for pad in children(fp, 'pad'):
            if not pad[1]:
                continue
            pad_count += 1
            key = ref + '.' + pad[1]
            value = child(pad, 'net')[1]
            assert padnets.setdefault(key, value) == value
    assert nets == padnets, sorted(set(nets.items()) ^ set(padnets.items()))
    for c in source.findall('components/comp'):
        ref = c.get('ref')
        assert fps[ref][1] == c.findtext('footprint'), ref
        for field in ('MPN','JLCPCB'):
            assert c.findtext(f'fields/field[@name="{field}"]') == props[ref].get(field)
        assert props[ref]['Value'] == c.findtext('value')
    assert len(source.findall('design/sheet'))==10
    assert (len(fps), len(items), len(set(items))) == (195, 172, 50)
    print(len(fps), 'footprints,', len(items), 'populated,', len(set(items)), 'candidate part numbers')
    print(pad_count, 'numbered pads,', len(padnets), 'distinct ref/pin matches')
    signal = set(nets.values())
    print(sum(not k.startswith('unconnected-') for k in signal), 'named nets,',
          sum(k.startswith('unconnected-') for k in signal), 'explicit NC nets')
    expected = {
        'PI_5V': 'J10.2 J10.4 U27.3 U27.5 C43.1 R70.1',
        'PI_3V3': 'J10.1 J10.17 U9.8',
        'ID_SD': 'J10.27 U9.5', 'ID_SC': 'J10.28 U9.6', 'ID_WP': 'U9.7 TP1.1',
        'HOST_SDA': 'J10.3 U7.4', 'HOST_SCL': 'J10.5 U7.5',
        'MON_SDA': 'U7.7 U13.4', 'MON_SCL': 'U7.8 U13.5',
        'PI_TX3': 'J10.7 U7.3', 'PI_RX3': 'J10.29 U7.2',
        'PI_TX0': 'J10.8 J5.3', 'PI_RX0': 'J10.10 J5.2',
        'PI_TX5': 'J10.32 U21.7', 'PI_RX5': 'J10.33 U21.6',
        'DUT_RX': 'U21.3 J6.2 J13.13', 'DUT_TX': 'U21.4 J6.3 J13.14',
        'USB_5V': 'J3.A4 J3.B4 J3.A9 J3.B9 U15.1 D2.5',
        'CC1': 'J3.A5 R31.1', 'CC2': 'J3.B5 R32.1',
        'LIMITED': 'U15.6 J16.1', 'SHUNT_H': 'K2.5 RS2.1 U13.10',
        'DUT_5V': 'RS2.2 U13.9 U13.8 J4.1 J8.1 D3.5 R28.1 TP7.1',
        'COIL_LO': 'Q2.3 K2.12 D8.2', 'GATE': 'R23.2 Q2.1 R24.1',
        'UP_DP': 'J3.A6 J3.B6 U24.31 D2.3 D2.4', 'UP_DM': 'J3.A7 J3.B7 U24.30 D2.1 D2.6',
        'DN_DP': 'U20.7 J4.3 D3.1 D3.6', 'DN_DM': 'U20.6 J4.2 D3.3 D3.4',
        'USB_OE_N': 'U7.14 U20.10 R33.2', 'UART_OE_N': 'U7.15 U21.10 R34.2',
        'PWR_EN': 'U7.9 U15.3 R21.1', 'K2_EN': 'U7.10 R23.1',
        'FAULT_N': 'U15.4 U28.4 U7.12', 'ALERT_N': 'U13.3 U7.13',
        'RUN_REQ': 'U7.16 R35.1', 'BOOT_REQ': 'U7.17 R37.1',
        'RUN_LOW': 'U22.4 J7.2 J13.12', 'BOOT_LOW': 'U23.4 J7.4',
        'SWCLK': 'U7.24 TP10.1 J10.22', 'SWDIO': 'U7.25 TP9.1 J10.18',
        'CTRL_3V3': 'U4.5 U7.49 U7.53 U7.54 U20.1 U21.1 R33.1 R34.1',
        'LX': 'U7.48 L1.2', 'CORE_1V1': 'L1.1 U7.50 U7.6 U7.23 U7.39',
        'GND': 'U7.47 U7.61 U20.2 R55.2 R56.2 U22.3 U23.3 J6.1 J6.4 J7.1 R21.2 R24.2 R31.2 R32.2',
    }
    # Compare the agreed interfaces independently of symbol or PCB export order.
    expected.update({
        'TARGET_3V3': 'J7.3 R39.1 J13.3', 'SENSE_ADC': 'R39.2 R40.1 C27.1 U7.41',
        'VBUS_ADC': 'R29.2 R30.1 C24.1 U7.40',
        'SENS_3V3': 'F1.2 J9.2', 'EXP_RST_N': 'R60.2 U26.4',
        'HUB_REQ': 'U26.9 Q4.1 R61.1', 'CTRL_REQ': 'U26.10 Q5.1 R62.1',
        'HUB_OD': 'Q4.3 R63.1',
        'BEEP_PWM': 'U7.18 R43.1', 'BUZ_GATE': 'R43.2 R44.1 Q3.1',
        'BUZ_V': 'R59.2 BZ1.1 D9.1', 'BUZ_LO': 'BZ1.2 D9.2 Q3.3',
        'P1_DM': 'U24.1 R45.1', 'P1_DP': 'U24.2 R46.1',
        'MCU_DM': 'R45.2 U7.51', 'MCU_DP': 'R46.2 U7.52',
        'P2_DM': 'U24.3 U20.4', 'P2_DP': 'U24.4 U20.3',
        'HUB_DET': 'U24.27 R48.2 R49.1', 'HUB_RST_N': 'U24.26 R50.2 C39.1',
        'RBIAS': 'U24.35 R47.1', 'HUB_XI': 'U24.33 Y3.1 C28.1',
        'HUB_XO': 'U24.32 Y3.3 C29.1', 'PLLFILT': 'U24.34 C38.1',
        'CRFILT': 'U24.14 C37.1', 'CFG0': 'U24.24 R51.1', 'CFG1': 'U24.25 R52.1',
        'NR0': 'U24.28 R53.2', 'NR1': 'U24.22 R54.1',
        'P3_DM': 'U24.6 U31.4', 'P3_DP': 'U24.7 U31.3',
        'DIS_4M': 'U24.8 R57.2', 'DIS_4P': 'U24.9 R58.2',
        'HUB_3V3': ('U25.5 U24.5 U24.10 U24.29 U24.36 U24.15 U24.23 R50.1 R53.1 '
                    'R57.1 R58.1 C30.1 C31.1 C32.1 C33.1 C34.1 C35.1 C36.1 C41.1'),
        'ILIM': 'U15.5 R20.1', 'LED1': 'R13.2 D4.2', 'LED2': 'R14.2 D5.2',
        'LED3': 'R15.2 D6.2', 'RUN_A': 'R35.2 U22.1', 'BOOT_A': 'R37.2 U23.1',
        'CTRL_RUN': 'U7.26 R5.2 TP3.1', 'CTRL_BOOT': 'R6.2 TP4.1',
        'QSPI_CS': 'U7.60 R6.1', 'VREG_A': 'U7.46 R3.2 C9.1',
        'XIN': 'U7.21 Y2.1 C3.1', 'XOUT': 'U7.22 R4.1', 'XTAL_B': 'R4.2 Y2.3 C4.1',
    })
    expected['SYS5'] = 'U27.2 U27.7 C44.1 U30.1 C50.1 U4.1 U4.3 K2.1 D8.1 U25.1 U25.3 R59.1 R13.1 C2.1 C40.1'
    expected['PI_3V3'] += ' R10.1 R11.1 R12.1 C1.1 F1.1 U26.18 R60.1 C42.1'
    expected['CTRL_3V3'] += (' R3.1 R5.1 R7.1 R14.1 R22.1 R25.1 R26.1 R27.1 U13.6 '
                            'U7.1 U7.11 U7.20 U7.30 U7.38 U7.45 U7.44 C5.1 C6.1 C10.1 C11.1 '
                            'C12.1 C13.1 C14.1 C15.1 C16.1 C17.1 C23.1 C25.1 C26.1')
    expected['CORE_1V1'] += ' C7.1 C18.1 C19.1 C20.1'
    expected['USB_5V'] += ' C21.1 R29.1 R48.1'
    expected['LIMITED'] += ' C22.1'
    expected['DUT_5V'] += ' R15.1'
    for name, pin in zip(('ID_SD','ID_SC','ID_WP','MON_SDA','MON_SCL','PWR_EN',
                          'FAULT_N','ALERT_N','RUN_REQ','BOOT_REQ','SWCLK'),
                         ('R10.2','R11.2','R12.2','R25.2','R26.2','R21.1',
                          'R22.2','R27.2','R36.1','R38.1','R7.2')):
        if pin not in expected[name].split():
            expected[name] += ' ' + pin
    expected['GND'] += (' J9.1 U25.2 U24.11 U24.37 Y3.2 Y3.4 Q3.2 R40.2 R44.2 '
                        'R47.2 R49.2 R51.2 R52.2 R54.2 J6.MP J7.MP J9.MP J5.4 '
                        'J3.A1 J3.B1 J3.A12 J3.B12 J3.SH J4.4 J4.SH U9.1 U9.2 U9.3 U9.4 '
                        'U4.2 U13.1 U13.2 U13.7 U15.2 U20.5 U21.5 U22.2 U22.3 U23.2 U23.3 '
                        'D2.2 D3.2 D4.1 D5.1 D6.1 Q2.2 Y2.2 Y2.4 TP2.1 TP5.1 TP8.1 '
                        'R20.2 R28.2 R30.2 R36.2 R38.2 J8.2')
    expected['GND'] += ''.join(f' J10.{p}' for p in (6,9,14,20,25,30,34,39))
    expected['GND'] += ''.join(f' C{n}.2' for n in range(1,42) if n != 8)
    # D. Separate system mux and mutually exclusive shunt paths.
    expected.update({
        'EXT5': 'J14.A4 J14.A9 J14.B4 J14.B9 C45.1 C46.1 R68.1 U27.6 U28.1',
        'PI_PR': 'R70.2 R71.1 U27.4', 'PI_ACTIVE': 'U27.8 R72.2 TP17.1',
        'EXT_CC1': 'J14.A5 R64.1', 'EXT_CC2': 'J14.B5 R65.1',
        'EXT_LIM': 'J16.3 U28.6', 'K2_FEED': 'J16.2 K2.4',
        'EXT_ILIM': 'U28.5 R66.1', 'EXT_EN': 'R67.1 U28.3',
        'EXT_ADC': 'R68.2 R69.1 C47.1', 'UART_SEL': 'U21.2 R55.1',
        'CDC_TX': 'U21.9', 'CDC_RX': 'U21.8',
        'SWD_SEL': 'U29.2 R56.1', 'SWD_OE_N': 'U29.10 R75.2',
        'DAP_CLK': 'R73.1', 'DAP_IO': 'R74.1', 'CLK_R': 'R73.2 U29.3', 'IO_R': 'R74.2 U29.4',
        'PICO_CLK': 'U29.7 J11.1', 'PICO_IO': 'U29.6 J11.3',
        'ARM_CLK': 'U29.9 J13.6', 'ARM_IO': 'U29.8 J13.4', 'ARM_SWO': 'J13.8 TP16.1',
        'P3_EN': 'R80.1 U30.3', 'P3_OE_N': 'U31.10 R78.2', 'P3_FLT_N': 'R81.2 U30.4',
        'P3_5V': 'U30.6 C51.1 R82.1 D10.5 J15.1', 'P3_ILIM': 'U30.5 R79.1',
        'AUX_DP': 'U31.7 J15.3 D10.3 D10.4', 'AUX_DM': 'U31.6 J15.2 D10.1 D10.6',
        'BOOT2_REQ': 'R76.1', 'BOOT2_G': 'R76.2 R77.1 Q6.1', 'BOOT2_LOW': 'Q6.3 TP18.1'
    })
    expected['CTRL_3V3'] += ' U29.1 U31.1 R72.1 R75.1 R78.1 R81.1 C48.1 C49.1'
    expected['GND'] += (' U27.1 U28.2 U29.5 U30.2 U31.2 U31.5 Q6.2 D10.2 TP19.1 '
                        'J11.MP J11.2 J13.5 J13.7 J13.11 J14.A1 J14.A12 J14.B1 J14.B12 J14.SH J15.4 J15.SH')
    expected['GND'] += ''.join(f' C{n}.2' for n in range(43,52))
    expected['GND'] += ''.join(f' R{n}.2' for n in [64,65,66,67,69,71,77,79,80,82])
    taps = ('UART_SEL DAP_CLK DAP_IO SWD_OE_N SWD_SEL CDC_TX CDC_RX EXT_EN P3_EN '
            'P3_OE_N BOOT2_REQ EXT_ADC P3_FLT_N').split()
    for i, (name, pin) in enumerate(zip(taps, [19,27,28,29,31,32,33,34,35,36,37,42,43])):
        expected[name] += f' U7.{pin} J12.{i+1}'
    expected['ID_SD'] += ' U26.20 J9.3'
    expected['ID_SC'] += ' U26.19 J9.4'
    expected['GND'] += ' U26.1 U26.2 U26.3 U26.17 U26.21 Q4.2 Q5.2 R61.2 R62.2 C42.2'
    expected['CTRL_RUN'] += ' Q5.3'
    expected['HUB_RST_N'] += ' R63.2 TP15.1'
    expected['HUB_3V3'] += ' TP11.1'
    expected['CORE_1V1'] += ' TP12.1'
    expected['USB_5V'] += ' TP13.1'
    expected['LIMITED'] += ' TP14.1'
    actual = {name for name in signal if not name.startswith('unconnected-')}
    assert actual == expected.keys(), actual ^ expected.keys()
    for name, pins in expected.items():
        members = {pin for pin, net in nets.items() if net == name}
        assert members == set(pins.split()), (name, members ^ set(pins.split()))
    nc = set('J3.A8 J3.B8 J5.1 J5.5 U4.4 U25.4 K2.3 K2.8 K2.9 K2.10 U20.8 U20.9 U31.8 U31.9 J13.1 J13.2 J13.9 J13.10 J14.A6 J14.A7 J14.B6 J14.B7 J14.A8 J14.B8'.split())
    nc.update(f'U24.{p}' for p in (12,13,16,17,18,19,20,21))
    nc.update(f'U7.{p}' for p in range(55,60))
    nc.update(f'J10.{p}' for p in (11,12,13,19,21,23,24,26,31,35,36,37,38,40))
    nc.update(('J10.15','J10.16'))
    nc.update(f'U26.{p}' for p in (5,6,7,8,11,12,13,14,15,16))
    unused = {k for k,v in nets.items() if v.startswith('unconnected-')}
    assert nc == unused, nc ^ unused
    print(len(expected), 'complete signal groups and',len(nc),'explicit NC pins match the review map')
    for value, refs in [('100k','R48 R49 R51 R52 R54'), ('100n','C27 C37 C38'),
                        ('3k9','R10 R11'), ('4u7','C19'), ('330','R63'), ('100n','C42'), ('5k1','R64 R65'), ('31k6','R70'), ('33k2','R66'),
                        ('150k','R20'), ('110k','R79'), ('33','R73 R74'), ('3k9','R75 R78'), ('27p','C28 C29'), ('27','R45 R46'), ('12k','R47'),
                        ('10k','R60 R61 R62 R29 R30 R39 R40 R50 R53 R55 R56 R57 R58'), ('1u','C39'), ('18','R59')]:
        for ref in refs.split():
            assert props[ref]['Value'] == value, ref
    assert not any(children(board,k) for k in ['segment','arc','via'])
    assert sum(child(fp,'layer')[1]=='B.Cu' for fp in fps.values()) == 74
    void, = children(board,'zone')
    assert child(void,'layer')[1]=='In1.Cu'
    assert child(child(void,'keepout'),'copperpour')[1]=='not_allowed'
    assert not children(void,'filled_polygon')
    print('No routed segments, tracks, vias or copper pours. 74 rear components including J10.')
    assert len([n for n in child(board, 'layers')[1:] if n[1].endswith('.Cu')]) == 4
    assert float(child(child(board, 'general'), 'thickness')[1]) == 1.6
    assert child(fps['J10'], 'layer')[1] == 'B.Cu'
    for ref, (x, y) in zip(['H1', 'H2', 'H3', 'H4'], [(3.5, 3), (61.5, 3), (61.5, 52), (3.5, 52)]):
        fp = fps[ref]
        pad = child(fp, 'pad')
        assert pad[2] == 'np_thru_hole' and float(child(pad, 'drill')[1]) == 2.7
        assert list(map(float, child(fp, 'at')[1:3])) == [100+x, 80+y]
    def point(node):
        return tuple(round(float(a),5) for a in node[1:3])
    def location(ref):
        x,y = point(child(fps[ref], 'at'))
        return round(x-100,5),round(y-80,5)
    def pads(ref):
        return children(fps[ref], 'pad')
    def pos(pin):
        ref, n = pin.split('.')
        at = child(fps[ref], 'at')
        angle = math.radians(float(at[3]) if len(at)>3 else 0)
        x,y = location(ref)
        p, = [pad for pad in pads(ref) if pad[1] == n]
        dx,dy = point(child(p,'at'))
        return (round(x+dx*math.cos(angle)+dy*math.sin(angle),5),
                round(y+dy*math.cos(angle)-dx*math.sin(angle),5))

    assert not {'R41','R42'} & fps.keys()
    for r,code in [('U26','C144211'),('J3','C5184243'),('F1','C70048'),
                   ('C19','C368809'),('C28','C1557'),('C29','C1557')]:
        assert props[r]['JLCPCB']==code
    for ref in ('R29','R30','R39','R40'):
        assert props[ref]['JLCPCB']=='C60490'
    assert pos('L1.1')[0] < pos('L1.2')[0]
    assert {'F.SilkS','F.Fab'} <= {child(a,'layer')[1] for a in children(fps['L1'],'fp_circle')
                                if float(child(a,'center')[1])<0}
    assert location('L1')==(47.7,14.7)
    for r,y in [('C6',17.6),('C7',16.5)]:
        assert location(r)==(pos('U7.48')[0], y)
        for p in pads(r):
            assert abs(float(child(p,'at')[1])) - float(child(p,'size')[1])/2 >= .25
        assert pos(r+'.1')[0] < pos(r+'.2')[0]
    assert pos('D2.1')[1]<pos('D2.3')[1] and pos('D2.6')[1]<pos('D2.4')[1]
    for ic,c in [('U15.1','C21'),('U13.6','C23'),('U20.1','C25'),('U21.1','C26'),
                 ('U25.1','C40'),('U25.5','C41'),('U26.18','C42'),('U7.23','C19'),
                 ('U27.3','C43'),('U27.2','C44'),('U27.6','C45'),('U28.1','C46'),
                 ('U29.1','C48'),('U31.1','C49'),('U30.1','C50')]:
        d=math.dist(pos(ic),pos(c+'.1'))
        assert d<=2, (ic,c,d)
        print(f'{ic} to {c}.1: {d:.3f} mm centre to centre')
    def orient(a,b,c):
        return (b[0]-a[0])*(c[1]-a[1])-(b[1]-a[1])*(c[0]-a[0])
    # Pad-centre segments only. The mirrored USB-C fan-in still needs routing.
    pairs = [('D2.6','U24.30'), ('D2.4','U24.31'), ('U24.32','Y3.3'), ('U24.33','Y3.1')]
    for i,(p,q) in enumerate(pairs):
        a,b = pos(p),pos(q)
        for u,v in pairs[:i]:
            c,d = pos(u),pos(v)
            assert orient(a,b,c)*orient(a,b,d)>0 or orient(c,d,a)*orient(c,d,b)>0
    print('No intersection between four D2-to-U24 and Y3-to-U24 centre lines.')
    print(f"K2.5 to RS2.1: {math.dist(pos('K2.5'),pos('RS2.1')):.3f} mm centre to centre")
    lines, arcs = set(), {}
    for kind in ('gr_line', 'gr_arc'):
        for edge in children(board, kind):
            if child(edge, 'layer')[1] != 'Edge.Cuts':
                continue
            endpoints = frozenset(point(child(edge, k)) for k in ['start','end'])
            if kind == 'gr_arc':
                arcs[endpoints] = point(child(edge, 'mid'))
            else:
                lines.add(endpoints)
    assert lines == {frozenset((a,b)) for a,b in [
        ((103,80),(162,80)), ((103,135),(144,135)), ((149,135),(162,135)),
        ((100,83),(100,132)), ((165,83),(165,132)), ((144,135),(144,116)),
        ((145,115),(148,115)), ((149,116),(149,135))]}
    expected_arcs = {}
    for x,y,sx,sy,r in [(103,83,-1,-1,3),(162,83,1,-1,3),(103,132,-1,1,3),
                        (162,132,1,1,3),(145,116,-1,-1,1),(148,116,1,-1,1)]:
        ends = frozenset(((x+sx*r,y),(x,y+sy*r)))
        expected_arcs[ends] = (round(x+sx*r/2**.5,5),round(y+sy*r/2**.5,5))
    assert arcs == expected_arcs, arcs
    print('65 x 55 mm, R3, 4 layers, 1.6 mm, 4 NPTH. Front CSI opening X44..49 Y35..55, R1.')
    for ref,x in [('J9',31),('J6',39.2),('J7',54)]:
        fp = fps[ref]
        assert location(ref)==(x,51.65) and len(child(fp,'at'))==3
        assert 'SM04B' in fp[1]
        mounts = [point(child(p,'at'))[1]+point(child(p,'size'))[1]/2
                  for p in pads(ref) if p[1]=='MP']
        assert len(mounts)==2 and round(55-51.65-max(mounts),3)==0.575
    assert location('J10')==(8.37,4.27) and location('J5')==(13.08,45)
    assert location('J12')==(63.4,16.04) and len(pads('J12'))==13
    for pad in pads('J12'):
        i = int(pad[1])-1
        xy = (0,round(2.54*i,2))
        assert point(child(pad,'at'))==xy and pad[2]=='thru_hole'
        assert float(child(pad,'drill')[1])==1.0
    for ref,n,d in [('J4',4,.92),('J5',5,1.02),('J10',40,1.02)]:
        ds=[float(child(p,'drill')[1]) for p in pads(ref) if p[1].isdigit()]
        assert ds == [d]*n, ref
    holes=[p for p in pads('J3') if p[2]=='np_thru_hole']
    assert len(holes)==2
    for pad in [p for p in pads('J3') if p[1] in ('A1','B12','A12','B1')]:
        x,y = point(child(pad,'at'))
        w,h = point(child(pad,'size'))
        assert (abs(x),y,w,h)==(3.2,-3.72,.6,1.07)
        r = min(w,h)*float(child(pad,'roundrect_rratio')[1])
        hole = next(p for p in holes if point(child(p,'at'))[0]*x>0)
        u,v = point(child(hole,'at'))
        assert float(child(hole,'drill')[1])==.65
        gap = math.hypot(max(abs(x-u)-w/2+r,0), max(abs(y-v)-h/2+r,0))-r-.325
        assert gap >= .25
    print(f'J3 ground to NPTH {gap:.4f} mm. J4/J5/J10 drills, J12 pattern and 0.575 mm SH anchor setback checked.')


    # Same copper centre for the 14-pin first build and the 10-pin assembly option.
    assert props['J13']['MPN'] == 'FTSH-107-01-L-DV'
    assert len(pads('J13')) == 14 and location('J13') == (55.68,42)
    for pad in pads('J13'):
        n = int(pad[1])
        assert point(child(pad,'at')) == (round(((n-1)//2-3)*1.27, 3), 2.035 if n%2 else -2.035)
        assert point(child(pad,'size')) == (.74,2.79) and pad[2]=='smd'
    assert location('J14') == (3.675,43.85) and fps['J14'][1]==fps['J3'][1]
    assert location('J15') == (20.85,22.5) and location('J16') == (17.4,26.7)
    root = Path(pcb).parent
    with (root / 'harness.csv').open(encoding='utf8', newline='') as f:
        leads=list(csv.reader(f,strict=True))[1:]
    keys=set()
    for r,i,name,alias,desc in leads:
        key=f'{r}.{i}'
        assert key not in keys and desc
        keys.add(key)
        assert name==('NC' if nets[key].startswith('unconnected-') else nets[key])
        expected_alias = str(int(i)-2) if r=='J13' and 3<=int(i)<=12 else ''
        assert alias==expected_alias
    assert len(keys)==43 and keys=={k for k in nets if k.split('.')[0] in
        ('J6','J7','J8','J11','J12','J13','J16') and not k.endswith('.MP')}
    print('43 harness contacts verified. J13.3 is sense, J13.1/.2/.9/.10 are NC.')

    for ref, file, count in [('J10','rpi4-40p',40),('U7','rp2354a',61),('U26','mcp23008',21)]:
        with (root / (file+'-pinout.csv')).open(encoding='utf8', newline='') as f:
            rows = list(csv.reader(f, strict=True))
        assert len(rows)==count+1
        for i,r in enumerate(rows[1:],1):
            key = f'{ref}.{i}'
            nn = nets[key]
            assert len(r)==9 and r[0]==str(i)
            assert r[4]==('NC' if nn.startswith('unconnected-') else nn), key
            if r[2]=='Expansion':
                assert r[7].startswith('J12.') and nets[r[7]]==nn==r[1]
            if nn=='HOST_SCL':
                assert r[5]=='I/O' and 'open drain' in r[6]
    placed = set()
    with (root/'parts-review.csv').open(encoding='utf8', newline='') as f:
        for r in csv.reader(f, strict=True):
            if r[0]=='Designators':
                continue
            refs=r[0].split(',')
            assert int(r[4])==len(refs) and int(r[5])==5*len(refs)
            for ref in refs:
                assert ref not in placed
                placed.add(ref)
                assert [props[ref][k] for k in ('Value','MPN','JLCPCB')]==r[1:4], ref
    assert placed=={k for k in fps if k!='J12' and not k.startswith(('TP','H'))}
    origins = set()
    with (root / 'placement-review.csv').open(encoding='utf8', newline='') as f:
        for row in csv.DictReader(f, strict=True):
            ref = row['Ref']
            assert ref not in origins
            origins.add(ref)
            at = child(fps[ref], 'at')
            assert location(ref) == (float(row['Origin X mm']), float(row['Origin Y mm'])), ref
            assert float(row['KiCad angle deg']) == (float(at[3]) if len(at) > 3 else 0), ref
            assert row['Side'] == ('Bottom' if child(fps[ref],'layer')[1]=='B.Cu' else 'Top')
            assert row['Fit'] == ('Yes' if ref in placed else 'Bare')
            assert row['Value'] == props[ref]['Value']
    assert origins == set(fps)
    sides = [p[2] for ref in placed for p in pads(ref) if p[1]]
    assert sides.count('smd') == 599 and sides.count('thru_hole') == 73
    print('195 footprint origins and angles, 599 SMT lands and 73 through-hole joints checked.')
    local=set()
    for ref in placed:
        models=children(fps[ref],'model')
        assert len(models)==1, ref
        path=models[0][1]
        if path.startswith('$'+'{KIPRJMOD}/'):
            step=root / path.split('/',1)[1]
            assert step.read_bytes().startswith(b'ISO-10303-21;')
            local.add(step.name)
    assert len(local)==9
    settings=json.loads((root/'RePlug.kicad_pro').read_text())
    nmap={x['pattern']:x['netclass'] for x in settings['net_settings']['netclass_patterns']}
    assert {n for n in nmap if nmap[n]=='USB90'}=={f'{prefix}_{pm}' for prefix in
           ('UP','P1','P2','P3','AUX','MCU','DN') for pm in ('DM','DP')}
    assert all(nmap[k]=='Power5V' for k in 'SYS5 EXT5 EXT_LIM K2_FEED P3_5V'.split())
    assert settings['board']['design_settings']['drc_exclusions']==[]
    assert nmap['LX']=='Switch' and nmap['HUB_XI']=='XTAL' and nmap['PI_5V']=='Power5V'
    rules=settings['board']['design_settings']['rules']
    assert rules['min_clearance']==.15 and rules['min_copper_edge_clearance']==.3
    assert location('J3')==(3.675,12.15) and location('J4')==(12.965,24.8802)
    print('122 CSV pin rows and populated BOM checked. 172 model references, 9 project STEP files.')
    print('Review settings include all 14 USB nets. Zero tracks or vias. No impedance verification.')

if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Run with assertions enabled')
    check(sys.argv[1], Path(__file__).with_name('RePlug.kicad_pcb'))

