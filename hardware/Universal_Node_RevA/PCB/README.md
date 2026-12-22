# Universal Node RevA PCB

**Design reconciled / Prototype manufacturing and physical validation pending.**

- [KiCad project and local libraries](KiCad/)
- [JLCPCB production package and assembly information](JLCPCB/)
- [Current master BOM](CraftBridge_Universal_Node_RevA_Master_BOM.csv)
- [Detailed 2026-12-22 reconciliation, history and verification](RevA_Reconciliation_2026-12-22.md)

The RevA PCB uses two copper layers and 1.6 mm board thickness. The schematic has been reconciled with the verified routed PCB and previously approved assembly selections. All 485 track segments, 60 vias, two zone outlines/fills, 56 footprint placements and all pad nets/drills were preserved. The four outer USB-C ground lands were corrected for NPTH clearance; footprint silk markings were made fabrication-safe and the identical approved U1 thermal-via geometry recorded in the local library.

## Verification

| Check | Result |
|---|---|
| Schematic/PCB parity | **0 findings** (previously 13) |
| ERC | 0 errors; 1 intentional isolated SHIELD warning |
| DRC after zone refill | 2 previously accepted courtyard errors; 3 previously accepted +3V3 dangling warnings |
| Unconnected items / shorts / copper clearance violations | 0 / 0 / 0 |
| PCB position export vs CPL | **37/37 PASS**, original CPL unchanged |
| Regenerated Gerber/drill archive | **12/12 files integrity verified** |
| Assembly/master BOM | **PASS**, 37 assembly components, J7 USER_INSTALL and four DNP components retained in master design |

The two remaining courtyard findings are J6/U4 and J6/U5. Nominal component-body separation is approximately 0.975 mm. They remain explicitly visible in DRC. Confirm first-order assembly/DFM and the U1 thermal-via-in-pad process with JLCPCB. The physical board and final installation remain unverified.

See the [full correction report](RevA_Reconciliation_2026-12-22.md) for all historical decisions, specific net conflicts and corrections, fresh verification, remaining findings and SHA-256 values.
