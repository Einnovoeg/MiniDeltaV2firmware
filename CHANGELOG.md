# Changelog

All notable changes to this project are documented in this file.

## [1.0] - 2026-04-18

- Fixed modern PlatformIO build compatibility by switching the STM32F1 flag generator to `python3`.
- Fixed the custom `WEEDOR83.py` linker hook so it no longer mutates `CPPDEFINES` while iterating.
- Updated `platformio.ini` to use `build_src_filter`, which is the supported PlatformIO key.
- Disabled the nonexistent chamber thermistor path that was incorrectly mapped to the heated-bed ADC pin.
- Restored the `M0` / `M1` pause handler, which had been compiled out even though the command dispatcher still called it.
- Hardened WTGL code by replacing unbounded string formatting with bounded variants and cleaning up serial handling.
- Simplified the WTGL power-loss resume screen so it validates recovery data and hands recovery back to Marlin's `M1000` implementation.
- Cleared stale in-memory recovery state before reloads and reapplied the saved delta `zoffset` during resume.
- Removed stale local release artifacts and standardized the packaged community release as `1.0`.
- Trimmed unused STM32 Maple framework baggage, including STM32F4 support and legacy uploader payloads that were not required for the F103RE PlatformIO build.
- Added reproducible setup/build scripts, dependency notes, third-party notices, release documentation, and Git hygiene for local-only agent/session files.
