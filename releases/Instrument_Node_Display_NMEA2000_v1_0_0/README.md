# CraftBridge Instrument Node Display + NMEA 2000 v1.0.0

## Release status

- Firmware: **Released / ESP-NOW and display verified / Physical NMEA 2000 verification pending**
- Scope: ESP-NOW receiver, SH1107 OLED display and gateway of eight normalized engine values to NMEA 2000.
- Hardware: CraftBridge Universal Node or compatible ESP32-S3 N16R8 development hardware.

## Architecture and scope

`Motor Node -> ESP-NOW -> Instrument Node -> OLED + NMEA 2000`

This release receives the same normalized version-1, 40-byte Motor Node packets on Wi-Fi channel 6. It validates the configured Motor Node source MAC and displays 1–8 selected measurements. Freshness is 1,000 ms; stale or invalid display fields show `---` and corresponding NMEA 2000 values are encoded as unavailable. Address claim and node housekeeping continue when engine data is stale.

- Display: SH1107 128x128 OLED, I2C address `0x3C`, SDA GPIO8, SCL GPIO9.
- NMEA 2000: TWAI TX GPIO4, RX GPIO5, 250 kbit/s and a compatible external CAN transceiver.
- Engine instance: `0`; preferred source address: `35` (normal address claim may select another free address).
- Product identification: CraftBridge Instrument Node, software version 1.0.0. Manufacturer code 2046 is the library's default/unregistered value.

Read the Motor Node **SoftAP MAC** with [CraftBridge Node Identity](../CraftBridge_Node_Identity/) and enter it in `kMotorNodeMac` in the Instrument Node `Config.h`. Enter the Instrument Node **STA MAC** in the selected Motor Node's peer configuration. The MACs in the source are development/test values.

## NMEA 2000 mapping

| Normalized value | PGN | Field | Interval |
|---|---:|---|---:|
| RPM | 127488 | Engine speed | 100 ms |
| Coolant temperature | 127489 | Engine coolant temperature | 500 ms |
| Engine hours | 127489 | Total engine hours | 500 ms |
| Oil pressure | 127489 | Engine oil pressure | 500 ms |
| Battery/system voltage | 127489 | Alternator potential | 500 ms |
| Fuel flow | 127489 | Fuel rate | 500 ms |
| Fuel used since startup | 127497 | Trip fuel used | 1,000 ms |
| Trip time since startup | 127496 | Trip run time | 1,000 ms |

The implementation converts Celsius to Kelvin, kPa to Pa and engine hours to seconds. Fuel flow uses litres/hour, fuel used litres and trip runtime seconds. Validity and freshness originate from the received packet.

## Verification

| Test | Result |
|---|---|
| ESP32-S3 compile/link of all current sketch translation units | **PASS** |
| Existing deterministic NMEA 2000 mapping test | **PASS** |
| ESP-NOW RX and OLED regression | **Physically verified** (existing bench evidence) |
| NMEA 2000 simulator-to-validator bench chain | **PASS** (existing bench evidence, PGNs 127488, 127489, 127496 and 127497) |
| Physical NMEA 2000 verification with Garmin/ECHOMAP and final installation | **Pending** |

The fresh target build compiled all three sketch translation units with Arduino-ESP32 3.3.11 and linked them against 40 cached platform/library objects. The previous physical bench chain used a CANable ECU simulator, Motor Node, Instrument Node and independent NMEA 2000 validator. All eight values were represented. Final plotter/installation acceptance remains pending.

## Release contents

| Path | Contents |
|---|---|
| [`firmware/`](firmware/) | Complete Arduino sketch, exact build settings, dependency versions and pairing instructions |

See [Universal Node RevA hardware](../../hardware/Universal_Node_RevA/) for the prototype platform and its validation status.

## License and safety

Firmware is licensed under `GPL-3.0-or-later`; see the [licensing overview](../../LICENSE.md). CraftBridge is experimental, uncertified equipment and must not be the sole source of safety-critical engine information; see the [disclaimer](../../DISCLAIMER.md).
