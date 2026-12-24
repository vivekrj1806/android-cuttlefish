#!/usr/bin/env bash
# Copyright (C) 2026 The Android Open Source Project
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#      http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

set -euo pipefail

if [[ $# -ne 1 ]]; then
  echo "Usage: $0 <cuttlefish-common-dir>" >&2
  exit 1
fi

PKG="$(readlink -f "$1")"
CROSVM="${PKG}/bin/crosvm"
LIB64="${PKG}/lib64"

if [[ ! -x "${CROSVM}" ]]; then
  echo "ERROR: crosvm binary not found or not executable: ${CROSVM}" >&2
  exit 1
fi

if [[ ! -s "${PKG}/usr/share/doc/ffmpeg/COPYING.LGPLv2.1" ]]; then
  echo "ERROR: missing bundled FFmpeg license: ${PKG}/usr/share/doc/ffmpeg/COPYING.LGPLv2.1" >&2
  exit 1
fi

check_lib_resolution() {
  local binary="$1"
  local lib="$2"
  local expected
  expected="$(readlink -f "${LIB64}/${lib}")"
  if [[ ! -f "${expected}" ]]; then
    echo "ERROR: expected bundled library not found: ${LIB64}/${lib}" >&2
    exit 1
  fi
  local ldd_line
  ldd_line="$(env -u LD_LIBRARY_PATH ldd "${binary}" | awk -v l="${lib}" '$1 == l { print $3 }')"
  if [[ -z "${ldd_line}" ]]; then
    echo "ERROR: ${binary} does not link against ${lib}" >&2
    exit 1
  fi
  local resolved
  resolved="$(readlink -f "${ldd_line}")"
  if [[ "${resolved}" != "${expected}" ]]; then
    echo "ERROR: ${binary} resolved ${lib} to ${resolved}, expected ${expected}" >&2
    exit 1
  fi
}

for lib in libavcodec.so libavutil.so libswscale.so; do
  check_lib_resolution "${CROSVM}" "${lib}"
done

check_lib_resolution "${LIB64}/libavcodec.so" "libavutil.so"
check_lib_resolution "${LIB64}/libswscale.so" "libavutil.so"
