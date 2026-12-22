#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>

#include <cstdio>
#include <cstring>

#include <esp_wifi.h>

#include "Config.h"
#include "EspNowReceiver.h"
#include "Nmea2000Publisher.h"

// CraftBridge 3B/3C Instrument Node ESP-NOW receiver.
// Display: 1.5-inch 128x128 monochrome SH1107 OLED over I2C.
// Frozen OLED pinout: SDA = GPIO8, SCL = GPIO9.
// NMEA 2000 publishes the same normalized ESP-NOW runtime state as the display.

namespace {

constexpr uint8_t kRpmValid = 1u << 0;
constexpr uint8_t kCoolantTemperatureValid = 1u << 1;
constexpr uint8_t kRuntimeHoursValid = 1u << 2;
constexpr uint8_t kOilPressureValid = 1u << 3;
constexpr uint8_t kBatteryVoltageValid = 1u << 4;
constexpr uint8_t kFuelFlowValid = 1u << 5;
constexpr uint8_t kFuelUsedValid = 1u << 6;
constexpr uint8_t kTripTimeValid = 1u << 7;

Adafruit_SH1107 display(128, 128, &Wire);
craftbridge::EspNowReceiver receiver;
craftbridge::Nmea2000Publisher nmea2000_publisher;
craftbridge::EspNowPacket nmea2000_packet{};
bool nmea2000_has_packet = false;
uint32_t nmea2000_received_at_ms = 0;
bool display_ready = false;
bool first_packet_logged = false;
bool last_dataset_fresh = false;
uint32_t last_display_refresh_ms = 0;
uint32_t last_rx_diagnostics_ms = 0;
bool first_callback_logged = false;
bool first_source_reject_logged = false;
bool first_destination_reject_logged = false;
bool first_length_reject_logged = false;
bool first_version_reject_logged = false;

constexpr uint32_t kRxDiagnosticsIntervalMs = 10000;

bool writeSerialNonBlocking(const char *line) {
  const size_t length = std::strlen(line);
  if (Serial.availableForWrite() < static_cast<int>(length)) {
    return false;
  }
  return Serial.write(
      reinterpret_cast<const uint8_t *>(line),
      length) == length;
}

void formatMac(char *output, size_t output_size, const uint8_t mac[6]) {
  std::snprintf(
      output,
      output_size,
      "%02X:%02X:%02X:%02X:%02X:%02X",
      mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
}
void drawLine(std::size_t index, const char *text) {
  constexpr uint8_t kTextHeight = 8;
  const uint8_t line_spacing = static_cast<uint8_t>(
      128 / craftbridge::instrument_config::kDisplayFieldCount);
  const uint8_t top_margin =
      line_spacing > kTextHeight
          ? static_cast<uint8_t>((line_spacing - kTextHeight) / 2)
          : 0;
  display.setCursor(0, top_margin + index * line_spacing);
  display.println(text);
}

void formatUnavailable(char *line, size_t line_size, const char *label) {
  std::snprintf(line, line_size, "%-10s---", label);
}

bool valueAvailable(
    const craftbridge::EspNowPacket &packet,
    bool dataset_fresh,
    uint8_t validity_bit) {
  return dataset_fresh && (packet.validity_mask & validity_bit) != 0;
}

void formatField(
    craftbridge::instrument_config::DisplayField field,
    const craftbridge::EspNowPacket &packet,
    bool dataset_fresh,
    char *line,
    size_t line_size) {
  using craftbridge::instrument_config::DisplayField;

  switch (field) {
    case DisplayField::Rpm:
      if (valueAvailable(packet, dataset_fresh, kRpmValid)) {
        std::snprintf(line, line_size, "%-10s%u", "RPM", packet.rpm);
      } else {
        formatUnavailable(line, line_size, "RPM");
      }
      return;

    case DisplayField::CoolantTemperature:
      if (valueAvailable(
              packet,
              dataset_fresh,
              kCoolantTemperatureValid)) {
        std::snprintf(
            line,
            line_size,
            "%-10s%d C",
            "TEMP",
            packet.coolant_temperature_c);
      } else {
        formatUnavailable(line, line_size, "TEMP");
      }
      return;

    case DisplayField::RuntimeHours:
      if (valueAvailable(packet, dataset_fresh, kRuntimeHoursValid)) {
        std::snprintf(
            line,
            line_size,
            "%-10s%.1f",
            "HOURS",
            static_cast<double>(packet.runtime_hours));
      } else {
        formatUnavailable(line, line_size, "HOURS");
      }
      return;

    case DisplayField::OilPressure:
      if (valueAvailable(packet, dataset_fresh, kOilPressureValid)) {
        std::snprintf(
            line,
            line_size,
            "%-10s%.0f kPa",
            "OIL",
            static_cast<double>(packet.oil_pressure_kpa));
      } else {
        formatUnavailable(line, line_size, "OIL");
      }
      return;

    case DisplayField::BatteryVoltage:
      if (valueAvailable(packet, dataset_fresh, kBatteryVoltageValid)) {
        std::snprintf(
            line,
            line_size,
            "%-10s%.1f V",
            "BATT",
            static_cast<double>(packet.battery_voltage_v));
      } else {
        formatUnavailable(line, line_size, "BATT");
      }
      return;

    case DisplayField::FuelFlow:
      if (valueAvailable(packet, dataset_fresh, kFuelFlowValid)) {
        std::snprintf(
            line,
            line_size,
            "%-10s%.1f L/h",
            "FUEL",
            static_cast<double>(packet.fuel_flow_lph));
      } else {
        formatUnavailable(line, line_size, "FUEL");
      }
      return;

    case DisplayField::FuelUsed:
      if (valueAvailable(packet, dataset_fresh, kFuelUsedValid)) {
        std::snprintf(
            line,
            line_size,
            "%-10s%.1f L",
            "USED",
            static_cast<double>(packet.fuel_used_l));
      } else {
        formatUnavailable(line, line_size, "USED");
      }
      return;

    case DisplayField::TripTime:
      if (valueAvailable(packet, dataset_fresh, kTripTimeValid)) {
        const uint32_t hours = packet.trip_time_s / 3600u;
        const uint32_t minutes = (packet.trip_time_s / 60u) % 60u;
        std::snprintf(
            line,
            line_size,
            "%-10s%02lu:%02lu",
            "TRIP",
            static_cast<unsigned long>(hours),
            static_cast<unsigned long>(minutes));
      } else {
        formatUnavailable(line, line_size, "TRIP");
      }
      return;
  }
}

void renderDisplay(
    const craftbridge::EspNowPacket &packet,
    bool dataset_fresh) {
  display.clearDisplay();
  display.setTextColor(SH110X_WHITE);
  display.setTextSize(1);
  display.setTextWrap(false);

  for (std::size_t index = 0;
       index < craftbridge::instrument_config::kDisplayFieldCount;
       ++index) {
    char line[22]{};
    formatField(
        craftbridge::instrument_config::kDisplayFields[index],
        packet,
        dataset_fresh,
        line,
        sizeof(line));
    drawLine(index, line);
  }

  display.display();
}

void printMac(const char *label, const uint8_t mac[6]) {
  Serial.printf(
      "%s: %02X:%02X:%02X:%02X:%02X:%02X\n",
      label,
      mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
}

} // namespace

void setup() {
  Serial.begin(craftbridge::instrument_config::kSerialBaud);
  delay(200);

  Serial.println(craftbridge::instrument_config::kFirmwareIdentity);
  printMac(
      "Motor Node MAC",
      craftbridge::instrument_config::kMotorNodeMac);
  Serial.printf(
      "ESP-NOW channel: %u\n",
      craftbridge::instrument_config::kWifiChannel);

  Wire.begin(
      craftbridge::instrument_config::kOledSdaPin,
      craftbridge::instrument_config::kOledSclPin);
  display_ready = display.begin(
      craftbridge::instrument_config::kOledAddress,
      true);
  if (display_ready) {
    craftbridge::EspNowPacket empty_packet{};
    renderDisplay(empty_packet, false);
    Serial.println("SH1107 OLED ready");
  } else {
    Serial.println("ERROR: SH1107 OLED initialization failed at 0x3C");
  }

  const bool receiver_ready = receiver.begin();
  uint8_t local_mac[6]{};
  if (receiver.localMac(local_mac)) {
    printMac("Local MAC", local_mac);
  } else {
    Serial.println("Local MAC: unavailable");
  }
  uint8_t runtime_channel = 0;
  wifi_second_chan_t secondary_channel = WIFI_SECOND_CHAN_NONE;
  if (esp_wifi_get_channel(&runtime_channel, &secondary_channel) == ESP_OK) {
    Serial.printf("ESP-NOW runtime channel: %u\n", runtime_channel);
  } else {
    Serial.println("ESP-NOW runtime channel: unavailable");
  }
  Serial.println(
      receiver_ready
          ? "ESP-NOW receiver ready"
          : "ERROR: ESP-NOW receiver initialization failed");

  const bool nmea2000_ready = nmea2000_publisher.begin(millis());
  Serial.printf(
      "NMEA2000: %s, 250 kbit/s TX GPIO%d RX GPIO%d engine=%u preferred_src=%u\n",
      nmea2000_ready ? "enabled" : "ERROR: initialization failed",
      craftbridge::instrument_config::kNmea2000CanTxPin,
      craftbridge::instrument_config::kNmea2000CanRxPin,
      craftbridge::instrument_config::kNmea2000EngineInstance,
      craftbridge::instrument_config::kNmea2000PreferredSourceAddress);
}

void loop() {
  const uint32_t now_ms = millis();
  nmea2000_publisher.parseMessages();
  nmea2000_publisher.update(
      nmea2000_packet,
      nmea2000_has_packet,
      nmea2000_received_at_ms,
      now_ms);

  if (now_ms - last_display_refresh_ms <
      craftbridge::instrument_config::kDisplayRefreshMs) {
    return;
  }
  last_display_refresh_ms = now_ms;

  craftbridge::EspNowReceiverState state{};
  receiver.takeSnapshot(state);
  nmea2000_packet = state.packet;
  nmea2000_has_packet = state.has_packet;
  nmea2000_received_at_ms = state.received_at_ms;
  const bool dataset_fresh =
      state.has_packet &&
      now_ms - state.received_at_ms <=
          craftbridge::instrument_config::kRemoteFreshnessMs;

  char diagnostic_line[224]{};
  if (!first_callback_logged && state.callback_count > 0) {
    std::snprintf(
        diagnostic_line,
        sizeof(diagnostic_line),
        "ESP-NOW RX first callback: len=%ld version=%u\n",
        static_cast<long>(state.last_packet_length),
        state.last_protocol_version);
    first_callback_logged = writeSerialNonBlocking(diagnostic_line);
  }

  if (state.source_mismatch_count > 0 && !first_source_reject_logged) {
    char received_source_mac[18]{};
    char expected_source_mac[18]{};
    formatMac(
        received_source_mac,
        sizeof(received_source_mac),
        state.last_source_mac);
    formatMac(
        expected_source_mac,
        sizeof(expected_source_mac),
        craftbridge::instrument_config::kMotorNodeMac);
    std::snprintf(
        diagnostic_line,
        sizeof(diagnostic_line),
        "ESP-NOW source MAC mismatch\nReceived:  %s\nExpected:  %s\n",
        received_source_mac,
        expected_source_mac);
    first_source_reject_logged = writeSerialNonBlocking(diagnostic_line);
  }

  struct RejectLog {
    uint32_t count;
    bool *logged;
    const char *reason;
  };
  RejectLog reject_logs[] = {
      {state.destination_mismatch_count, &first_destination_reject_logged, "destination_mac"},
      {state.length_mismatch_count, &first_length_reject_logged, "length"},
      {state.version_mismatch_count, &first_version_reject_logged, "version"},
  };
  for (RejectLog &reject : reject_logs) {
    if (reject.count > 0 && !*reject.logged) {
      std::snprintf(
          diagnostic_line,
          sizeof(diagnostic_line),
          "ESP-NOW RX first reject: %s\n",
          reject.reason);
      *reject.logged = writeSerialNonBlocking(diagnostic_line);
    }
  }
  if (state.new_packet && !first_packet_logged) {
    Serial.printf(
        "First valid packet: sequence=%lu boot_id=%08lX received=%lu rejected=%lu\n",
        static_cast<unsigned long>(state.packet.sequence),
        static_cast<unsigned long>(state.packet.boot_id),
        static_cast<unsigned long>(state.received_packets),
        static_cast<unsigned long>(state.rejected_packets));
    first_packet_logged = true;
  }

  if (display_ready &&
      (state.new_packet || dataset_fresh != last_dataset_fresh)) {
    renderDisplay(state.packet, dataset_fresh);
  }
  last_dataset_fresh = dataset_fresh;

  if (now_ms - last_rx_diagnostics_ms >= kRxDiagnosticsIntervalMs) {
    char source_mac[18] = "unavailable";
    char destination_mac[18] = "unavailable";
    if (state.has_callback_metadata) {
      formatMac(source_mac, sizeof(source_mac), state.last_source_mac);
      formatMac(
          destination_mac,
          sizeof(destination_mac),
          state.last_destination_mac);
    }
    std::snprintf(
        diagnostic_line,
        sizeof(diagnostic_line),
        "ESP-NOW RX: callbacks=%lu accepted=%lu rejected=%lu src=%lu dst=%lu len=%lu ver=%lu last_src=%s last_dst=%s last_len=%ld last_ver=%u seq=%lu boot=%08lX fresh=%s\n",
        static_cast<unsigned long>(state.callback_count),
        static_cast<unsigned long>(state.received_packets),
        static_cast<unsigned long>(state.rejected_packets),
        static_cast<unsigned long>(state.source_mismatch_count),
        static_cast<unsigned long>(state.destination_mismatch_count),
        static_cast<unsigned long>(state.length_mismatch_count),
        static_cast<unsigned long>(state.version_mismatch_count),
        source_mac,
        destination_mac,
        static_cast<long>(state.last_packet_length),
        state.last_protocol_version,
        static_cast<unsigned long>(state.packet.sequence),
        static_cast<unsigned long>(state.packet.boot_id),
        dataset_fresh ? "yes" : "no");
    if (writeSerialNonBlocking(diagnostic_line)) {
      last_rx_diagnostics_ms = now_ms;
    }
  }
}
