# Universal Node RevA

**Design released / Prototype manufacturing and physical validation pending.**

Universal Node is the shared CraftBridge Motor Node and Instrument Node PCB platform. It uses an ESP32-S3 N16R8, a CAN transceiver, 12 V ignition input, USB-C service interface and display connections.

| Package | Status |
|---|---|
| [PCB design and verification](PCB/) | Design released / Prototype manufacturing and physical validation pending |
| [KiCad source](PCB/KiCad/) | Current Universal Node RevA project and project-local libraries |
| [JLCPCB production files](PCB/JLCPCB/) | Available / First order and assembly validation pending |
| [Enclosure](Enclosure/) | Printed and tested. Final fit with manufactured RevA PCB pending. |

The design and regenerated production files have been reconciled and verified. Schematic/PCB parity is zero and the earlier BOM discrepancies are closed. Review the documented residual courtyard and thermal-via manufacturing considerations in [PCB verification](PCB/) before the first order. Prototype manufacturing and final installation remain pending.

Hardware and enclosure designs use `CERN-OHL-S-2.0`; documentation uses `CC-BY-SA-4.0`. See the [licensing overview](../../LICENSE.md) and [disclaimer](../../DISCLAIMER.md).
