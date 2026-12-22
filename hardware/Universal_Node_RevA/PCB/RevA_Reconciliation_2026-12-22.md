# Universal Node RevA — electrical reconciliation and manufacturing review

Date: 2026-12-22. **Reconciled design candidate / prototype manufacturing and physical verification pending.** No production order, firmware upload, physical test or GitHub push.

## 1. History and root cause

Development main was at 86ee705; publication branch codex/publish-mercruiser-ecm0718-v2-0-0 was at 6c67416. The RevA KiCad directory was untracked in development, no PCB/schematic commits were found in the accessible branches/history/stash, and the nested .history Git store had no committed revision. The earlier PCB and schematic backups and the staged publication copy were examined. The current development PCB (SHA-256 474a506113d284c79a1d741c495d2df835a4cd84e0230759b231f22ce1503887) was identical to the publication source and matched the original JLCPCB Gerber/drill archive. The current design was therefore the known September production PCB, not an accidentally selected older PCB.

Earlier project instructions and verification records (14–15 September 2026) establish:

- GPIO4 TX, GPIO5 RX, GPIO6 standby, GPIO7–12 display, 12 V IGN supply, separately isolated SHIELD, optional DNP CMC/termination/pull-ups. The 14 September schematic was manually rearranged for cosmetic purposes; only PCB rerouting was subsequently authorized.
- On 15 September the user accepted the three +3V3 dangling-track warnings; the J6 clearance and courtyard issues had been accepted for the earlier PCBWay prototype review. The PCB was reported 0 unrouted/shorts/copper-clearance/track-crossing/antenna-keepout issues.
- The user explicitly authorized a local PCB-only L1 replacement with Chilisin BMRA000606305R6MA1, then BOM-only adoption of TDK C3216X5R1V226MTJ00E for C4/C5, and J7 USER_INSTALL. Schematic edits were expressly excluded at those stages.
- The subsequent JLCPCB package verification checked 37 BOM/CPL designators, placement and Gerber/drill consistency, with DNP and J7 excluded. It did not establish schematic/PCB parity.

The root causes are therefore schematic wiring changes introduced during the cosmetic rearrangement, intentional asynchronous procurement/footprint changes, and earlier explicitly accepted/cosmetic DRC findings. No missing committed PCB revision was located. The prior PCBWay package and original RevA sources/JLCPCB package are preserved as historical evidence.

## 2. Individual findings and corrections

| Initial finding | Incorrect file / cause | Correction | Verification |
|---|---|---|---|
| U1 pad 5, U2 pad 4 | Schematic: L2 H_OUT wire physically extended onto U2 RXD; CAN_H_TCVR and CAN_RX_GPIO5 merged | Separate labelled CMC output and RXD wires; retain PCB GPIO5-to-RXD route | Both pads match PCB |
| U2 pad 6, L2 pad 4, R5 pad 2 | Schematic: L2 L_OUT wire physically extended onto U2 VIO; CAN_L_TCVR merged with +3V3 | Isolate CAN_L_TCVR and VIO labels | All three pads match PCB |
| J7 pad 3, R10 pad 2, R16 pad 2 | Schematic: R16/R17 pull-up pins and +3V3 label accidentally joined during rearrangement | Separate pull-ups, relocate R17 on schematic only, retain DNP and original PCB nets | All three pads match PCB |
| L1 footprint mismatch | Schematic retained older Würth 744071056 footprint after approved PCB-only Chilisin substitution | Use existing project-local Chilisin footprint, correct value, datasheet and description | Parity 0; L1 centre/orientation and SW/+3V3 nets unchanged |
| J6, U2, U3 datasheet fields; L1 datasheet | PCB/schematic metadata asynchronous | Synchronize datasheet fields from the authoritative component references and retain L1 metadata | Parity 0 |
| C4, C5 BOM discrepancies | Schematic/PCB stored 22 µF 25 V X7R, approved assembly BOM specified 22 µF 35 V X5R | Update schematic and PCB values; retain TDK C3216X5R1V226MTJ00E / C342620 in assembly and master BOM | Both instances, footprint and BOM agree |
| L1 master BOM discrepancy | Historical PCBWay master BOM listed Würth; current PCB/JLCPCB uses Chilisin | Current master BOM lists BMRA000606305R6MA1 / C5296403, 5.6 µH, 5.5 A | Current master, final schematic, PCB and JLCPCB agree; historic PCBWay files unchanged |
| J6 four NPTH-to-GND copper clearance errors | Standard footprint has 0.1944 mm clearance, lower than JLCPCB's published 0.20 mm NPTH-to-track guideline and the local 0.25 mm rule | Local GCT-derived footprint; only four duplicated outer GND lands A1/A12/B1/B12, from 0.60×1.15 to 0.60×1.10 mm, corner radius ratio from 0.25 to 0.50. Centre unchanged; length within GCT drawing's ±0.05 mm PCB-layout tolerance | All four hole-clearance findings removed under unchanged 0.25 mm rule; no net/position/track/drill changes |
| J6–U4 and J6–U5 courtyard overlaps (2 errors) | Previously accepted courtyard-only overlaps, not PCB copper conflict | Preserve placement and routing. Nominal F.Fab body separation approximately 0.975 mm; JLCPCB SMD guidance has no specific USB-connector/SOT pairing | Both remain visible as DRC errors; JLCPCB assembly/DFM confirmation pending |
| Three dangling +3V3 tracks | Previously user-accepted route stubs | Preserve unchanged; no unconnected items after refill | All three previous warnings remain; 0 unconnected items |
| Eight L2 solder-mask/silk warnings | Custom L2 decorative outline crossed solder lands | Trim horizontal outline inside pad banks; remove side strokes; keep pin-one mark, reference, Fab and electrical geometry; update local library and PCB | All eight cleared |
| U1 and J7 silk-edge warnings | Footprint graphic crossed board edge after approved relocation | Relocate U1 pin-one triangle and trim J7 outer silk edge; project-local variants | Both cleared; no component relocation |
| U1 library mismatch | Prior intentionally enlarged 12 GND thermal-via drills (0.20 to 0.30 mm), unlike standard RF_Module library | Record existing geometry in local RevA thermal footprint; same 0.30 mm drills, 0.60 mm pads and positions | Library mismatch cleared; drills unchanged |
| ERC alternate net labels (2) and pin-type connection (2) | Same accidental schematic merges | Correct wires as described above | All four cleared |
| ERC unconnected wire endpoints (2) | C7 extra stub and USB_D_PLUS_ESP extraneous tail | Remove C7 stub and shorten R7 wire to existing label | Both cleared; no additional net changes |
| ERC isolated SHIELD label (1) | Intentionally single isolated plated SHIELD pad | Preserve explicitly unconnected to board GND per intended design | One documented warning remains, no error |
| Schematic annotation warning | Non-numeric reference RTERM | Rename only the optional 120 Ω designator RTERM1 consistently in schematic, PCB and master BOM; DNP unchanged | Netlist and BOM export complete without previous annotation warning |

The routed PCB is authoritative for the eight pad-net conflicts because its routes implement the approved GPIO/display/CAN baseline. TI identifies TCAN3403-Q1 SOIC pin 4 as RXD, pin 6 as CANL, pin 7 as CANH and pin 5 as logic supply, while Espressif identifies module pad 5 as IO5. The local PCB retains these independent nets. No automatic update of the PCB from schematic was used. [TI transceiver datasheet](https://www.ti.com/lit/ds/symlink/tcan3403-q1.pdf), [Espressif ESP32-S3-WROOM-1 datasheet](https://documentation.espressif.com/esp32-s3-wroom-1_wroom-1u_datasheet_en.pdf).

L1 and C4/C5 retain the previously approved component selections. The catalog specifications support the nominal inductor current/inductance and 35 V X5R capacitor values. Temperature suitability, DC-bias behavior in the complete buck circuit, supplier inventory and physical operation remain installation-validation matters. [Chilisin/JLCPCB listing](https://jlcpcb.com/partdetail/ChilisinElec-BMRA000606305R6MA1/C5296403), [TDK 22 µF 35 V X5R family](https://product.tdk.com/en/search/capacitor/ceramic/mlcc/info?part_no=C3216X5R1V226M160AC), [LMR51430 datasheet](https://www.ti.com/lit/ds/symlink/lmr51430.pdf).

The USB land correction retains GCT's contact locations and plated/unplated hole layout. The supplier lists 0.20 mm NPTH-to-track clearance; the design continues to enforce 0.25 mm hole clearance. The nominal courtyard body spacing is measured from the existing Fab boundaries, while the assembly table does not define the exact connector/SOT combination. Confirm the two courtyard exceptions and thermal via-in-pad process with JLCPCB before ordering. Thermal vias are 0.30 mm drill / 0.60 mm diameter and preserved from the previous approved PCB; JLCPCB distinguishes via and through-hole annular rules and offers filled/capped via-in-pad processing. [GCT USB4105 drawing](https://gct.co/files/drawings/usb4105.pdf), [JLCPCB rigid PCB capabilities](https://jlcpcb.com/capabilities/pcb-capabilities), [JLCPCB SMD spacing recommendations](https://jlcpcb.com/help/article/minimum-spacing-for-smd-components).

## 3. Fresh verification

KiCad CLI 10.0.6 was run on an isolated project copy before correction and again after zone refill/save.

| Check | Before | After |
|---|---:|---:|
| Schematic/PCB parity | 13 | **0** |
| Pad-net conflicts | 8 | **0** |
| ERC errors / warnings | 0 / 7 | **0 / 1** (SHIELD) |
| DRC errors / warnings | 6 / 14 | **2 / 3** (previously accepted courtyard and +3V3 stubs) |
| Unconnected PCB items | 0 | **0** |
| Shorts / copper clearances / antenna keepout violations reported | 0 | **0** |

Full structural comparison independently confirmed all 485 track segments, 60 vias, two zone outlines, zone fills, Edge.Cuts and 56 footprint positions/orientations/attributes unchanged. Every numbered connected PCB pad matches the final netlist. All pad positions, drills, layers and nets match the original PCB; the only pad size/radius differences are the four J6 GND lands. PCB outlines and drilled-hole coordinates unchanged. Both drill files and the Edge.Cuts Gerber reproduce the original content, ignoring timestamps. Component placement re-export matches the existing 37 CPL rows exactly (references, coordinates, rotation and side). Silkscreen corrections and the J6 land change are reflected in the regenerated Gerbers.

The final JLCPCB ZIP contains nine Gerber layers, job file and two drill files, 12/12 entries checked against the fresh exports. The updated assembly BOM matches the final schematic values/footprints and CPL, with 37 unique assembled designators. The CPL bytes are unchanged after re-export comparison. The current master BOM contains 42 component designators: 37 assembled, J7 USER_INSTALL and four DNP (L2, R16, R17, RTERM1). Existing exact MPNs and LCSC numbers are preserved.

Hashes:

- Corrected PCB SHA-256: 8665ecadf0fb55f8577486ce869020101ea530baa90fb87cf924c286bb0d2c7a.
- Corrected schematic SHA-256: 6230cec5e8f8c14d5c2b604f38e97607652e43edebecb361dcb03bd5be396055.
- JLCPCB Gerber ZIP SHA-256: 8819dd13a177eadcf9150d145d33a313ad083d983d77ecb15b4b8eabf57ae8d3.
- JLCPCB BOM SHA-256: 5f8e98da82e28bfc8d8f9b0b9c7e984ca337b0bff3fb0d45d0b2f745cf483c8b.
- Preserved CPL SHA-256: 52d5da8dadf9172783e70ef559ee8ea2daa6e2b6e1a4fe08a25cd1e74640ce5a.
- Current master BOM SHA-256: 3950dd500b1a10bc41c36fdab7017af0ec9f87367922a4ae4f8973a36836d553.

## 4. Remaining production gates

The corrected design has zero schematic/PCB mismatches and no reported unrouted, short or clearance findings. The five previously accepted PCB DRC findings and one intentional schematic SHIELD warning remain visible. Confirm connector/ESD assembly clearance and via-in-pad treatment, selected components and first-article manufacture with JLCPCB before ordering. Physical CAN, power, USB, display and enclosure acceptance remains pending.
