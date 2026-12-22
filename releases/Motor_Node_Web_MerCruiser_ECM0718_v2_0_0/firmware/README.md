# Motor Node Web MerCruiser ECM0718 v2.0.0 firmware

[`CraftBridge_Motor_Node_Web_MerCruiser_ECM0718_v2_0_0/`](CraftBridge_Motor_Node_Web_MerCruiser_ECM0718_v2_0_0/) contains the complete offline-verified Arduino sketch.

Open [`CraftBridge_Motor_Node_Web_MerCruiser_ECM0718_v2_0_0.ino`](CraftBridge_Motor_Node_Web_MerCruiser_ECM0718_v2_0_0/CraftBridge_Motor_Node_Web_MerCruiser_ECM0718_v2_0_0.ino) directly in Arduino IDE. The sketch folder and `.ino` file share the same name.

## Arduino IDE build settings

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
| Serial Monitor baud | `115200` |

The target settings match the local ESP32-S3 compile/link verification. Physical ECU and firmware upload verification remain pending for the MerCruiser variant.

The first ESP-NOW iteration uses compile-time peer MAC configuration in `Config.h`. Configure the receiving Instrument Node STA MAC deliberately for the target device. The Wi-Fi/ESP-NOW channel is `6`.

See the [release documentation](../) for scope, verification and outstanding physical tests.
