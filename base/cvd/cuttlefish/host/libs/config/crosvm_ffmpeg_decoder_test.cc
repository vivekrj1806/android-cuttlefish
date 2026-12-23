//
// Copyright (C) 2026 The Android Open Source Project
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//      http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

#include "cuttlefish/host/libs/config/crosvm_ffmpeg_decoder.h"

#include <string>

#include "absl/strings/str_cat.h"
#include "absl/strings/string_view.h"
#include "android-base/file.h"
#include "gtest/gtest.h"

#include "cuttlefish/files/write_new_file.h"
#include "cuttlefish/result/assert.h"
#include "cuttlefish/result/expect.h"
#include "cuttlefish/result/result_type.h"

namespace cuttlefish {
namespace {

Result<std::string> WriteExecutable(absl::string_view dir,
                                    absl::string_view name,
                                    absl::string_view contents) {
  std::string path = absl::StrCat(dir, "/", name);
  CF_EXPECT(WriteNewFile(path, contents, 0755));
  return path;
}

TEST(CrosvmFfmpegDecoderTest, DetectsFlagFromRunHelp) {
  const TemporaryDir temp_dir;

  const std::string with_flag = CF_ASSERT(
      WriteExecutable(temp_dir.path, "crosvm_with_flag", R"sh(#!/bin/sh
[ "$1" = "run" ] && [ "$2" = "--help" ] || exit 2
cat <<'HELP'
Options:
  --ffmpeg-media-decoder
                    enable the virtio-media FFmpeg video decoder device.
  --simple-media-device
                    enable the simple virtio-media device.
HELP
)sh"));

  const std::string without_flag = CF_ASSERT(
      WriteExecutable(temp_dir.path, "crosvm_without_flag", R"sh(#!/bin/sh
[ "$1" = "run" ] && [ "$2" = "--help" ] || exit 2
cat <<'HELP'
Options:
  --simple-media-device
                    enable the simple virtio-media device.
HELP
)sh"));

  EXPECT_TRUE(CrosvmSupportsFfmpegMediaDecoder(with_flag));
  EXPECT_FALSE(CrosvmSupportsFfmpegMediaDecoder(without_flag));
}

TEST(CrosvmFfmpegDecoderTest, ReturnsFalseOnProbeFailure) {
  const TemporaryDir temp_dir;

  const std::string failing =
      CF_ASSERT(WriteExecutable(temp_dir.path, "crosvm_failing", R"sh(#!/bin/sh
echo "Unrecognized argument" >&2
exit 1
)sh"));

  EXPECT_FALSE(CrosvmSupportsFfmpegMediaDecoder(failing));
  EXPECT_FALSE(CrosvmSupportsFfmpegMediaDecoder(
      absl::StrCat(temp_dir.path, "/missing")));
  EXPECT_FALSE(CrosvmSupportsFfmpegMediaDecoder(""));
}

}  // namespace
}  // namespace cuttlefish
