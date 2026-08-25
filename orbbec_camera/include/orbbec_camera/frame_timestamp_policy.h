#pragma once

#include <cstdint>

namespace orbbec_camera {

inline uint64_t registeredPairSourceTimestampUs(uint64_t frame_set_timestamp_us,
                                                uint64_t align_target_timestamp_us) {
  return frame_set_timestamp_us != 0 ? frame_set_timestamp_us : align_target_timestamp_us;
}

inline uint64_t imagePublicationTimestampUs(bool depth_registration, bool registered_stream,
                                            uint64_t frame_timestamp_us,
                                            uint64_t frame_set_timestamp_us) {
  return depth_registration && registered_stream ? frame_set_timestamp_us : frame_timestamp_us;
}

}  // namespace orbbec_camera
