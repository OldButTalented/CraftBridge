#pragma once

#include <cstddef>
#include <cstdint>

namespace craftbridge::instrument_config {

inline constexpr char kFirmwareIdentity[] =
    "CraftBridge-Instrument-Node-Display-NMEA2000/1.0.0";
inline constexpr uint32_t kSerialBaud = 115200;

inline constexpr int kOledSdaPin = 8;
inline constexpr int kOledSclPin = 9;
inline constexpr uint8_t kOledAddress = 0x3C;

inline constexpr uint8_t kWifiChannel = 6;
inline constexpr uint8_t kMotorNodeMac[6] = {
    0x2A, 0x84, 0x85, 0x91, 0x50, 0x18};
inline constexpr uint32_t kRemoteFreshnessMs = 1000;
inline constexpr uint32_t kDisplayRefreshMs = 250;
inline constexpr uint8_t kProtocolVersion = 1;

inline constexpr int kNmea2000CanTxPin = 4;
inline constexpr int kNmea2000CanRxPin = 5;
inline constexpr uint8_t kNmea2000EngineInstance = 0;
inline constexpr uint8_t kNmea2000PreferredSourceAddress = 35;
inline constexpr uint16_t kNmea2000ProductCode = 1;
inline constexpr uint16_t kNmea2000ManufacturerCode = 2046;
inline constexpr uint8_t kNmea2000DeviceFunction = 132;
inline constexpr uint8_t kNmea2000DeviceClass = 25;
inline constexpr uint32_t kNmea2000RapidIntervalMs = 100;
inline constexpr uint32_t kNmea2000DynamicIntervalMs = 500;
inline constexpr uint32_t kNmea2000VesselTripIntervalMs = 1000;
inline constexpr uint32_t kNmea2000EngineTripIntervalMs = 1000;

enum class DisplayField : uint8_t {
  Rpm,
  CoolantTemperature,
  RuntimeHours,
  OilPressure,
  BatteryVoltage,
  FuelFlow,
  FuelUsed,
  TripTime,
};

inline constexpr DisplayField kDisplayFields[] = {
    DisplayField::Rpm,
    DisplayField::CoolantTemperature,
    DisplayField::RuntimeHours,
    DisplayField::OilPressure,
    DisplayField::BatteryVoltage,
    DisplayField::FuelFlow,
    DisplayField::FuelUsed,
    DisplayField::TripTime,
};
inline constexpr std::size_t kDisplayFieldCount =
    sizeof(kDisplayFields) / sizeof(kDisplayFields[0]);

static_assert(kDisplayFieldCount > 0, "Select at least one display field");
static_assert(kDisplayFieldCount <= 8, "128x128 OLED supports at most 8 fields");

} // namespace craftbridge::instrument_config
