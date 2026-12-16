// Copyright 2026 The Cobalt Authors. All Rights Reserved.
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

#ifndef STARBOARD_ANDROID_SHARED_MEDIA_CODEC_VIDEO_DECODER_HELPERS_H_
#define STARBOARD_ANDROID_SHARED_MEDIA_CODEC_VIDEO_DECODER_HELPERS_H_

#include <array>
#include <functional>
#include <optional>
#include <string>
#include <string_view>

#include "starboard/common/size.h"
#include "starboard/configuration.h"
#include "starboard/decode_target.h"
#include "starboard/media.h"

namespace starboard {

class ExperimentalFeatures;

// Runs the initial decoder lookup and, only when software was required,
// retries with hardware. The HDR requirement is preserved across both calls.
using VideoDecoderLookup =
    std::function<std::string(bool require_software_codec, bool must_support_hdr)>;
std::string FindVideoDecoderWithFallback(bool require_software_codec,
                                         bool must_support_hdr,
                                         const VideoDecoderLookup& lookup);

bool IsSoftwareDecoderRequired(const ExperimentalFeatures& features,
                               const std::string& max_video_capabilities);

std::optional<Size> ParseMaxResolution(
    const std::string& max_video_capabilities,
    std::string_view param_name,
    const Size& frame_size);

bool Equal(const SbMediaMasteringMetadata& lhs,
           const SbMediaMasteringMetadata& rhs);

bool IsIdentity(const SbMediaColorMetadata& color_metadata);

// Returns true only for HDR transfer functions (PQ/ST 2084 or HLG).
bool IsHdrTransfer(SbMediaTransferId transfer);

// Returns the supplied color metadata, or an explicit BT.709 SDR default for
// high-resolution VP9 when the stream metadata is omitted/identity. Other
// codecs and lower resolutions are left unchanged.
std::optional<SbMediaColorMetadata> GetColorMetadataForMediaCodec(
    SbMediaVideoCodec video_codec,
    const Size& frame_size,
    const SbMediaColorMetadata* color_metadata);

struct DecodeTargetGeometry {
  SbDecodeTargetInfoContentRegion content_region;
  Size coded_size;
};
DecodeTargetGeometry GetDecodeTargetGeometryFromMatrix(
    const std::array<float, 16>& matrix4x4,
    const Size& display_size);

// Returns a Size containing the minimum width and minimum height of |a| and
// |b|. If only one optional contains a value, returns that value. If neither
// contains a value, returns std::nullopt.
std::optional<Size> GetLowestResolution(const std::optional<Size>& a,
                                        const std::optional<Size>& b);

}  // namespace starboard

#endif  // STARBOARD_ANDROID_SHARED_MEDIA_CODEC_VIDEO_DECODER_HELPERS_H_
