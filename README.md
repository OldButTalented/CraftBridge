# CraftBridge

CraftBridge is an independent open-source implementation for accessing selected Mercury SmartCraft engine data.

## What you can use today

- Motor Node firmware for Mercury ECM555 and MerCruiser ECM0718.
- Web engine dashboard and ESP-NOW Motor Node output.
- Instrument Node Display + NMEA 2000 firmware and Node Identity pairing tool.
- Universal Node RevA PCB design, JLCPCB production package and printed enclosure files.

## SmartCraft ECU compatibility

| ECU family | Reference engine | Other potential engine models | Offline verification | Physical standalone test | Motor Node firmware |
|---|---|---|---|---|---|
| [Mercury ECM-555](docs/smartcraft-session-authorization-mercury-ecm555.md) | Mercury 40 EFI (2006) | Under investigation | VERIFIED | VERIFIED | [v2.0.0](releases/Motor_Node_Web_Mercury_ECM555_v2_0_0/) |
| [MerCruiser ECM0718](docs/smartcraft-session-authorization-mercruiser-ecm0718.md)* | MerCruiser 350 MAG MPI Bravo FWC | Under investigation | VERIFIED (35/35 challenges; 11/11 startup replays) | PHYSICAL TEST PENDING | [v2.0.0](releases/Motor_Node_Web_MerCruiser_ECM0718_v2_0_0/) |

*ECM0718 identification is preliminary.*

## Current releases

| Artifact | Status | Scope |
|---|---|---|
| [Motor Node Web Mercury ECM555 v2.0.0](releases/Motor_Node_Web_Mercury_ECM555_v2_0_0/) | **Released / Frozen** | Physically verified within the documented Motor Node bench acceptance scope; SmartCraft/Web and ESP-NOW |
| [Motor Node Web MerCruiser ECM0718 v2.0.0](releases/Motor_Node_Web_MerCruiser_ECM0718_v2_0_0/) | **Released / Offline verified / Physical standalone verification pending** | MerCruiser SmartCraft/Web and ESP-NOW |
| [Instrument Node Display + NMEA 2000 v1.0.0](releases/Instrument_Node_Display_NMEA2000_v1_0_0/) | **Released / ESP-NOW and display verified / Physical NMEA 2000 verification pending** | ESP-NOW input, local OLED display and NMEA 2000 output |
| [CraftBridge Node Identity](releases/CraftBridge_Node_Identity/) | **Released / Verified** | Reads ESP32-S3 Base, STA and SoftAP MAC addresses for compile-time ESP-NOW pairing |

## Hardware and enclosure

| Package | Status |
|---|---|
| [Universal Node RevA](hardware/Universal_Node_RevA/) / [PCB design](hardware/Universal_Node_RevA/PCB/KiCad/) | **Design released / Prototype manufacturing and physical validation pending** |
| [JLCPCB production package](hardware/Universal_Node_RevA/PCB/JLCPCB/) | **Available / First order and assembly validation pending** |
| [Enclosure](hardware/Universal_Node_RevA/Enclosure/) | **Printed and tested. Final fit with manufactured RevA PCB pending.** |

The RevA schematic, routed PCB and production package have been reconciled and verified. Review the [PCB verification findings](hardware/Universal_Node_RevA/PCB/) concerning previously accepted courtyard and thermal-via manufacturing considerations before a first order.

## Product status

The Motor Node variants use the common SmartCraft, Web and ESP-NOW architecture with ECU-specific session logic. The Instrument Node displays normalized motor data and publishes the supported NMEA 2000 PGNs. The recorded end-to-end NMEA 2000 bench chain passed; final physical plotter/installation verification remains pending.

The shared technical reference for session startup is [SmartCraft Session Authorization](SMARTCRAFT_SESSION_AUTHORIZATION.md).

## Choose a path

### Build a development setup

The [mockup parts list](MOCKUP_PARTS_LIST.md) describes the development hardware. Choose the [Mercury ECM555](releases/Motor_Node_Web_Mercury_ECM555_v2_0_0/) or [MerCruiser ECM0718](releases/Motor_Node_Web_MerCruiser_ECM0718_v2_0_0/) Motor Node firmware according to ECU compatibility. Use the [Instrument Node firmware](releases/Instrument_Node_Display_NMEA2000_v1_0_0/) and [Node Identity tool](releases/CraftBridge_Node_Identity/) for local display, NMEA 2000 and pairing. The Motor Node and Instrument Node releases include source and Arduino build settings.

### Manufacture a prototype

The [Universal Node RevA](hardware/Universal_Node_RevA/) includes editable KiCad design files, project-specific libraries, [JLCPCB Gerbers/BOM/CPL](hardware/Universal_Node_RevA/PCB/JLCPCB/) and [enclosure CAD and 3D-print files](hardware/Universal_Node_RevA/Enclosure/). Review the documented manufacturing and electrical checks before a first prototype order. Assembled and installation-validated production hardware remains pending.

## Test your Mercury / Add your ECU

Test CraftBridge on your engine and [submit a compatibility report](https://github.com/OldButTalented/CraftBridge/issues/new?template=test-your-mercury.yml). See the maintainer-curated [compatibility list](COMPATIBILITY.md) for reviewed results.

Reports are reviewed before they are added to the official list; submitting an issue does not update it automatically. Compatibility is evidence-based and general Mercury compatibility is not claimed.

## License

CraftBridge uses scope-specific open-source licences for software, hardware and documentation. Commercial use, building and sale remain permitted subject to the applicable terms. See the canonical [licensing overview](LICENSE.md).

## Safety

CraftBridge is experimental, uncertified equipment and must not be the sole source of safety-critical engine information. See the [disclaimer](DISCLAIMER.md).
