[繁體中文](cost.zh-TW.md)

# Draft B · Five boards

The owner raised the budget on 26 December 2026 without setting another ceiling. Keep all functions. At the planning rate of **NT$34/USD**, reserve about **NT$10,600 for five assembled boards** plus **NT$1,650 for one shared cradle and cable set**. This carries over the [Rev A review estimate](../../review-revA.md#cost-and-sourcing) of NT$12,250. The independent count below uses Draft B.

| Assembly for five | Basis | USD |
|---|---|---:|
| Two sides and stencils | 51.12 + 16.42 | 67.540 |
| Feeders allowance | 41 × 1.53 | 62.730 |
| SMT | 440 × 5 × 0.0016 | 3.520 |
| Through-hole and labour | 59 × 5 × 0.0164 + 3.58 | 8.418 |
| X-ray U7/U24 | 2 × 5 × 1.64 | 16.400 |
| Placement and packing | 0.45 + 0.51 | 0.960 |
| **Without fixtures** | **NT$5,425** | **159.568** |
| Factory fixtures | 2 × 8.21 | 16.420 |
| **With fixtures** | **NT$5,984** | **175.988** |

This uses [JLCPCB Standard rates](https://jlcpcb.com/help/article/pcb-assembly-price). J10 is the only rear part. Assume two sides and ask about single-sided SMT with rear through-hole installation. The 59 joints comprise J10 × 40, J4 × 6, J5 × 5, J8 × 2, J3 shell × 4 and BZ1 × 2. SMT is an allowance. J12 has no placement. Confirm mixed processing, feeder count, inspection, rails and fixtures with the factory.

- [Candidate list](parts.md) has historical prices for 34 placements per board, US$71.096 for five boards. Allow US$12 across five for the other 92 positions per board including Y3, resistors, capacitors and attrition. Allow US$18 for PCBs and panelisation.
- With factory fixtures, (175.988 + 71.096 + 12 + 18) × 34 + NT$800 freight, tax, exchange and spacer reserve = **NT$10,221**. Without factory fixtures, about **NT$9,663**. Including the one shared target cradle and leads brings the first case to **NT$11,871**. The cradle is separate from factory tooling.
- The planning reserve is about NT$379 above the count-based estimate, retaining the higher prior estimate. Global sourcing, order minimums, shortages, extra feeders or special processing may exceed it. Pi, Pico, PSU, camera, sensor and dongle assumed separate. No binding quote or order.

## Earlier estimates

The [Draft A worksheet](https://github.com/yagamy4680/RePlug/blob/a0fe09c1a6aa1e71ca68ae0a5b7d7ef5f4bb07a8/docs/pcb/analysis/cost.md) put five boards with factory tooling at NT$8,784. The later review recalculated NT$9,501 before adding the new features. Those figures and the old limit describe earlier configurations. Use the Draft B quantities above when requesting a new quote.

[PCBA capabilities](https://jlcpcb.com/capabilities/pcb-assembly-capabilities) · [Candidate CSV](../draft/revB/parts-review.csv)
