#pragma once

#include <cstdint>

#include "EspNowReceiver.h"

namespace craftbridge {

class Nmea2000Publisher {
 public:
  bool begin(uint32_t now_ms);
  void parseMessages();
  void update(const EspNowPacket &packet, bool has_packet,
              uint32_t received_at_ms, uint32_t now_ms);

 private:
  bool ready_ = false;
  uint32_t next_rapid_ms_ = 0;
  uint32_t next_dynamic_ms_ = 0;
  uint32_t next_vessel_trip_ms_ = 0;
  uint32_t next_engine_trip_ms_ = 0;
};

}  // namespace craftbridge