#pragma once

#include <cstdint>

namespace craftbridge::nmea2000_mapping {

inline constexpr uint8_t kRpmValid = 1u << 0;
inline constexpr uint8_t kCoolantTemperatureValid = 1u << 1;
inline constexpr uint8_t kRuntimeHoursValid = 1u << 2;
inline constexpr uint8_t kOilPressureValid = 1u << 3;
inline constexpr uint8_t kBatteryVoltageValid = 1u << 4;
inline constexpr uint8_t kFuelFlowValid = 1u << 5;
inline constexpr uint8_t kFuelUsedValid = 1u << 6;
inline constexpr uint8_t kTripTimeValid = 1u << 7;

inline bool fieldAvailable(bool dataset_fresh, uint8_t validity_mask,
                           uint8_t validity_bit) {
  return dataset_fresh && (validity_mask & validity_bit) != 0;
}

inline double valueOrUnavailable(bool dataset_fresh, uint8_t validity_mask,
                                 uint8_t validity_bit, double value,
                                 double unavailable) {
  return fieldAvailable(dataset_fresh, validity_mask, validity_bit)
             ? value
             : unavailable;
}

inline bool datasetFresh(bool has_packet, uint32_t received_at_ms,
                         uint32_t now_ms, uint32_t timeout_ms) {
  return has_packet && now_ms - received_at_ms <= timeout_ms;
}

inline double celsiusToKelvin(double celsius) {
  return celsius + 273.15;
}

inline double kilopascalToPascal(double kilopascal) {
  return kilopascal * 1000.0;
}

inline double hoursToSeconds(double hours) {
  return hours * 3600.0;
}

inline bool timerReached(uint32_t now_ms, uint32_t deadline_ms) {
  return static_cast<int32_t>(now_ms - deadline_ms) >= 0;
}

inline bool consumeTimer(uint32_t now_ms, uint32_t interval_ms,
                         uint32_t &deadline_ms) {
  if (!timerReached(now_ms, deadline_ms)) {
    return false;
  }
  do {
    deadline_ms += interval_ms;
  } while (timerReached(now_ms, deadline_ms));
  return true;
}

}  // namespace craftbridge::nmea2000_mapping