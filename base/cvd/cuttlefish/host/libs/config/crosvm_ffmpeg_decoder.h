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

#pragma once

#include "absl/strings/string_view.h"

namespace cuttlefish {

// Checks whether the `crosvm` binary at `crosvm_binary_path` supports
// `--ffmpeg-media-decoder` by invoking `crosvm run --help`.
//
// Returns `true` only when `crosvm run --help` succeeds and lists
// `--ffmpeg-media-decoder`. Returns `false` if the flag is absent or if the
// binary cannot be probed.
bool CrosvmSupportsFfmpegMediaDecoder(absl::string_view crosvm_binary_path);

}  // namespace cuttlefish
