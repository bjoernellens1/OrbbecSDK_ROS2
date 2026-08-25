#pragma once

#include <cstdint>

namespace orbbec_camera {

inline uint64_t imagePublicationTimestampUs(bool depth_registration, bool registered_stream,
                                            uint64_t frame_timestamp_us,
                                            uint64_t frame_set_timestamp_us) {
  return depth_registration && registered_stream ? frame_set_timestamp_us : frame_timestamp_us;
}

}  // namespace orbbec_camera
