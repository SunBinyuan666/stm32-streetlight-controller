# Third-party notices

This repository contains code from the following upstream projects. Each directory keeps its own license file; this page records the upstream source, version and modifications.

## STM32F1xx HAL Driver

- Location: `firmware/Drivers/STM32F1xx_HAL_Driver/`
- Upstream: STMicroelectronics, STM32CubeF1, distributed with STM32CubeMX-generated projects
- License: BSD-3-Clause (see `firmware/Drivers/STM32F1xx_HAL_Driver/LICENSE.txt`)
- Modifications: none to driver sources; only the subset needed by `AUTO_STREETLIGHT_CONTROL.ioc` is present

## CMSIS

- Location: `firmware/Drivers/CMSIS/`
- Upstream: Arm Ltd. / STMicroelectronics, CMSIS 5 (core headers) and STM32F1 CMSIS device pack
- License: Apache-2.0 (core, `firmware/Drivers/CMSIS/LICENSE.txt`) and ST BSD-3-Clause (device files, `firmware/Drivers/CMSIS/Device/ST/STM32F1xx/LICENSE.txt`)
- Modifications: trimmed to `Include/`, `Core/`, `Device/ST/STM32F1xx/` (startup file `startup_stm32f103xb.s` kept). The unreferenced `DSP/`, `NN/`, `Lib/`, `RTX/`, `Core_A/`, `docs/` trees were removed.

## Lumen

- Location: `firmware/Middlewares/lumen/`
- Upstream: https://github.com/Xulijun180/LUMEN (OLED UI framework in C)
- License: GNU Affero General Public License v3.0 (see `firmware/Middlewares/lumen/LICENSE`)
- Modifications: application port (`firmware/Core/Src/lumen_port.c`) added; fonts trimmed to a subset (see below)
- Note: the firmware statically links Lumen. The whole firmware is therefore distributed under AGPL-3.0-or-later (see `LICENSE`).

## u8g2

- Location: `firmware/Middlewares/lumen/third_party/u8g2/`
- Upstream: https://github.com/olikraus/u8g2
- License: BSD-2-Clause (see the license note in the upstream repository; u8g2 is used for text rendering only)
- Modifications: only the `csrc` files needed by Lumen are included

## Fonts (u8g2 font subsets)

- Location: `firmware/Middlewares/lumen/fonts/u8g2_fonts_subset.c`
- Upstream: font subsets (4x6, 5x7, HaxrCorp 4089, Logisoso 16) generated from the u8g2 font collection
- License: the u8g2 font collection is distributed with u8g2 under its repository license; font data itself originates from public font projects (see https://github.com/olikraus/u8g2/wiki/fntgrpunifont and the u8g2 `tools/font/build` scripts for provenance)
- Modifications: subset extraction only

## Hardware and documentation

- Schematic, PCB design, BOM, wiring and operation documents: Copyright (c) 2026 Binyuan Sun, shared under CC BY 4.0
