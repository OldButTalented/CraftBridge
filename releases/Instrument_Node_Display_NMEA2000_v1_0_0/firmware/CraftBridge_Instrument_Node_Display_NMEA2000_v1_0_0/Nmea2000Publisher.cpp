#include "Nmea2000Publisher.h"

#include "Config.h"
#include "Nmea2000Mapping.h"

#include <Arduino.h>
#include <N2kMessages.h>
#include <NMEA2000_esp32_twai.h>

#include <cstdio>

namespace craftbridge {
namespace {

namespace config = instrument_config;
namespace mapping = nmea2000_mapping;

NMEA2000_esp32_twai nmea2000(
    static_cast<gpio_num_t>(config::kNmea2000CanTxPin),
    static_cast<gpio_num_t>(config::kNmea2000CanRxPin),
    TWAI_MODE_NORMAL,
    20,
    20);

const unsigned long kTransmitPgns[] PROGMEM = {
    127488L,
    127489L,
    127496L,
    127497L,
    0,
};

char model_serial_code[16]{};

double nmeaValue(
    bool fresh,
    const EspNowPacket &packet,
    uint8_t bit,
    double value) {
  return mapping::valueOrUnavailable(
      fresh,
      packet.validity_mask,
      bit,
      value,
      N2kDoubleNA);
}

void sendEngineRapid(const EspNowPacket &packet, bool fresh) {
  tN2kMsg message;
  SetN2kPGN127488(
      message,
      config::kNmea2000EngineInstance,
      nmeaValue(fresh, packet, mapping::kRpmValid, packet.rpm),
      N2kDoubleNA,
      N2kInt8NA);
  nmea2000.SendMsg(message);
}

void sendEngineDynamic(const EspNowPacket &packet, bool fresh) {
  tN2kMsg message;
  tN2kEngineDiscreteStatus1 status1{};
  tN2kEngineDiscreteStatus2 status2{};

  const double oil_pressure_pa = mapping::kilopascalToPascal(
      static_cast<double>(packet.oil_pressure_kpa));
  const double coolant_kelvin = mapping::celsiusToKelvin(
      static_cast<double>(packet.coolant_temperature_c));
  const double engine_seconds = mapping::hoursToSeconds(
      static_cast<double>(packet.runtime_hours));

  SetN2kPGN127489(
      message,
      config::kNmea2000EngineInstance,
      nmeaValue(
          fresh, packet, mapping::kOilPressureValid, oil_pressure_pa),
      N2kDoubleNA,
      nmeaValue(
          fresh, packet, mapping::kCoolantTemperatureValid, coolant_kelvin),
      nmeaValue(
          fresh, packet, mapping::kBatteryVoltageValid,
          packet.battery_voltage_v),
      nmeaValue(
          fresh, packet, mapping::kFuelFlowValid, packet.fuel_flow_lph),
      nmeaValue(
          fresh, packet, mapping::kRuntimeHoursValid, engine_seconds),
      N2kDoubleNA,
      N2kDoubleNA,
      N2kInt8NA,
      N2kInt8NA,
      status1,
      status2);
  nmea2000.SendMsg(message);
}

void setVesselTripParameters(tN2kMsg &message, double trip_run_time_s) {
  message.SetPGN(127496L);
  message.Priority = 5;
  message.Add4ByteUDouble(N2kDoubleNA, 0.001);  // Time to empty.
  message.Add4ByteUDouble(N2kDoubleNA, 0.01);   // Distance to empty.
  message.Add2ByteUDouble(N2kDoubleNA, 1.0);    // Estimated fuel remaining.
  message.Add4ByteUDouble(trip_run_time_s, 0.001);
}

void sendVesselTrip(const EspNowPacket &packet, bool fresh) {
  tN2kMsg message;
  setVesselTripParameters(
      message,
      nmeaValue(
          fresh, packet, mapping::kTripTimeValid, packet.trip_time_s));
  nmea2000.SendMsg(message);
}

void sendEngineTrip(const EspNowPacket &packet, bool fresh) {
  tN2kMsg message;
  SetN2kPGN127497(
      message,
      config::kNmea2000EngineInstance,
      nmeaValue(
          fresh, packet, mapping::kFuelUsedValid, packet.fuel_used_l),
      N2kDoubleNA,
      N2kDoubleNA,
      N2kDoubleNA);
  // NMEA2000 4.24.1's builder uses priority 2; its own PGN registry specifies 5.
  message.Priority = 5;
  nmea2000.SendMsg(message);
}

}  // namespace

bool Nmea2000Publisher::begin(uint32_t now_ms) {
  const uint64_t chip_id = ESP.getEfuseMac();
  uint32_t unique_number = static_cast<uint32_t>(chip_id & 0x1fffffUL);
  if (unique_number == 0) {
    unique_number = 1;
  }
  std::snprintf(
      model_serial_code,
      sizeof(model_serial_code),
      "%08lX",
      static_cast<unsigned long>(unique_number));

  nmea2000.SetN2kCANSendFrameBufSize(40);
  nmea2000.SetN2kCANMsgBufSize(10);
  nmea2000.SetProductInformation(
      model_serial_code,
      config::kNmea2000ProductCode,
      "CraftBridge Instrument Node",
      "1.0.0",
      "1.0.0");
  nmea2000.SetDeviceInformation(
      unique_number,
      config::kNmea2000DeviceFunction,
      config::kNmea2000DeviceClass,
      config::kNmea2000ManufacturerCode,
      4);
  nmea2000.SetMode(
      tNMEA2000::N2km_NodeOnly,
      config::kNmea2000PreferredSourceAddress);
  nmea2000.EnableForward(false);
  nmea2000.ExtendTransmitMessages(kTransmitPgns);

  next_rapid_ms_ = now_ms + config::kNmea2000RapidIntervalMs;
  next_dynamic_ms_ = now_ms + config::kNmea2000DynamicIntervalMs;
  next_vessel_trip_ms_ = now_ms + config::kNmea2000VesselTripIntervalMs;
  next_engine_trip_ms_ = now_ms + config::kNmea2000EngineTripIntervalMs;
  ready_ = nmea2000.Open();
  return ready_;
}

void Nmea2000Publisher::parseMessages() {
  if (ready_) {
    nmea2000.ParseMessages();
  }
}

void Nmea2000Publisher::update(
    const EspNowPacket &packet,
    bool has_packet,
    uint32_t received_at_ms,
    uint32_t now_ms) {
  if (!ready_) {
    return;
  }

  const bool fresh = mapping::datasetFresh(
      has_packet,
      received_at_ms,
      now_ms,
      config::kRemoteFreshnessMs);

  if (mapping::consumeTimer(
          now_ms,
          config::kNmea2000RapidIntervalMs,
          next_rapid_ms_)) {
    sendEngineRapid(packet, fresh);
  }
  if (mapping::consumeTimer(
          now_ms,
          config::kNmea2000DynamicIntervalMs,
          next_dynamic_ms_)) {
    sendEngineDynamic(packet, fresh);
  }
  if (mapping::consumeTimer(
          now_ms,
          config::kNmea2000VesselTripIntervalMs,
          next_vessel_trip_ms_)) {
    sendVesselTrip(packet, fresh);
  }
  if (mapping::consumeTimer(
          now_ms,
          config::kNmea2000EngineTripIntervalMs,
          next_engine_trip_ms_)) {
    sendEngineTrip(packet, fresh);
  }
}

}  // namespace craftbridge