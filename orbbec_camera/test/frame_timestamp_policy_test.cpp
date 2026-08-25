#include "orbbec_camera/frame_timestamp_policy.h"

#include <cstdint>
#include <iostream>

int main() {
  constexpr uint64_t color_timestamp_us = 1000;
  constexpr uint64_t depth_timestamp_us = 1001;
  constexpr uint64_t frame_set_timestamp_us = 999;

  const auto color = orbbec_camera::imagePublicationTimestampUs(
      true, true, color_timestamp_us, frame_set_timestamp_us);
  const auto depth = orbbec_camera::imagePublicationTimestampUs(
      true, true, depth_timestamp_us, frame_set_timestamp_us);
  if (color != frame_set_timestamp_us || depth != frame_set_timestamp_us) {
    std::cerr << "registered color/depth must share the FrameSet source stamp\n";
    return 1;
  }

  const auto frame_set_source = orbbec_camera::registeredPairSourceTimestampUs(
      frame_set_timestamp_us, color_timestamp_us);
  const auto synthetic_frame_set_source = orbbec_camera::registeredPairSourceTimestampUs(
      0, color_timestamp_us);
  const auto missing_source = orbbec_camera::registeredPairSourceTimestampUs(0, 0);
  if (frame_set_source != frame_set_timestamp_us ||
      synthetic_frame_set_source != color_timestamp_us ||
      missing_source != 0) {
    std::cerr << "registered pairs must use the alignment target source stamp\n";
    return 1;
  }

  const auto next_pair_source = orbbec_camera::registeredPairSourceTimestampUs(
      0, color_timestamp_us + 1);
  if (next_pair_source <= synthetic_frame_set_source) {
    std::cerr << "increasing alignment-target stamps must remain increasing\n";
    return 1;
  }

  const auto unregistered = orbbec_camera::imagePublicationTimestampUs(
      false, true, color_timestamp_us, frame_set_timestamp_us);
  const auto unrelated = orbbec_camera::imagePublicationTimestampUs(
      true, false, depth_timestamp_us, frame_set_timestamp_us);
  if (unregistered != color_timestamp_us || unrelated != depth_timestamp_us) {
    std::cerr << "unregistered streams must retain their own source stamp\n";
    return 1;
  }
  return 0;
}
