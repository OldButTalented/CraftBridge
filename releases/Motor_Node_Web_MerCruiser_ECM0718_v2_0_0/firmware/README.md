# Motor Node Web MerCruiser ECM0718 v2.0.0 firmware

## 1. Open the sketch

Open [CraftBridge_Motor_Node_Web_MerCruiser_ECM0718_v2_0_0.ino](CraftBridge_Motor_Node_Web_MerCruiser_ECM0718_v2_0_0/CraftBridge_Motor_Node_Web_MerCruiser_ECM0718_v2_0_0.ino) in Arduino IDE from the matching [sketch folder](CraftBridge_Motor_Node_Web_MerCruiser_ECM0718_v2_0_0/).

## 2. Arduino IDE build settings

| Arduino IDE option | Exact setting |
|---|---|
| ESP32 board package | `esp32 by Espressif Systems 3.3.11` |
| Board | `ESP32S3 Dev Module` |
| Target memory | ESP32-S3 N16R8: 16 MB flash and 8 MB PSRAM |
| Flash Size | `16MB (128Mb)` |
| Flash Mode | `QIO 80MHz` |
| PSRAM | `OPI PSRAM` |
| Partition Scheme | `Custom` (uses sketch-local `partitions.csv`) |
| USB Mode | `Hardware CDC and JTAG` |
| USB CDC On Boot | `Disabled` |
| Upload Mode | `UART0 / Hardware CDC` |
| Upload Speed | `921600` |
| Serial Monitor baud | 115200 |

## 3. Dependencies

Install the indicated ESP32 board package. The sketch uses the ESP32 Arduino core.

## 4. Configure and upload

Use [Node Identity](../../CraftBridge_Node_Identity/) to read the Instrument Node STA MAC. Set `kEspNowPeerMac` in `CraftBridge_Motor_Node_Web_MerCruiser_ECM0718_v2_0_0/Config.h`. Wi-Fi/ESP-NOW channel is 6. The current configuration supports one Instrument Node and can be extended to multiple peers.

Select the connected ESP32-S3 board and port, compile, then upload. Open the serial monitor at 115200 baud. Join the CraftBridge-Motor Wi-Fi access point and open http://192.168.4.1/.

## SmartCraft CAN measurement mapping

CAN bitrate: 250 kbit/s. CAN TX GPIO4 and RX GPIO5 connect to a compatible CAN transceiver. Measurements use standard (11-bit) data frames. The page selector is payload byte B0; byte indices start at zero. Multi-byte unsigned fields are big-endian (most significant byte first). Remote, extended and empty measurement frames are ignored.

| Measurement | CAN ID | Selector B0 | Field | Minimum DLC | Scaling | Unit |
|---|---|---|---|---:|---|---|
| Engine speed | 0x170 | 0x00 | B1–B2 (uint16) | 3 | raw | rpm |
| Fuel flow | 0x170 | 0x01 | B1–B2 (uint16) | 3 | raw × 0.01 | L/h |
| Coolant temperature | 0x1A0 | 0x07 | B2 (uint8) | 3 | raw | °C |
| Total engine hours | 0x1A0 | 0x02 | B3–B4 (uint16, minutes) | 5 | raw / 60 | h |
| ECU supply / battery voltage | 0x1A0 | 0x09 | B4–B5 (uint16) | 6 | raw × 0.001 | V |
| ECU-reported oil pressure | 0x1A0 | 0x05 | B3–B4 (uint16) | 5 | raw × 0.01 | kPa |

These fields are implemented in [EngineData.cpp](CraftBridge_Motor_Node_Web_MerCruiser_ECM0718_v2_0_0/EngineData.cpp). Each has a 2,000 ms freshness threshold. Expanded-session loss invalidates the expanded values while RPM can remain independently fresh. Two derived values reset at startup: fuel used (litres), integrated over elapsed time while fuel flow is fresh, and trip run time (seconds), accumulated while fresh RPM is above zero. See [RuntimeMetrics.cpp](CraftBridge_Motor_Node_Web_MerCruiser_ECM0718_v2_0_0/RuntimeMetrics.cpp). The Web interface and ESP-NOW use normalized measurements.

### Measurement evidence

An offline ignition-on capture regression decoded 0 rpm, 0 L/h, 137.8667 h, 1.71 kPa, 10 °C and 12.112 V. Running RPM and fuel-flow accuracy, ECU-reported oil-pressure semantics and full operating-value validation remain pending on the reference MerCruiser.

These are the implemented decoder mappings for the MerCruiser variant. ECU identification is preliminary; authorization and firmware regression are offline verified. The inherited measurement interpretations require physical operating-value validation on the reference installation. See the [ECU-specific authorization document](../../../docs/smartcraft-session-authorization-mercruiser-ecm0718.md) for session behavior and the [release documentation](../) for verification scope.
