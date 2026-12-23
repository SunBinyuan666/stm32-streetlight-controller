# STM32 Automatic Streetlight Controller

[English](README.md) | [简体中文](README.zh-CN.md)

> **⚠ Note on the 3D preview image**: some capacitor footprints in the 3D render (`hardware/pcb/Group5_Assignment.png`) are incorrect. Refer to the schematic and [hardware/bom.csv](hardware/bom.csv) for the actual packages before using the PCB files.

An STM32F103C8T6 board that turns three streetlight LED channels on and off from a light sensor, with an OLED menu for thresholds and manual override. Course project for EEE222 (Xiamen University Malaysia), designed, laid out and programmed by [Binyuan Sun](https://github.com/SunBinyuan666).

![PCB render](hardware/pcb/Group5_Assignment.png)

## Demo video

A side-by-side demo (PCB animation vs. real board), also on [YouTube](https://youtu.be/bjD9WF3NUTg). The raw file is in [`docs/video/pcb-demo-side-by-side-en.mp4`](docs/video/pcb-demo-side-by-side-en.mp4).

## Hardware gallery

| Top layer | Bottom layer |
|---|---|
| ![PCB top](hardware/pcb/top.png) | ![PCB bottom](hardware/pcb/bottom.png) |

**Schematic** (1: basic peripherals, 2: MCU expansion port):

| Basic peripherals | MCU expansion port |
|---|---|
| ![Schematic 1](hardware/schematic/schematic-1-basic-peripherals.png) | ![Schematic 2](hardware/schematic/schematic-2-mcu-expansion-port.png) |

**STM32CubeMX pin configuration**:

![Pinout](docs/images/pinout-cubemx.png)

## What it does

- **Automatic mode**: the PB1 pin reads a photovoltaic/light-resistor divider through ADC. The reading is low-pass filtered (new sample weight 1/4, sample interval ≥ 50 ms) and converted to a "Darkness" percentage shown on the OLED. Crossing the threshold switches all three lamps on or off, with ±5 percentage points of hysteresis and a 500 ms confirmation time, so a passing cloud or a headlight does not flicker the lamps.
- **Manual mode**: each lamp channel can be toggled individually from the menu; touching any lamp switch enters manual mode.
- **OLED UI**: 128×64 SSD1315 on I²C1, three-key navigation, threshold adjustment in 5-point steps (5%–95%), display brightness/invert/sleep settings. The UI runs on [Lumen](https://github.com/Xulijun180/LUMEN), a spring-animated C UI framework (AGPL-3.0).
- Settings live in RAM only; a reset returns to Auto with the 50% default threshold.

## Repository layout

```
firmware/            Firmware source (STM32CubeMX project + CMake + Ninja)
docs/wiring.md       Pin assignments and peripheral wiring
docs/operation.md    Bring-up, calibration and build instructions
hardware/schematic/  Schematic exports + netlist
hardware/bom.csv     Bill of materials (LCSC part numbers)
hardware/pcb/        PCB renders (top/bottom/3D)
docs/video/          Demo video
tools/oled-replay/   Windows replay tool: renders OLED frames from a
                     JSON scenario by compiling the real UI code for x64
```

## Building the firmware

Requirements: CMake ≥ 3.22, Ninja, Arm GNU toolchain (`arm-none-eabi-gcc`), STM32CubeMX-generated HAL sources are already vendored in `firmware/Drivers/`.

```sh
cd firmware
cmake --preset Release
cmake --build --preset Release
```

Output: `firmware/build/Release/AUTO_STREETLIGHT_CONTROL.hex` (flash at `0x08000000`). Resource usage at V1.5: 40,900 B flash, 5,648 B RAM (linker report).

## Hardware

| Block | Part |
|---|---|
| MCU | STM32F103C8T6 (LQFP48), HSE 8 MHz crystal |
| Light sensor | Photocell divider on PB1 (ADC), R16 |
| Lamps | LED1 = PA11, LED3 = PB9, LED4 (menu "Lamp2") — high side on |
| OLED | SSD1315 128×64, I²C1 on PB6/PB7, 4.7 kΩ pull-ups |
| Keys | KEY1/KEY2/KEY3 on GPIO |
| USB-serial | CH340N on USART1 (PA9/PA10), Type-C |

Full pin table: [docs/wiring.md](docs/wiring.md) · Schematic: [hardware/schematic/](hardware/schematic/) · BOM: [hardware/bom.csv](hardware/bom.csv)

## Operation summary

1. Switch SW4–SW6 to the 1–2 position, power on; all lamps start off in Auto mode.
2. On the main page select **Darkness**: cover the sensor and the percentage should rise; shine light on it and it should fall. `ERR` means no valid ADC conversion.
3. Record stable readings in bright and dark conditions, set **Dark limit** near the midpoint.
4. Auto mode then turns all lamps on above threshold +5 points and off below threshold −5 points, each state held at least 500 ms.
5. **Mode** toggles Auto/Manual; each Lamp entry toggles its channel.

Details and calibration notes: [docs/operation.md](docs/operation.md).

## OLED replay tool

`tools/oled-replay/` compiles the actual `app_light.c` + `app_settings.c` + Lumen + u8g2 for Windows x64 into a DLL, then replays key presses and ADC traces into PNG frames and a state CSV — the same code path as the device, without hardware. See [tools/oled-replay/README.md](tools/oled-replay/README.md). Example output frame:

![OLED menu preview](docs/images/oled-menu-preview.png)

## License

- Firmware (`firmware/`, `tools/oled-replay/`): **AGPL-3.0-or-later** — required because it statically links Lumen. See [LICENSE](LICENSE).
- Hardware designs and documentation (`hardware/`, `docs/`): **CC BY 4.0**.
- Bundled third-party code (ST HAL, CMSIS, Lumen, u8g2, fonts) keeps its own license; see [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

## Acknowledgements

- [Lumen UI framework](https://github.com/Xulijun180/LUMEN) by Xulijun180
- [u8g2](https://github.com/olikraus/u8g2) by olikraus
- STMicroelectronics STM32CubeF1 HAL/CMSIS
- The logo comes from the [xmum-beamer-template](https://github.com/zeyu10/xmum-beamer-template) by my awesome roommate [zeyu10](https://github.com/zeyu10)
