# MiniDeltaV2 Community Firmware 1.0

Release date: `2026-04-18`

## Summary

This is the first cleaned community release of the Mini Delta V2 firmware repository. It rebuilds the project on a current PlatformIO toolchain, removes one unsafe temperature configuration, restores the standard `M0` / `M1` pause path, and repairs the WTGL power-loss resume flow so it validates saved recovery data and hands recovery back to Marlin's native `M1000` implementation.

## Included Artifact

- `MiniDeltaV2_V1.0_Community_Release.bin`
- SHA-256: `8b8a7e6d6f169fde699180fa84a9a3dab8df58a39e87c0bab1c937b446907d37`

## Key Changes

- Fixed PlatformIO build breakage caused by stale package assumptions and Python 2 era tooling.
- Fixed the custom WEEDO linker helper script for current SCons and Python behavior.
- Disabled the invalid chamber thermistor configuration that mirrored the bed sensor input.
- Restored the standard `M0` / `M1` pause implementation.
- Replaced unbounded WTGL formatting calls with bounded variants to reduce avoidable buffer risk in custom code.
- Simplified the WTGL resume screen so it validates recovery data and reuses Marlin's core recovery path.
- Cleared stale in-memory recovery state before reloads and reapplied the saved delta `zoffset` during resume.
- Removed stale packaged release artifacts and standardized the repository on a single `1.0` release.
- Trimmed unused STM32 Maple framework baggage so the published repository only keeps the F103RE build-essential subset.

## Verification

Verified by successful local builds:

```bash
pio run -e stm32_ret6
./scripts/build.sh
```

Result:

- RAM: `22704 / 65536 bytes`
- Flash: `200012 / 524288 bytes`

## What Still Needs Work

- Real-printer validation of homing, probing, heater control, SD printing, and touchscreen navigation.
- Real-printer validation of power-loss recovery after an actual interrupted print.
- A native macOS or Linux flashing workflow.
- Better documentation of the WTGL touchscreen protocol and screen addresses.

If you test this on real hardware and find a bug, please help fix it. File an issue, capture logs, or send a patch so the firmware gets better for the next Mini Delta V2 owner.

## Support

- Community source: [Einnovoeg/MiniDeltaV2firmware](https://github.com/Einnovoeg/MiniDeltaV2firmware)
- Original upstream: [weedo3d/MiniDeltaV2firmware](https://github.com/weedo3d/MiniDeltaV2firmware)
- Buy Me a Coffee: [buymeacoffee.com/einnovoeg](https://buymeacoffee.com/einnovoeg)
