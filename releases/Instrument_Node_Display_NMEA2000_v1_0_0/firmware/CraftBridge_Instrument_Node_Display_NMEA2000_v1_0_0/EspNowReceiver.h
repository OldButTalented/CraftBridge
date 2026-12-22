#pragma once

#include <cstdint>

#include <esp_now.h>
#include <freertos/FreeRTOS.h>

namespace craftbridge {

#pragma pack(push, 1)
struct EspNowPacket {
  uint8_t protocol_version;
  uint8_t validity_mask;
  uint16_t reserved;
  uint32_t sequence;
  uint32_t boot_id;
  uint16_t rpm;
  int16_t coolant_temperature_c;
  float runtime_hours;
  float oil_pressure_kpa;
  float battery_voltage_v;
  float fuel_flow_lph;
  float fuel_used_l;
  uint32_t trip_time_s;
};
#pragma pack(pop)

static_assert(sizeof(EspNowPacket) == 40, "Unexpected ESP-NOW packet size");

struct EspNowReceiverState {
  EspNowPacket packet{};
  uint8_t last_source_mac[6]{};
  uint8_t last_destination_mac[6]{};
  uint32_t received_at_ms{};
  uint32_t callback_count{};
  uint32_t received_packets{};
  uint32_t rejected_packets{};
  uint32_t source_mismatch_count{};
  uint32_t destination_mismatch_count{};
  uint32_t length_mismatch_count{};
  uint32_t version_mismatch_count{};
  int32_t last_packet_length{};
  uint8_t last_protocol_version{};
  bool has_callback_metadata{};
  bool has_protocol_version{};
  bool has_packet{};
  bool new_packet{};
};

class EspNowReceiver {
public:
  bool begin();
  bool localMac(uint8_t output[6]) const;
  void takeSnapshot(EspNowReceiverState &state);

private:
  enum class RejectReason : uint8_t {
    None,
    SourceMismatch,
    DestinationMismatch,
    LengthMismatch,
    VersionMismatch,
    InvalidMetadata,
  };

  static void onReceive(
      const esp_now_recv_info_t *info,
      const uint8_t *data,
      int data_len);
  void handleReceive(
      const esp_now_recv_info_t *info,
      const uint8_t *data,
      int data_len);

  static EspNowReceiver *instance_;

  portMUX_TYPE mutex_ = portMUX_INITIALIZER_UNLOCKED;
  uint8_t local_mac_[6]{};
  EspNowPacket latest_packet_{};
  uint8_t last_source_mac_[6]{};
  uint8_t last_destination_mac_[6]{};
  uint32_t received_at_ms_{};
  uint32_t callback_count_{};
  uint32_t received_packets_{};
  uint32_t rejected_packets_{};
  uint32_t source_mismatch_count_{};
  uint32_t destination_mismatch_count_{};
  uint32_t length_mismatch_count_{};
  uint32_t version_mismatch_count_{};
  int32_t last_packet_length_{};
  uint8_t last_protocol_version_{};
  bool local_mac_valid_{};
  bool has_callback_metadata_{};
  bool has_protocol_version_{};
  bool has_packet_{};
  bool new_packet_{};
};

} // namespace craftbridge
