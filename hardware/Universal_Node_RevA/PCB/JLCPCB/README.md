# Universal Node RevA — JLCPCB

**Available / First order and assembly validation pending.**

| File | Purpose |
|---|---|
| [Gerbers.zip](Gerbers.zip) | Regenerated Gerber and drill fabrication archive |
| [BOM.csv](BOM.csv) | Reconciled assembly BOM with previously approved exact manufacturer part numbers |
| [CPL.csv](CPL.csv) | Component placement file (37 top-side components) |
| [README.txt](README.txt) | JLCPCB package instructions |

The package was regenerated from the reconciled RevA PCB on 2026-12-22. All 12 ZIP entries match the new KiCad output; all 37 positions and rotations re-exported identically to the previous CPL. The BOM reflects the local J6 and U1 footprint identifiers and the unchanged approved manufacturer part numbers. [Master BOM](../CraftBridge_Universal_Node_RevA_Master_BOM.csv).

## Assembly notes

- J7 (JST B8B-XH-A, through-hole) remains USER_INSTALL and is excluded from the JLCPCB BOM and CPL.
- L2, R16, R17 and RTERM1 (previously RTERM) remain DNP. R4/R5 CAN bypass links and R10–R15 display links are fitted.
- J1 is the 12 V IGN supply. USB-C VBUS does not power the board. TP1 is service/measurement access.
- J1–J5, J8–J11 and TP1 are integral PCB pads/test points. H1–H4 are unplated mounting holes.
- Preserve the embedded U1 footprint and thermal-via geometry. Confirm the thermal via-in-pad process and J6/ESD connector courtyard findings with JLCPCB before first order.
- Confirm component availability and exact locked manufacturer parts. Prototype manufacturing, electrical/assembly acceptance, enclosure fit and first-order validation are pending.

See [PCB verification and residual findings](../) and [detailed reconciliation](../RevA_Reconciliation_2026-12-22.md).
