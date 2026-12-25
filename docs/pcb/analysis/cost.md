[繁體中文](cost.zh-TW.md)

# First five boards · cost gate

**Budget update, 2026-12-26:** the owner raised the budget above NT$9,000 and has not set a new ceiling. The model below covers Rev A as drawn, under the original ceiling. For the reviewed changes, see the [review notes](../../review-revA.md#cost-and-sourcing).

**Original NT$9,000 total ceiling.** Five identical 65 × 55 mm finished boards, 1.6 mm FR-4, four copper layers, full JLCPCB assembly including J10 on the back. Model Standard double-sided handling until the factory quotes the rear through-hole operation. Allow rails or a panel to meet the line's minimum size and request fiducials, separation and inspection in the quote.

| Assembly allowance | Basis for five | USD |
|---|---|---:|
| Setup and stencils | 51.12 + 16.42 | 67.540 |
| Feeders | 36 × 1.53, including two spare types over the 34 lines | 55.080 |
| SMT | allowance of 440 joints per board × 5 × 0.0016 | 3.520 |
| Through-hole and manual work | 56 × 5 × 0.0164 + 3.58 | 8.172 |
| X-ray | 5 × 1.64 for U7 | 8.200 |
| Placement confirmation and packing | 0.45 + 0.51 | 0.960 |
| **Assembly subtotal** | **NT$4,878** | **143.472** |

The through-hole estimate counts J10 × 40, J4 × 6, J5 × 4, J8 × 2 and J3 × 4 shield tabs. The SMT allowance includes spare capacity. US$18 for bare boards and panel allowance + US$49.441 for 22 priced part types + US$7.50 for remaining passives and loss. Add NT$800 for freight, tax, exchange variation and ordinary spacers. Convert at NT$34/USD and round after summing.

| Scenario | Assembly only, NT$ | Five delivered, NT$ | Headroom, NT$ |
|---|---:|---:|---:|
| No extra fixture | 4,878 | 8,226 | 774 |
| Add US$16.42 factory fixture | 5,436 | 8,784 | 216 |
| Fixture plus US$8.20 further inspection | 5,715 | 9,063 | −63 |

Stop above **US$241.17** for the factory subtotal with the stated NT$800 reserve. Recalculate if exchange or shipping changes. A fixture is a manufacturing aid, separate from the DUT cradle. Already-owned Pi, power supply and Pico 2 assumed. External harnesses, target contact fixture, programmer, firmware service and functional test are excluded. If purchased within the same ceiling, deduct them first. No order or stock hold has been made.

[Assembly pricing](https://jlcpcb.com/help/article/pcb-assembly-price) · [Parts and links](parts.md) · [Assembly capabilities](https://jlcpcb.com/capabilities/pcb-assembly-capabilities)
