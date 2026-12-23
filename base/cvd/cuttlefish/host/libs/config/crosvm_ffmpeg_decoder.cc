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
#include <utility>

#include "absl/log/log.h"
#include "absl/strings/string_view.h"

#include "cuttlefish/files/file_exists.h"
#include "cuttlefish/process/command.h"
#include "cuttlefish/process/managed_stdio.h"
#include "cuttlefish/process/subprocess_options.h"

namespace cuttlefish {
namespace {

constexpr absl::string_view kFfmpegMediaDecoderFlag = "--ffmpeg-media-decoder";

}  // namespace

bool CrosvmSupportsFfmpegMediaDecoder(absl::string_view crosvm_binary_path) {
  if (crosvm_binary_path.empty() ||
      !FileExists(std::string(crosvm_binary_path))) {
    LOG(WARNING) << "crosvm binary '" << crosvm_binary_path
                 << "' does not exist; assuming --ffmpeg-media-decoder is "
                    "unsupported";
    return false;
  }

  Command command{std::string(crosvm_binary_path)};
  command.AddParameter("run");
  command.AddParameter("--help");

  std::string stdout_str;
  std::string stderr_str;
  const int exit_code =
      RunWithManagedStdio(std::move(command), nullptr, &stdout_str, &stderr_str,
                          SubprocessOptions().Verbose(false));
  if (exit_code != 0) {
    LOG(WARNING) << "Failed to probe '" << crosvm_binary_path
                 << " run --help' (exit_code=" << exit_code
                 << "): " << stderr_str;
    return false;
  }

  return stdout_str.find(kFfmpegMediaDecoderFlag) != std::string::npos;
}

}  // namespace cuttlefish
