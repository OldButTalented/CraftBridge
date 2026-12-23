# Universal Node RevA — JLCPCB

**Available / First order and assembly validation pending.**

| File | Purpose |
|---|---|
| [Gerbers.zip](Gerbers.zip) | PCB fabrication Gerber and drill archive |
| [BOM.csv](BOM.csv) | Assembly BOM with exact manufacturer part numbers |
| [CPL.csv](CPL.csv) | Placement file for 37 top-side components |
| [README.txt](README.txt) | Upload and assembly instructions |

## Ordering and assembly

- Board: 80 × 40 × 1.6 mm, two copper layers. Upload Gerbers.zip for fabrication and BOM.csv/CPL.csv for assembly.
- J7 (JST B8B-XH-A, through-hole) is USER_INSTALL and is excluded from the JLCPCB BOM and CPL.
- L2, R16, R17 and RTERM1 are DNP. R4/R5 CAN bypass links and R10–R15 display links are fitted.
- J1 is the 12 V IGN supply. USB-C VBUS does not power the board. TP1 is service/measurement access.
- J1–J5, J8–J11 and TP1 are integral PCB pads/test points. H1–H4 are unplated mounting holes.
- Confirm thermal via-in-pad process for U1 and J6/U4–U5 courtyard clearance in JLCPCB's assembly/DFM review.
- Confirm exact manufacturer parts and component availability. Consult the [master BOM](../CraftBridge_Universal_Node_RevA_Master_BOM.csv).

The fabrication archive and 37 placement references match the current PCB and BOM. First order, prototype manufacture, electrical and assembly validation remain pending. See [PCB verification](../).
