#!/usr/bin/env bash
set -euo pipefail

repo_root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
framework_source="${repo_root}/buildroot/lib/framework-arduinoststm32-maple@99.99.99"

default_core_dir="${HOME}/.platformio"
if [[ -d "/Volumes/Mac Stick/Library/.platformio" ]]; then
  default_core_dir="/Volumes/Mac Stick/Library/.platformio"
fi

platformio_core_dir="${PLATFORMIO_CORE_DIR:-${default_core_dir}}"
packages_dir="${platformio_core_dir}/packages"
framework_target="${packages_dir}/framework-arduinoststm32-maple"

mkdir -p "${packages_dir}"

if [[ -L "${framework_target}" ]]; then
  current_target="$(readlink "${framework_target}")"
  if [[ "${current_target}" == "${framework_source}" ]]; then
    echo "PlatformIO framework symlink already configured."
    exit 0
  fi
  rm -f "${framework_target}"
fi

if [[ -e "${framework_target}" ]]; then
  echo "Refusing to replace existing ${framework_target} because it is not a symlink."
  echo "Move it aside manually if you want to use the bundled framework package."
  exit 1
fi

ln -s "${framework_source}" "${framework_target}"
echo "Linked bundled framework into ${framework_target}"
