#include "EspNowReceiver.h"

#include "Config.h"

#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>

#include <cstring>

namespace craftbridge {
namespace {

bool isZeroMac(const uint8_t mac[6]) {
  constexpr uint8_t kZeroMac[6]{};
  return std::memcmp(mac, kZeroMac, sizeof(kZeroMac)) == 0;
}

} // namespace

EspNowReceiver *EspNowReceiver::instance_ = nullptr;

bool EspNowReceiver::begin() {
  if (!WiFi.STA.begin(false)) {
    return false;
  }

  if (esp_wifi_get_mac(WIFI_IF_STA, local_mac_) != ESP_OK ||
      isZeroMac(local_mac_)) {
    return false;
  }
  local_mac_valid_ = true;

  if (esp_wifi_set_channel(
          instrument_config::kWifiChannel,
          WIFI_SECOND_CHAN_NONE) != ESP_OK) {
    return false;
  }

  if (esp_now_init() != ESP_OK) {
    return false;
  }

  instance_ = this;
  if (esp_now_register_recv_cb(&EspNowReceiver::onReceive) != ESP_OK) {
    instance_ = nullptr;
    esp_now_deinit();
    return false;
  }

  return true;
}

bool EspNowReceiver::localMac(uint8_t output[6]) const {
  if (output == nullptr || !local_mac_valid_) {
    return false;
  }
  std::memcpy(output, local_mac_, sizeof(local_mac_));
  return true;
}

void EspNowReceiver::onReceive(
    const esp_now_recv_info_t *info,
    const uint8_t *data,
    int data_len) {
  if (instance_ != nullptr) {
    instance_->handleReceive(info, data, data_len);
  }
}

void EspNowReceiver::handleReceive(
    const esp_now_recv_info_t *info,
    const uint8_t *data,
    int data_len) {
  RejectReason reject_reason = RejectReason::None;
  EspNowPacket packet{};
  const bool metadata_valid =
      info != nullptr && info->src_addr != nullptr && info->des_addr != nullptr;

  if (!metadata_valid || data == nullptr) {
    reject_reason = RejectReason::InvalidMetadata;
  } else if (std::memcmp(
                 info->src_addr,
                 instrument_config::kMotorNodeMac,
                 sizeof(instrument_config::kMotorNodeMac)) != 0) {
    reject_reason = RejectReason::SourceMismatch;
  } else if (std::memcmp(
                 info->des_addr,
                 local_mac_,
                 sizeof(local_mac_)) != 0) {
    reject_reason = RejectReason::DestinationMismatch;
  } else if (data_len != static_cast<int>(sizeof(EspNowPacket))) {
    reject_reason = RejectReason::LengthMismatch;
  } else {
    std::memcpy(&packet, data, sizeof(packet));
    if (packet.protocol_version != instrument_config::kProtocolVersion) {
      reject_reason = RejectReason::VersionMismatch;
    }
  }

  const uint32_t received_at_ms = millis();
  portENTER_CRITICAL(&mutex_);
  ++callback_count_;
  last_packet_length_ = data_len;
  has_protocol_version_ = data != nullptr && data_len > 0;
  last_protocol_version_ = has_protocol_version_ ? data[0] : 0;
  has_callback_metadata_ = metadata_valid;
  if (metadata_valid) {
    std::memcpy(last_source_mac_, info->src_addr, sizeof(last_source_mac_));
    std::memcpy(
        last_destination_mac_,
        info->des_addr,
        sizeof(last_destination_mac_));
  }

  if (reject_reason == RejectReason::None) {
    latest_packet_ = packet;
    received_at_ms_ = received_at_ms;
    ++received_packets_;
    has_packet_ = true;
    new_packet_ = true;
  } else {
    ++rejected_packets_;
    switch (reject_reason) {
      case RejectReason::SourceMismatch:
        ++source_mismatch_count_;
        break;
      case RejectReason::DestinationMismatch:
        ++destination_mismatch_count_;
        break;
      case RejectReason::LengthMismatch:
        ++length_mismatch_count_;
        break;
      case RejectReason::VersionMismatch:
        ++version_mismatch_count_;
        break;
      case RejectReason::InvalidMetadata:
      case RejectReason::None:
        break;
    }
  }
  portEXIT_CRITICAL(&mutex_);
}

void EspNowReceiver::takeSnapshot(EspNowReceiverState &state) {
  portENTER_CRITICAL(&mutex_);
  state.packet = latest_packet_;
  std::memcpy(state.last_source_mac, last_source_mac_, sizeof(last_source_mac_));
  std::memcpy(
      state.last_destination_mac,
      last_destination_mac_,
      sizeof(last_destination_mac_));
  state.received_at_ms = received_at_ms_;
  state.callback_count = callback_count_;
  state.received_packets = received_packets_;
  state.rejected_packets = rejected_packets_;
  state.source_mismatch_count = source_mismatch_count_;
  state.destination_mismatch_count = destination_mismatch_count_;
  state.length_mismatch_count = length_mismatch_count_;
  state.version_mismatch_count = version_mismatch_count_;
  state.last_packet_length = last_packet_length_;
  state.last_protocol_version = last_protocol_version_;
  state.has_callback_metadata = has_callback_metadata_;
  state.has_protocol_version = has_protocol_version_;
  state.has_packet = has_packet_;
  state.new_packet = new_packet_;
  new_packet_ = false;
  portEXIT_CRITICAL(&mutex_);
}

} // namespace craftbridge
