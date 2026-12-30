"""Check one KiCad STEP export with one top-level solid group per fitted part."""
import sys
from itertools import combinations
import cadquery as cq

if not __debug__ or len(sys.argv) != 2:
    raise SystemExit("Run python3 check_step.py assembly.step with assertions on")
parts = list(cq.importers.importStep(sys.argv[1]).val())
assert len(parts) == 173, "Expected a board plus 172 model instances"
boxes = [part.BoundingBox() for part in parts]
boards = [i for i, box in enumerate(boxes) if box.xlen >= 64]
assert len(boards) == 1
del parts[boards[0]]
del boxes[boards[0]]
checked = 0
for (i, p), (j, q) in combinations(enumerate(boxes), 2):
    if all(min(getattr(p, axis+'max'), getattr(q, axis+'max')) -
           max(getattr(p, axis+'min'), getattr(q, axis+'min')) > .001 for axis in 'xyz'):
        checked += 1
        volume = parts[i].intersect(parts[j]).Volume()
        assert volume <= .0001, (i, j, volume)
print("KiCad STEP import. CadQuery", cq.__version__)
print(len(parts), "component groups excluding PCB,", len(parts)*(len(parts)-1)//2, "pairs")
print(checked, "AABB overlaps > 0.001 mm on all axes. No solid intersection above 0.0001 mm^3.")
print("Nominal component models only. Standard-library parts represented by visual_proxies.py.")
print("Envelope Z in mm relative to bottom of PCB:", round(min(b.zmin for b in boxes), 2),
      "to", round(max(b.zmax for b in boxes), 2))
print("Excludes the Pi, solder, mating plugs, jumper cap, ribbon, cable bends and tolerance.")

