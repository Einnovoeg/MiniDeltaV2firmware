#!/usr/bin/env bash
set -euo pipefail

repo_root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"

default_core_dir="${HOME}/.platformio"
if [[ -d "/Volumes/Mac Stick/Library/.platformio" ]]; then
  default_core_dir="/Volumes/Mac Stick/Library/.platformio"
fi

default_arduino_dir="${HOME}/Library/Arduino15"
if [[ -d "/Volumes/Mac Stick/Library/Arduino15" ]]; then
  default_arduino_dir="/Volumes/Mac Stick/Library/Arduino15"
fi

export PLATFORMIO_CORE_DIR="${PLATFORMIO_CORE_DIR:-${default_core_dir}}"
export PLATFORMIO_GLOBALLIB_DIR="${PLATFORMIO_GLOBALLIB_DIR:-${default_arduino_dir}}"

"${repo_root}/scripts/setup_platformio.sh"

cd "${repo_root}"
exec pio run -e stm32_ret6
