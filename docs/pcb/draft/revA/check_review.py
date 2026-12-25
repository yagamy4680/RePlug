"""Run on a KiCad 10 XML netlist. This checks the agreed Rev A interface, not routability."""

import collections
import json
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
    items = []
    pad_count = 0
    for fp in children(board, 'footprint'):
        fields = {p[1]: p[2] for p in children(fp, 'property')}
        ref = fields['Reference']
        assert ref not in fps
        fps[ref] = fp
        if not ref.startswith(('H', 'TP')):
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
    assert (len(fps), len(items), len(set(items))) == (94, 83, 34)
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
        'UP_DP': 'J3.A6 J3.B6 U20.3 D2.1 D2.6', 'UP_DM': 'J3.A7 J3.B7 U20.4 D2.3 D2.4',
        'DN_DP': 'U20.7 J4.3 D3.1 D3.6', 'DN_DM': 'U20.6 J4.2 D3.3 D3.4',
        'USB_OE_N': 'U7.14 U20.10 R33.2', 'UART_OE_N': 'U7.15 U21.10 R34.2',
        'PWR_EN': 'U7.9 U15.3 R21.1', 'K2_EN': 'U7.10 R23.1',
        'FAULT_N': 'U15.4 U7.12', 'ALERT_N': 'U13.3 U7.13',
        'RUN_REQ': 'U7.16 R35.1', 'BOOT_REQ': 'U7.17 R37.1',
        'RUN_LOW': 'U22.4 J7.2', 'BOOT_LOW': 'U23.4 J7.4',
        'SWCLK': 'U7.24 J11.1', 'SWDIO': 'U7.25 J11.3',
        'CTRL_3V3': 'U4.5 U7.49 U7.53 U7.54 U20.1 U21.1 R33.1 R34.1',
        'LX': 'U7.48 L1.1', 'CORE_1V1': 'L1.2 U7.50 U7.6 U7.23 U7.39',
        'GND': 'U7.47 U7.61 U20.2 U21.2 U22.3 U23.3 J6.1 J6.4 J7.1 J7.3 J11.2 R21.2 R24.2 R31.2 R32.2',
    }
    for name, pins in expected.items():
        for pin in pins.split():
            assert nets[pin] == name, (pin, name, nets[pin])
    for pin in 'J5.1 K2.3 K2.8 K2.9 K2.10 U7.51 U7.52 U20.8 U20.9 U21.8 U21.9'.split():
        assert nets[pin].startswith('unconnected-'), pin
    print(len(expected), 'reviewed signal groups match')
    assert len([n for n in child(board, 'layers')[1:] if n[1].endswith('.Cu')]) == 4
    assert float(child(child(board, 'general'), 'thickness')[1]) == 1.6
    assert child(fps['J10'], 'layer')[1] == 'B.Cu'
    for ref, (x, y) in zip(['H1', 'H2', 'H3', 'H4'], [(3.5, 3), (61.5, 3), (61.5, 52), (3.5, 52)]):
        fp = fps[ref]
        pad = child(fp, 'pad')
        assert pad[2] == 'np_thru_hole' and float(child(pad, 'drill')[1]) == 2.7
        assert list(map(float, child(fp, 'at')[1:3])) == [100+x, 80+y]
    counts = collections.Counter()
    for kind in ('gr_line', 'gr_arc'):
        edges = [e for e in children(board, kind) if child(e, 'layer')[1] == 'Edge.Cuts']
        assert len(edges) == 4
        for edge in edges:
            for end in ('start', 'end'):
                counts[tuple(map(float, child(edge, end)[1:]))] += 1
    assert set(counts.values()) == {2}
    assert set(counts) == {(103,80), (162,80), (103,135), (162,135),
                           (100,83), (100,132), (165,83), (165,132)}
    print('Four copper layers, 1.6 mm, rear J10, four NPTH centres and outline endpoints match')


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Run with assertions enabled')
    check(sys.argv[1], Path(__file__).with_name('RePlug.kicad_pcb'))

