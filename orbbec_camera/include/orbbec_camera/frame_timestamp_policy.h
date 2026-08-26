/*******************************************************************************
 * Copyright (c) 2026 Orbbec 3D Technology, Inc
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *******************************************************************************/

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
