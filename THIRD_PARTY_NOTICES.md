# Third-Party Notices

This project is a derivative firmware distribution and must preserve upstream attribution and license terms.

## Primary Upstream Components

- Marlin Firmware
  Source: [MarlinFirmware/Marlin](https://github.com/MarlinFirmware/Marlin)
  License: `GPL-3.0-or-later`
  Notes: This repository contains a customized Marlin-based firmware tree under `Marlin/`.

- Arduino STM32 Maple Core
  Source: [rogerclarkmelbourne/Arduino_STM32](https://github.com/rogerclarkmelbourne/Arduino_STM32)
  Bundled path: `buildroot/lib/framework-arduinoststm32-maple@99.99.99`
  Notes: The bundled framework contains multiple subcomponents with their own notices. See the bundled `LICENSE` and component-specific license files inside that directory.

- USBComposite for STM32F1
  Bundled path: `buildroot/lib/framework-arduinoststm32-maple@99.99.99/STM32F1/libraries/USBComposite`
  License: ISC / MIT notices included in the bundled `LICENSE`
  Original credited authors include Peter Barrett, LeafLabs LLC, Joe Ferner, Perry Hung, Magnus Lundin, Donald Delmar Davis, Suspect Devices, and Tymm Twillman.

## Compliance Notes

- The repository root keeps the full GPLv3 text in [LICENSE](/Volumes/Mac Stick/Projects/MiniDeltaV2firmware/LICENSE).
- License-required attribution embedded in third-party source files has not been removed.
- Personal contact details that appear inside vendored third-party code are retained only where they are part of upstream copyright or license notices.

## Local Modifications

The `1.0` community refresh adds build-system compatibility fixes, Mini Delta V2 configuration corrections, safer WTGL string handling, a repaired power-loss recovery path, and new documentation/release files. These local modifications remain distributed under `GPL-3.0-or-later` as required by the Marlin codebase.
