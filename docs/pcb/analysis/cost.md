[繁體中文](cost.zh-TW.md)

# Draft C · Five assembled boards

Budget **NT$10,375–10,793** for five boards at NT$34/USD, including **NT$5,901–6,320** for assembly. This exceeds the original NT$9,000 by NT$1,375–1,793. The [A review](../../review-revA.md#cost-and-sourcing) records the budget increase without a new ceiling. Obtain a new quote and owner approval before ordering. The range varies X-ray billing only. Stock, handling and manufacturing can take the actual price outside it.

## Standard assembly estimate

| Charge for five | Planning calculation | USD |
|---|---|---:|
| Setup and stencils | 2 × 25.56 + 16.42 | 67.540 |
| Feeder allowance | 42 × 1.53 | 64.260 |
| SMT | 459 × 5 × 0.0016 | 3.672 |
| Through-hole and labour | 59 × 5 × 0.0164 + 3.58 | 8.418 |
| Placement and packing | 0.45 + 0.51 | 0.960 |
| Factory process tooling | 2 × 8.21 | 16.420 |
| X-ray U7, U24, U26 | 15 × 0.82 grouped, or 3 × 5 × 1.64 by part | 12.300–24.600 |
| **Assembly subtotal** | **NT$1,180–1,264 per board** | **173.570–185.870** |

[JLCPCB Standard rates](https://jlcpcb.com/help/article/pcb-assembly-price) · [Capabilities](https://jlcpcb.com/capabilities/pcb-assembly-capabilities) · [Pad counts](../draft/revC/checks/contract.txt)

Estimate chargeable SMT joints from numbered lands. The 59 through-hole joints are 40 at J10, six at J4, five at J5, two at J8, four J3 stakes and two at BZ1. Exclude 13 bare J12 holes and 14 test pads. Confirm how J3, paste windows, spacers, rails and tooling are billed. J10 alone is on the rear. Request a second quote for front SMT plus factory insertion of rear J10. No self-soldering or partial builds.

## Materials and assumptions

| Item | Basis | Five |
|---|---|---:|
| Historical prices | 34 placements per board from the [42-line CSV](../draft/revC/parts-review.csv) | US$63.5405 |
| Three provisional prices | J3 $0.84 + U26 $2.00 + F1 $0.06 per board | US$14.50 |
| Remaining 95 placements per board | Pooled allowance including Y3, C1557 and attrition | US$12.00 |
| Four-layer PCBs and panel | Allowance | US$18.00 |
| Shipping, tax, FX and spacers | Allowance for the batch | NT$800 |

Total = (173.570–185.870 + 63.5405 + 14.50 + 12 + 18) × 34 + 800. Unit assumptions for J3, U26 and F1 do not represent confirmed PCBA prices. Review [substitutions and DFM](parts.md). The factory tooling above belongs to assembly. **The proposed Pico cradle has zero cost and zero parts in this build.** Diagram B assumes an existing Pi, supplies, Pico 2 with connectors, Pico Probe and cables including two SH jumper harnesses. Source missing bench items separately. No order has been placed.

[Draft B comparison](https://github.com/yagamy4680/RePlug/blob/c9d85938b5c1b262ad4e1f17edcaf9708b92653a/docs/pcb/analysis/cost.md) · [Scope decision](https://github.com/yagamy4680/RePlug/pull/2#issuecomment-8134596129)
