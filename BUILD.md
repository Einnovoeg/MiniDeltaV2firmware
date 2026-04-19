# Build Guide

## Recommended Path

1. Install `python3`
2. Install PlatformIO Core `6.x`
3. From the project root, run:

```bash
./scripts/setup_platformio.sh
./scripts/build.sh
```

That flow links the bundled STM32 Maple framework into the active PlatformIO packages directory and builds `stm32_ret6`.

## Manual Build

If you prefer to run PlatformIO directly:

```bash
export PLATFORMIO_CORE_DIR="/Volumes/Mac Stick/Library/.platformio"
export PLATFORMIO_GLOBALLIB_DIR="/Volumes/Mac Stick/Library/Arduino15"
./scripts/setup_platformio.sh
pio run -e stm32_ret6
```

If the external-drive paths are not present, the scripts fall back to:

```bash
export PLATFORMIO_CORE_DIR="$HOME/.platformio"
export PLATFORMIO_GLOBALLIB_DIR="$HOME/Library/Arduino15"
```

## Output Files

- Build directory: `.pio/build/stm32_ret6/`
- Raw binary: `.pio/build/stm32_ret6/firmware.bin`
- Packaged release binary: `Release/V1.0/MiniDeltaV2_V1.0_Community_Release.bin`

## Flashing

Use `buildroot/upload/WEEDOIAP.exe` on Windows with the release `.bin` file. Install the bundled CH341 driver first if the printer does not enumerate correctly.

## Verification Used For Release 1.0

The current tree was verified with:

```bash
pio run -e stm32_ret6
```

Successful build result:

- RAM: `22704 / 65536 bytes`
- Flash: `200012 / 524288 bytes`

## Troubleshooting

- If PlatformIO reports that `framework-arduinoststm32-maple@99.99.99` cannot be found, rerun `./scripts/setup_platformio.sh`.
- If `python` is missing, use `python3`. The project has already been updated to call `python3` internally.
- If a different `framework-arduinoststm32-maple` package already exists in PlatformIO and is not the bundled version, back it up or replace it with the symlink created by the setup script.
