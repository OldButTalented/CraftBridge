# CraftBridge

CraftBridge is a low-cost, open-source DIY ecosystem for accessing Mercury and MerCruiser SmartCraft engine data.

The Motor Node provides a Wi-Fi web dashboard and wirelessly distributes engine data to Instrument Nodes via ESP-NOW. Instrument Nodes provide local display and NMEA 2000 connectivity.

Both node types use the same universal hardware platform. Firmware, PCB designs, manufacturing files and 3D-printable enclosures are freely available.

![CraftBridge system illustration](Craftbridge%20overall%20system%20v2.png)

## SmartCraft ECU compatibility

| ECU family | Reference engine | Other potential engine models | Offline verification | Physical standalone test | Motor Node firmware |
|---|---|---|---|---|---|
| [Mercury ECM-555](docs/smartcraft-session-authorization-mercury-ecm555.md) | Mercury 40 EFI (2006) | Under investigation | VERIFIED | VERIFIED | [v2.0.0](releases/Motor_Node_Web_Mercury_ECM555_v2_0_0/) |
| [MerCruiser ECM0718\*](docs/smartcraft-session-authorization-mercruiser-ecm0718.md) | MerCruiser 350 MAG MPI Bravo FWC (2020) | Under investigation | VERIFIED | PENDING | [v2.0.0](releases/Motor_Node_Web_MerCruiser_ECM0718_v2_0_0/) |

*ECM0718 identification is preliminary.*

## Firmware releases

| Firmware | Status |
|---|---|
| [Motor Node Web Mercury ECM555 v2.0.0](releases/Motor_Node_Web_Mercury_ECM555_v2_0_0/) | Released – Bench and boat verified |
| [Motor Node Web MerCruiser ECM0718 v2.0.0](releases/Motor_Node_Web_MerCruiser_ECM0718_v2_0_0/) | Released – Offline verified, physical standalone test pending |
| [Instrument Node Display NMEA2000 v1.0.0](releases/Instrument_Node_Display_NMEA2000_v1_0_0/) | Released – ESP-NOW, display and NMEA 2000 bench verified |
| [CraftBridge Node Identity](releases/CraftBridge_Node_Identity/) | Released – Verified |

## Universal hardware

| Package | Status |
|---|---|
| [Universal Node RevA PCB design](hardware/Universal_Node_RevA/PCB/) | Released – Prototype manufacturing and validation pending |
| [JLCPCB production package](hardware/Universal_Node_RevA/PCB/JLCPCB/) | Available – First production order pending |

![Universal Node RevA PCB](hardware/Universal_Node_RevA/CraftBridge_Universal_Node_RevA.png)

## Enclosure and 3D printing

| Package | Status |
|---|---|
| [Fusion 360 and STEP files](hardware/Universal_Node_RevA/Enclosure/CAD/) | Available |
| [STL and 3MF print files](hardware/Universal_Node_RevA/Enclosure/3D_Print/) | Printed and tested |
| PCB fit | Verified |

![CraftBridge enclosure](hardware/Universal_Node_RevA/Enclosure/CraftBridge_Enclosure.png)

## Build and installation

Choose between building CraftBridge using inexpensive development modules or manufacturing the Universal Node PCB.

- [Build using development hardware](MOCKUP_PARTS_LIST.md)
- [Choose your Motor Node firmware](#smartcraft-ecu-compatibility)
- [Configure ESP-NOW pairing](releases/CraftBridge_Node_Identity/)
- [Manufacture the Universal Node](hardware/Universal_Node_RevA/PCB/JLCPCB/)
- [3D-print the enclosure](hardware/Universal_Node_RevA/Enclosure/3D_Print/)

## ECU compatibility and community contributions

Help expand CraftBridge support for more Mercury and MerCruiser engines.

If you have tested CraftBridge on your engine or have SmartCraft CAN recordings from another ECU, you are welcome to share your results.

- [Submit a compatibility report](https://github.com/OldButTalented/CraftBridge/issues/new?template=test-your-mercury.yml)
- [View reviewed compatibility results](COMPATIBILITY.md)
- [Explore SmartCraft session authorization](SMARTCRAFT_SESSION_AUTHORIZATION.md)

Verified contributions help extend CraftBridge support to additional engine and ECU families.

## License and safety

CraftBridge is an open-source project. Its firmware, hardware designs and documentation may be freely used, modified, manufactured and distributed under the applicable licences.

See the [licensing overview](LICENSE.md) for details.

CraftBridge is experimental, uncertified equipment and must not be used as the sole source of safety-critical engine information. See the [disclaimer](DISCLAIMER.md).
