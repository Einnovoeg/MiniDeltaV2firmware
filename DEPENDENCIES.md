# Dependencies

## Required Host Tooling

- `python3`
- PlatformIO Core `6.x`
- PlatformIO `ststm32` platform
- GNU Arm Embedded toolchain `7.2.1` series
- Standard shell tools: `bash`, `ln`, `mkdir`, `shasum`

## Bundled In This Repository

- Marlin-based firmware source under `Marlin/`
- STM32 Maple framework package under `buildroot/lib/framework-arduinoststm32-maple@99.99.99`
- WEEDO linker script and PlatformIO helper script under `buildroot/share/PlatformIO/`
- Windows flashing utility under `buildroot/upload/WEEDOIAP.exe`
- CH341 USB serial driver archive under `buildroot/driver/CH341SER.ZIP`

The bundled Maple framework has been trimmed to the STM32F1 files required for this printer's PlatformIO build. Removed vendor upload-tool payloads and STM32F4 support are not required for compiling `stm32_ret6`.

## Runtime / Hardware Dependencies

- Monoprice Mini Delta V2 / WEEDO R83B hardware
- USB connection for flashing with WEEDOIAP
- microSD card for SD printing and power-loss recovery state

## One-Time Setup Command

```bash
./scripts/setup_platformio.sh
```

## Build Command

```bash
./scripts/build.sh
```
