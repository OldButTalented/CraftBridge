# Instrument Node Display + NMEA 2000 v1.0.0 firmware

## 1. Open the sketch

Open [`CraftBridge_Instrument_Node_Display_NMEA2000_v1_0_0.ino`](CraftBridge_Instrument_Node_Display_NMEA2000_v1_0_0/CraftBridge_Instrument_Node_Display_NMEA2000_v1_0_0.ino) in Arduino IDE from the matching [sketch folder](CraftBridge_Instrument_Node_Display_NMEA2000_v1_0_0/).

## 2. Arduino IDE build settings

| Arduino IDE option | Exact setting |
|---|---|
| ESP32 board package | `esp32 by Espressif Systems 3.3.11` |
| Board | `ESP32S3 Dev Module` |
| Target memory | ESP32-S3 N16R8: 16 MB flash and 8 MB PSRAM |
| Flash Size | `16MB (128Mb)` |
| Flash Mode | `QIO 80MHz` |
| PSRAM | `OPI PSRAM` |
| Partition Scheme | `Default` (board-package default) |
| USB Mode | `Hardware CDC and JTAG` |
| USB CDC On Boot | `Disabled` |
| Upload Mode | `UART0 / Hardware CDC` |
| Upload Speed | `921600` |
| Serial Monitor baud | `115200` |

## 3. Dependencies

Install the following third-party libraries in the Arduino sketchbook libraries folder. They retain their respective licences.

| Library | Verified version or pinned revision |
|---|---|
| [NMEA2000](https://github.com/ttlappalainen/NMEA2000) | 4.24.1, commit `5b7b9fc3ccc18e30ebfba92da6486cffc6251595` |
| [NMEA2000_esp32_twai](https://github.com/sergei/NMEA2000_esp32_twai) | commit `75fd20b7942b4bfb1fd22f74c40d65a73270cc58` |
| Adafruit GFX Library | 1.12.6 |
| Adafruit SH110X | 2.1.15 |
| Adafruit BusIO | 1.17.4 |

## 4. Configure and upload

Configure the Motor Node SoftAP MAC and display fields in `Config.h`. Use the Motor Node release matching your ECU and configure its peer MAC for the Instrument Node. Use channel 6 and the 250 kbit/s NMEA 2000 interface. Select the connected board and port, compile, upload and open the serial monitor at 115200 baud.

The current ESP32-S3 build and link and mapping test passed. See the [release documentation](../) for physical verification status.
