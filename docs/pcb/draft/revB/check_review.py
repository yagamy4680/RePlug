"""Run on a KiCad 10 XML netlist. This checks the agreed Rev B interface, not routability."""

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
            items.append(fields['JLCPCB'])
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
    assert len(source.findall('design/sheet'))==6
    assert (len(fps), len(items), len(set(items))) == (138, 126, 41)
    print(len(fps), 'footprints,', len(items), 'populated,', len(set(items)), 'candidate part numbers')
    print(pad_count, 'numbered pads,', len(padnets), 'distinct ref/pin matches')
    signal = set(nets.values())
    print(sum(not k.startswith('unconnected-') for k in signal), 'named nets,',
          sum(k.startswith('unconnected-') for k in signal), 'explicit NC nets')
    expected = {
        'PI_5V': 'J10.2 J10.4 U4.1 U4.3 K2.1 D8.1',
        'PI_3V3': 'J10.1 J10.17 U9.8',
        'ID_SD': 'J10.27 U9.5', 'ID_SC': 'J10.28 U9.6', 'ID_WP': 'U9.7 TP1.1',
        'HOST_SDA': 'J10.3 U7.4', 'HOST_SCL': 'J10.5 U7.5',
        'MON_SDA': 'U7.7 U13.4', 'MON_SCL': 'U7.8 U13.5',
        'PI_TX3': 'J10.7 U7.3', 'PI_RX3': 'J10.29 U7.2',
        'PI_TX0': 'J10.8 J5.3', 'PI_RX0': 'J10.10 J5.2',
        'PI_TX5': 'J10.32 U21.3', 'PI_RX5': 'J10.33 U21.4',
        'DUT_RX': 'U21.7 J6.2', 'DUT_TX': 'U21.6 J6.3',
        'USB_5V': 'J3.A4 J3.B4 J3.A9 J3.B9 U15.1 D2.5',
        'CC1': 'J3.A5 R31.1', 'CC2': 'J3.B5 R32.1',
        'LIMITED': 'U15.6 K2.4', 'SHUNT_H': 'K2.5 RS2.1 U13.10',
        'DUT_5V': 'RS2.2 U13.9 U13.8 J4.1 J8.1 D3.5 R28.1 TP7.1',
        'COIL_LO': 'Q2.3 K2.12 D8.2', 'GATE': 'R23.2 Q2.1 R24.1',
        'UP_DP': 'J3.A6 J3.B6 U24.31 D2.1 D2.6', 'UP_DM': 'J3.A7 J3.B7 U24.30 D2.3 D2.4',
        'DN_DP': 'U20.7 J4.3 D3.1 D3.6', 'DN_DM': 'U20.6 J4.2 D3.3 D3.4',
        'USB_OE_N': 'U7.14 U20.10 R33.2', 'UART_OE_N': 'U7.15 U21.10 R34.2',
        'PWR_EN': 'U7.9 U15.3 R21.1', 'K2_EN': 'U7.10 R23.1',
        'FAULT_N': 'U15.4 U7.12', 'ALERT_N': 'U13.3 U7.13',
        'RUN_REQ': 'U7.16 R35.1', 'BOOT_REQ': 'U7.17 R37.1',
        'RUN_LOW': 'U22.4 J7.2', 'BOOT_LOW': 'U23.4 J7.4',
        'SWCLK': 'U7.24 J11.1 J10.22', 'SWDIO': 'U7.25 J11.3 J10.18',
        'CTRL_3V3': 'U4.5 U7.49 U7.53 U7.54 U20.1 U21.1 R33.1 R34.1',
        'LX': 'U7.48 L1.1', 'CORE_1V1': 'L1.2 U7.50 U7.6 U7.23 U7.39',
        'GND': 'U7.47 U7.61 U20.2 U21.2 U22.3 U23.3 J6.1 J6.4 J7.1 J11.2 R21.2 R24.2 R31.2 R32.2',
    }
    # Compare the agreed interfaces independently of symbol or PCB export order.
    expected.update({
        'TARGET_3V3': 'J7.3 R39.1', 'SENSE_ADC': 'R39.2 R40.1 C27.1 U7.41',
        'VBUS_ADC': 'R29.2 R30.1 C24.1 U7.40',
        'QWIIC_SDA': 'J10.15 J9.3 R41.2', 'QWIIC_SCL': 'J10.16 J9.4 R42.2',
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
        'DIS_3M': 'U24.6 R55.2', 'DIS_3P': 'U24.7 R56.2',
        'DIS_4M': 'U24.8 R57.2', 'DIS_4P': 'U24.9 R58.2',
        'HUB_3V3': ('U25.5 U24.5 U24.10 U24.29 U24.36 U24.15 U24.23 R50.1 R53.1 '
                    'R55.1 R56.1 R57.1 R58.1 C30.1 C31.1 C32.1 C33.1 C34.1 C35.1 C36.1 C41.1'),
        'ILIM': 'U15.5 R20.1', 'LED1': 'R13.2 D4.2', 'LED2': 'R14.2 D5.2',
        'LED3': 'R15.2 D6.2', 'RUN_A': 'R35.2 U22.1', 'BOOT_A': 'R37.2 U23.1',
        'CTRL_RUN': 'U7.26 R5.2 TP3.1', 'CTRL_BOOT': 'R6.2 TP4.1',
        'QSPI_CS': 'U7.60 R6.1', 'VREG_A': 'U7.46 R3.2 C9.1',
        'XIN': 'U7.21 Y2.1 C3.1', 'XOUT': 'U7.22 R4.1', 'XTAL_B': 'R4.2 Y2.3 C4.1',
    })
    expected['PI_5V'] += ' U25.1 U25.3 R59.1 R13.1 C2.1 C40.1'
    expected['PI_3V3'] += ' R10.1 R11.1 R12.1 C1.1 J9.2 R41.1 R42.1'
    expected['CTRL_3V3'] += (' J12.16 R3.1 R5.1 R7.1 R14.1 R22.1 R25.1 R26.1 R27.1 U13.6 '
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
    expected['GND'] += (' J9.1 J12.12 J12.15 U25.2 U24.11 U24.37 Y3.2 Y3.4 Q3.2 R40.2 R44.2 '
                        'R47.2 R49.2 R51.2 R52.2 R54.2 J6.MP J7.MP J9.MP J11.MP J5.4 '
                        'J3.A1 J3.B1 J3.A12 J3.B12 J3.SH J4.4 J4.SH U9.1 U9.2 U9.3 U9.4 '
                        'U4.2 U13.1 U13.2 U13.7 U15.2 U20.5 U21.5 U22.2 U22.3 U23.2 U23.3 '
                        'D2.2 D3.2 D4.1 D5.1 D6.1 Q2.2 Y2.2 Y2.4 TP2.1 TP5.1 TP8.1 '
                        'R20.2 R28.2 R30.2 R36.2 R38.2 J8.2')
    expected['GND'] += ''.join(f' J10.{p}' for p in (6,9,14,20,25,30,34,39))
    expected['GND'] += ''.join(f' C{n}.2' for n in range(1,42) if n != 8)
    for i, (gpio, pin) in enumerate(zip([*range(15,26),28,29],
                                       [19,27,28,29,31,32,33,34,35,36,37,42,43])):
        expected['GP'+str(gpio)] = f'U7.{pin} J12.{i+1 if i < 11 else i+2}'
    actual = {name for name in signal if not name.startswith('unconnected-')}
    assert actual == expected.keys(), actual ^ expected.keys()
    for name, pins in expected.items():
        members = {pin for pin, net in nets.items() if net == name}
        assert members == set(pins.split()), (name, members ^ set(pins.split()))
    nc = set('J3.A8 J3.B8 J5.1 J5.5 U4.4 U25.4 K2.3 K2.8 K2.9 K2.10 U20.8 U20.9 U21.8 U21.9'.split())
    nc.update(f'U24.{p}' for p in (12,13,16,17,18,19,20,21))
    nc.update(f'U7.{p}' for p in range(55,60))
    nc.update(f'J10.{p}' for p in (11,12,13,19,21,23,24,26,31,35,36,37,38,40))
    unused = {k for k,v in nets.items() if v.startswith('unconnected-')}
    assert nc == unused, nc ^ unused
    print(len(expected), 'complete signal groups and',len(nc),'explicit NC pins match the review map')
    for value, refs in [('100k','R39 R40 R48 R49 R51 R52 R54'), ('100n','C27 C37 C38'),
                        ('3k9','R41 R42'), ('27','R45 R46'), ('12k','R47'),
                        ('10k','R50 R53 R55 R56 R57 R58'), ('1u','C39'), ('18','R59')]:
        for ref in refs.split():
            assert props[ref]['Value'] == value, ref
    assert not any(children(board,k) for k in ['segment','arc','via','zone'])
    assert {ref for ref,fp in fps.items() if child(fp,'layer')[1]=='B.Cu'} == {'J10'}
    print('No routed segments, tracks, vias or copper pours. Only J10 is on the rear.')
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
    assert location('J12')==(63.4,18.58) and len(pads('J12'))==16
    for pad in pads('J12'):
        i = int(pad[1])-1
        xy = (0,round(2.54*i,2)) if i<12 else (-2.54,round(2.54*(i-4),2))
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


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Run with assertions enabled')
    check(sys.argv[1], Path(__file__).with_name('RePlug.kicad_pcb'))

