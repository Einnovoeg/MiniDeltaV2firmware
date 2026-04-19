# MiniDeltaV2 Community Firmware

Custom community firmware for the Monoprice Mini Delta V2 / WEEDO R83B platform, built from a Marlin 2.0.5-era fork and the bundled STM32 Maple core.

Release `1.0` is the first cleaned and rebuilt community refresh of this repository. It restores a modern PlatformIO build, removes an invalid chamber-thermistor configuration, restores the compiled `M0` / `M1` pause handler, and routes the WTGL power-loss resume screen back through Marlin's native `M1000` recovery path instead of a divergent vendor-only sequence.

## What This Firmware Does

- Drives the Mini Delta V2 motion system, heaters, SD printing, and WTGL touchscreen UI.
- Preserves the vendor-specific WEEDO R83B board support and touchscreen protocol used by this printer.
- Ships with a reproducible PlatformIO build path and a packaged community release binary.

## Quick Start

1. Run `./scripts/setup_platformio.sh`
2. Run `./scripts/build.sh`
3. Flash [Release/V1.0/MiniDeltaV2_V1.0_Community_Release.bin](/Volumes/Mac Stick/Projects/MiniDeltaV2firmware/Release/V1.0/MiniDeltaV2_V1.0_Community_Release.bin)

The helper scripts prefer the external-drive paths used in this workspace:

- PlatformIO core: `/Volumes/Mac Stick/Library/.platformio`
- Arduino libraries: `/Volumes/Mac Stick/Library/Arduino15`

They fall back to standard user locations when those paths do not exist.

## Build Requirements

- `python3`
- PlatformIO Core `6.x`
- PlatformIO `ststm32` platform
- The bundled `framework-arduinoststm32-maple@99.99.99` package in this repository

The bundled Maple framework has been trimmed to the STM32F1 build-essential files used by this project. Unused STM32F4 support, legacy driver bundles, and platform-specific uploader payloads were removed from the repo to keep publication size under control.

Detailed build instructions live in [BUILD.md](/Volumes/Mac Stick/Projects/MiniDeltaV2firmware/BUILD.md). Dependency details live in [DEPENDENCIES.md](/Volumes/Mac Stick/Projects/MiniDeltaV2firmware/DEPENDENCIES.md).

## Flashing

The packaged community firmware binary is intended for the vendor updater:

- Windows updater: `buildroot/upload/WEEDOIAP.exe`
- USB serial driver package: `buildroot/driver/CH341SER.ZIP`

Use the `.bin` release artifact, select the printer COM port, and wait for the printer to reboot after flashing.

This tree still does not generate the vendor `.wfm` update format, so TF-card firmware flashing from the stock menu is not available here.

## What Still Needs Work

- Real-printer validation is still required for homing, probing, heater control, SD printing, and touchscreen navigation.
- Power-loss recovery now uses Marlin's core `M1000` flow again, but it still needs on-hardware verification on an actual Mini Delta V2.
- There is still no native macOS or Linux flashing utility in this repository.
- The WTGL touchscreen code is vendor-specific and under-documented, so future maintenance will still be slower than a clean upstream Marlin port.

If you use this repository and find a bug, please help fix it. Open an issue, share logs, test on real hardware, or send a patch so the next user does not hit the same problem.

## Current Release

- Release notes: [Release/V1.0/RELEASE_NOTES.md](/Volumes/Mac Stick/Projects/MiniDeltaV2firmware/Release/V1.0/RELEASE_NOTES.md)
- Changelog: [CHANGELOG.md](/Volumes/Mac Stick/Projects/MiniDeltaV2firmware/CHANGELOG.md)
- Third-party notices: [THIRD_PARTY_NOTICES.md](/Volumes/Mac Stick/Projects/MiniDeltaV2firmware/THIRD_PARTY_NOTICES.md)

## Safety Notes

- This firmware has been verified to compile successfully, but it has not been fully validated on physical hardware in this workspace.
- Re-check homing, endstops, bed leveling, heater behavior, and SD printing before relying on it for unattended prints.
- If EEPROM contains old settings, run `M502` followed by `M500` after flashing to reinitialize from the updated defaults.

## License

This repository remains licensed under `GPL-3.0-or-later`, which is the correct license for a Marlin-derived firmware distribution. See [LICENSE](/Volumes/Mac Stick/Projects/MiniDeltaV2firmware/LICENSE) and [THIRD_PARTY_NOTICES.md](/Volumes/Mac Stick/Projects/MiniDeltaV2firmware/THIRD_PARTY_NOTICES.md).

License-required attribution in bundled third-party sources has been intentionally preserved.

## Support

- Community repository: [Einnovoeg/MiniDeltaV2firmware](https://github.com/Einnovoeg/MiniDeltaV2firmware)
- Original upstream: [weedo3d/MiniDeltaV2firmware](https://github.com/weedo3d/MiniDeltaV2firmware)
- Buy Me a Coffee: [buymeacoffee.com/einnovoeg](https://buymeacoffee.com/einnovoeg)
