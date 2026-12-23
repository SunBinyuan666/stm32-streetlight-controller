# STM32 自动路灯控制器

[English](README.md) | [简体中文](README.zh-CN.md)

> **⚠ 3D 预览图注意**：3D 渲染图（`hardware/pcb/Group5_Assignment.png`）中部分电容的封装画错了。使用 PCB 文件前请以原理图和 [hardware/bom.csv](hardware/bom.csv) 中的实际封装为准。

一块基于 STM32F103C8T6 的路灯控制板：通过光敏分压检测环境亮度，自动开关三路灯通道，并带 OLED 菜单可调阈值、手动控制。厦门大学马来西亚分校 EEE222 课程作业，由 [孙彬源](https://github.com/SunBinyuan666) 独立完成原理图、PCB 与固件。

![PCB 渲染图](hardware/pcb/Group5_Assignment.png)

## 演示视频

并排对照演示（PCB 动画 vs 实物板），[YouTube 链接](https://youtu.be/bjD9WF3NUTg)。原始文件在 [`docs/video/pcb-demo-side-by-side-en.mp4`](docs/video/pcb-demo-side-by-side-en.mp4)。

## 硬件图库

| 顶层 | 底层 |
|---|---|
| ![PCB 顶层](hardware/pcb/top.png) | ![PCB 底层](hardware/pcb/bottom.png) |

**原理图**（1：基础外设，2：MCU 扩展接口）：

| 基础外设 | MCU 扩展接口 |
|---|---|
| ![原理图 1](hardware/schematic/schematic-1-basic-peripherals.png) | ![原理图 2](hardware/schematic/schematic-2-mcu-expansion-port.png) |

**STM32CubeMX 引脚配置**：

![引脚图](docs/images/pinout-cubemx.png)

## 功能说明

- **自动模式**：PB1 经 ADC 读取光敏分压。读数经低通滤波（新样本权重 1/4，采样间隔 ≥ 50 ms）后换算成 OLED 上显示的"暗度"百分比。越过阈值即开关三路灯，带 ±5 个百分点迟滞和 500 ms 确认时间，飘云或车灯扫过不会让灯闪烁。
- **手动模式**：菜单里可单独开关每一路灯；碰任意路灯开关即进入手动模式。
- **OLED 界面**：128×64 SSD1315，I²C1，三键导航，阈值 5 个百分点步进（5%–95%），屏幕亮度/反显/息屏设置。UI 运行在 [Lumen](https://github.com/Xulijun180/LUMEN)（弹簧动画 C 语言界面框架，AGPL-3.0）上。
- 设置只存 RAM，复位后回到自动模式和 50% 默认阈值。

## 仓库结构

```
firmware/            固件源码（STM32CubeMX 工程 + CMake + Ninja）
docs/wiring.md       引脚分配与外设接线
docs/operation.md    上板、标定与构建说明
hardware/schematic/  原理图导出 + 网表
hardware/bom.csv     物料表（含立创商城料号）
hardware/pcb/        PCB 渲染图（顶层/底层/3D）
docs/video/          演示视频
tools/oled-replay/   Windows 回放工具：把真实 UI 代码编成 x64 DLL，
                     按 JSON 场景回放按键与 ADC 序列生成屏幕帧
```

## 构建固件

依赖：CMake ≥ 3.22、Ninja、Arm GNU 工具链（`arm-none-eabi-gcc`）。STM32Cube HAL 源码已随仓库附带在 `firmware/Drivers/`。

```sh
cd firmware
cmake --preset Release
cmake --build --preset Release
```

产物：`firmware/build/Release/AUTO_STREETLIGHT_CONTROL.hex`（烧录地址 `0x08000000`）。V1.5 资源占用：Flash 40,900 B，RAM 5,648 B（链接器报告）。

## 硬件构成

| 模块 | 器件 |
|---|---|
| 主控 | STM32F103C8T6（LQFP48），HSE 8 MHz 晶振 |
| 光敏 | 光敏分压接 PB1（ADC），R16 |
| 路灯 | LED1 = PA11，LED3 = PB9，LED4（菜单"Lamp2"）——高电平点亮 |
| OLED | SSD1315 128×64，I²C1 接 PB6/PB7，4.7 kΩ 上拉 |
| 按键 | KEY1/KEY2/KEY3 接 GPIO |
| 串口 | CH340N 接 USART1（PA9/PA10），Type-C |

完整引脚表：[docs/wiring.md](docs/wiring.md) · 原理图：[hardware/schematic/](hardware/schematic/) · 物料表：[hardware/bom.csv](hardware/bom.csv)

## 操作摘要

1. SW4–SW6 拨到 1–2 接通，上电；三路灯初始灭，自动模式。
2. 主页选 **Darkness**：遮住传感器百分比应上升，照亮应下降。`ERR` 表示当前无有效 ADC 转换。
3. 分别记录明、暗两种条件的稳定读数，把 **Dark limit** 设在两者中点附近。
4. 自动模式达到阈值 +5 个百分点时全开，降到阈值 −5 个百分点时全关，每个状态至少保持 500 ms。
5. **Mode** 切换自动/手动；每个 Lamp 项开关对应通道。

细节与标定说明：[docs/operation.md](docs/operation.md)。

## OLED 回放工具

`tools/oled-replay/` 把真实的 `app_light.c` + `app_settings.c` + Lumen + u8g2 编译成 Windows x64 DLL，再按 JSON 场景回放按键与 ADC 序列，输出 PNG 帧和状态 CSV——与板上同一代码路径，无需硬件。见 [tools/oled-replay/README.md](tools/oled-replay/README.md)。输出帧示例：

![OLED 菜单预览](docs/images/oled-menu-preview.png)

## 许可

- 固件（`firmware/`、`tools/oled-replay/`）：**AGPL-3.0-or-later**——因为静态链接了 Lumen，必须如此。见 [LICENSE](LICENSE)。
- 硬件设计与文档（`hardware/`、`docs/`）：**CC BY 4.0**。
- 随仓库附带的第三方代码（ST HAL、CMSIS、Lumen、u8g2、字体）保留各自许可，见 [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md)。

## 致谢

- [Lumen UI 框架](https://github.com/Xulijun180/LUMEN)，作者 Xulijun180
- [u8g2](https://github.com/olikraus/u8g2)，作者 olikraus
- STMicroelectronics STM32CubeF1 HAL/CMSIS
- Logo 来自无敌室友崔神的 [xmum-beamer-template](https://github.com/zeyu10/xmum-beamer-template)，作者 [zeyu10](https://github.com/zeyu10)
