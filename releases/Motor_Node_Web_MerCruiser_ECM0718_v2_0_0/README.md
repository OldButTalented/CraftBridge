# CraftBridge Motor Node Web MerCruiser ECM0718 v2.0.0

## Release status

- Firmware: **Released / Offline verified / Physical standalone verification pending**
- Scope: MerCruiser-specific SmartCraft session startup and engine data, Web interface and ESP-NOW output for Instrument Node communication
- Reference engine: 2020 MerCruiser 350 MAG MPI Bravo FWC (ECM0718 identification preliminary)
- Instrument Node firmware: [Display + NMEA 2000 v1.0.0](../Instrument_Node_Display_NMEA2000_v1_0_0/) — **Released / ESP-NOW and display verified / Physical NMEA 2000 verification pending**

This firmware uses the existing Mercury Motor Node Web architecture with a MerCruiser-specific directed startup sequence, S0 observation and response calculation. It preserves the engine data pipeline, freshness handling, Web dashboard and ESP-NOW output.

The session startup is documented in [MerCruiser ECM0718 SmartCraft Session Authorization](../../docs/smartcraft-session-authorization-mercruiser-ecm0718.md). It uses 27 directed client frames, 26 ECU responses and three dynamic challenge-response exchanges. The two variably observed periodic frames are excluded from the directed implementation; their necessity remains pending physical verification. The inherited 8-second observation and 250 ms gate timing also remain pending physical verification on the MerCruiser ECU.

## Architecture and scope

`SmartCraft CAN -> session/decoder -> normalized engine data -> Web + ESP-NOW`

ESP-NOW characteristics:

- Protocol version: `1`
- Packet size: `40 bytes`
- Default/configured Wi-Fi channel: `6`
- Transmission interval: `250 ms` (4 Hz)
- Peer configuration: compile time

Before building, replace `kEspNowPeerMac` in `firmware/CraftBridge_Motor_Node_Web_MerCruiser_ECM0718_v2_0_0/Config.h` with your Instrument Node **STA MAC**. Use [CraftBridge Node Identity](../CraftBridge_Node_Identity/) to read it. The non-zero MAC present in this source is a device-specific development/test configuration.

The packet contains normalized RPM, coolant temperature, runtime hours, oil pressure, battery voltage, fuel flow, boot-relative fuel used and boot-relative trip time. Wi-Fi SSID: `CraftBridge-Motor`. The dashboard is at http://192.168.4.1/, diagnostics at `/diagnostics` and JSON status at `/api/status`.

## Offline verification

| Verification | Result |
|---|---|
| ESP32-S3 target compile and link | **PASS** |
| Native MerCruiser C++17 regression | **18/18 PASS** |
| Complete directed recorded startup replay through the firmware state machine | **11/11 PASS**, all 297 client frames matched byte for byte |
| Distinct recorded challenge-response vectors | **35/35 PASS** (11/11 FA 04 01, 12/12 FA 02 06, 12/12 80 04) |
| Mercury native regression | **18/18 PASS**; existing Mercury source preserved |

The target firmware was compiled and linked using the installed Arduino-ESP32 3.3.11 ESP32-S3 GCC toolchain (QIO/OPI), with cached platform core and libraries. The test suite also covers startup guards, exact sequence, wrong replies, deadlines, sender failures, post-echo S3 completeness, engine-data decoding, runtime metrics and Web rendering. CAN transmissions were captured by a memory-backed test sender during offline directed replay.

## Physical verification pending

- Confirm the exact ECU identification and standalone session startup on the reference installation, including S0 observation, response timing, the variable periodic frames and all 22 fresh expanded producers after the final selector echo.
- Confirm continued expanded-data availability after application CAN transmission stops.
- Verify signal values under operating conditions, CAN reception/freshness, Web UI and ESP-NOW communication end to end on the MerCruiser installation.

The evidence supports the observed communication and the offline implementation. General MerCruiser compatibility and physical standalone operation have yet to be verified.

## Release contents

| Path | Contents |
|---|---|
| [`firmware/`](firmware/) | Complete Arduino IDE-ready Motor Node Web MerCruiser ECM0718 v2.0.0 source and build settings |

## License and safety

Firmware is licensed under `GPL-3.0-or-later`; see the repository [licensing overview](../../LICENSE.md). CraftBridge is experimental, uncertified equipment and must not be the sole source of safety-critical engine information; see the [disclaimer](../../DISCLAIMER.md).
