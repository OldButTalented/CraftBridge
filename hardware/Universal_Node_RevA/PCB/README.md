# Universal Node RevA PCB

**Design released / Prototype manufacturing and physical validation pending.**

The two-layer 80 × 40 × 1.6 mm PCB is the common hardware for both Motor and Instrument Nodes. It supports ESP32-S3 N16R8, CAN, protected ignition power, USB-C service and optional local display connections.

- [KiCad project and local libraries](KiCad/)
- [JLCPCB production package and assembly information](JLCPCB/)
- [Master BOM](CraftBridge_Universal_Node_RevA_Master_BOM.csv)
- [Enclosure](../Enclosure/)

## Verification

| Check | Result |
|---|---|
| Schematic/PCB parity | 0 findings |
| ERC | 0 errors; 1 intentional isolated SHIELD warning |
| DRC | 2 courtyard errors (J6/U4 and J6/U5); 3 +3V3 dangling-track warnings |
| Unconnected items / shorts / copper clearance violations | 0 / 0 / 0 |
| PCB position export vs CPL | 37/37 match |
| Gerber/drill archive | 12/12 files verified |
| Assembly/master BOM | 37 assembly components; J7 USER_INSTALL and four DNP components |

The two courtyard findings have nominal component-body separation of approximately 0.975 mm. Confirm assembly/DFM clearance and the U1 thermal-via-in-pad process with JLCPCB before the first order. Prototype manufacturing, electrical validation and final installation remain pending.
