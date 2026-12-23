# CraftBridge Motor Node Web Mercury ECM555 v2.0.0

## Release status

- Firmware: **Released – Bench and boat verified**
- Scope: SmartCraft acquisition, authorization, engine data, Web interface and ESP-NOW.
- Reference engine: Mercury 40 EFI FourStroke (2006), ECM-555 family.
- Instrument Node: [Display + NMEA 2000 v1.0.0](../Instrument_Node_Display_NMEA2000_v1_0_0/) — **Released / ESP-NOW, display and NMEA 2000 bench verified / Physical plotter and installation verification pending**.

SmartCraft communication and expanded-session authorization are physically verified on the reference ECU. The current Motor Node firmware is bench verified with the ECU simulator, Web interface and ESP-NOW Instrument Node chain and physically verified in the maintainer’s boat.

## Architecture and scope

`SmartCraft CAN -> verified session/decoder -> normalized engine data -> Web + ESP-NOW`

ESP-NOW characteristics:

- Protocol version: `1`
- Packet size: `40 bytes`
- Default/configured Wi-Fi channel: `6`
- Transmission interval: `250 ms` (`4 Hz`)
- Peer configuration: one Instrument Node MAC at compile time. The architecture can be extended to multiple Instrument Nodes.

Before building, replace `kEspNowPeerMac` in `firmware/CraftBridge_Motor_Node_Web_Mercury_ECM555_v2_0_0/Config.h` with your Instrument Node **STA MAC**. Use [CraftBridge Node Identity](../CraftBridge_Node_Identity/) to read it. The non-zero MAC currently present in the source is a device-specific development/test configuration and must not be used for another device.

The packet contains normalized RPM, coolant temperature, runtime hours, oil pressure, battery voltage, fuel flow, boot-relative fuel used and boot-relative trip time. The Web dashboard is at http://192.168.4.1/ (SSID CraftBridge-Motor), diagnostics at /diagnostics and JSON status at /api/status.

## Verification

The following bench chain passed physically:

`ECU simulator -> SmartCraft CAN/CANable -> Motor Node v2 -> ESP-NOW -> Instrument Node -> OLED`

The bench test confirmed Motor Node Web behavior, Wi-Fi SoftAP and ESP-NOW coexistence on channel 6, all eight normalized values reaching the OLED, and CAN `missed / overrun / bus = 0 / 0 / 0`.

SmartCraft authorization and data communication have been physically verified on the reference Mercury ECU. The complete v2.0.0 firmware has passed the simulator/CANable bench chain, including Web UI, ESP-NOW and OLED. The maintainer has confirmed physical testing of the current v2.0.0 firmware in his boat.

See [Mercury SmartCraft authorization](../../docs/smartcraft-session-authorization-mercury-ecm555.md) and the [CAN measurement mapping and installation instructions](firmware/).

## Release contents

| Path | Contents |
|---|---|
| [`firmware/`](firmware/) | Arduino IDE-ready Motor Node Web Mercury ECM555 v2.0.0 source |

The shared SmartCraft startup behavior is documented in [SmartCraft Session Authorization](../../SMARTCRAFT_SESSION_AUTHORIZATION.md).

## License and safety

Firmware is licensed under `GPL-3.0-or-later`; see the repository [licensing overview](../../LICENSE.md). CraftBridge is experimental, uncertified equipment and must not be the sole source of safety-critical engine information; see the [disclaimer](../../DISCLAIMER.md).
