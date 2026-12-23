# 自动路灯控制板外设连接

主控为 STM32F103C8T6（LQFP48），逻辑电源为 3.3 V。下表按 PCB 元件位号整理，接口顺序按原理图针号排列。实物方向请以 1 脚标记为准。

> **PA8 已修复（2026-12-16）。** SW3 按下将 PA8 接地；工程已将 PA8 从 USART1_CK 改为 GPIO_Input（上拉，标签 KEY3），串口仅保留 PA9/PA10 异步模式。修复同步至 .ioc、main.h、gpio.c、usart.c，全量编译通过（FLASH 12.6% / RAM 6.6%）。

## 电源、启动与调试

| 位号 | 连接 | 用途 |
|---|---|---|
| USB1、U2 | Type-C VBUS → TLV75733PDBVR → 3.3 V | USB 供电，D+、D− 接 CH340N |
| U1 | 1 GND · 2 PA14/SWCLK · 3 PA13/SWDIO · 4 3.3 V | CubeMX 选择 SYS → Debug → Serial Wire |
| H2 | 1、2 为 3.3 V，3 经 R3 接 BOOT0，4 经 R4 接 PB2/BOOT1，5、6 为 GND | 断电后短接 **3–5 和 4–6**，从主 Flash 启动，SWD 下载时保持不变 |
| RST1 | NRST 按下接地，R13 为 10 kΩ 上拉 | 低电平复位 |
| X2 | PD0/OSC_IN、PD1/OSC_OUT | 外部 8 MHz 晶振，PLL ×9，系统时钟 72 MHz |

板子由 USB 供电时，调试器与板子共地。U1 的 4 脚可接调试器的目标电压检测输入 VTref，避免与调试器的供电输出并接。

## LED 与拨动开关

| PCB 位号 | MCU 引脚或电源 | 原理图网络 | CubeMX 标签 | 拨动开关 | 并联电阻 |
|---|---|---|---|---|---|
| LED1 | PA11 | LED2 | LED1 | SW5 | R11 ∥ R15 |
| LED2 | 3.3 V | +3V3 | 无，电源指示灯 | 无 | R9 ∥ R17 |
| LED3 | PB9 | LED1 | LED3 | SW6 | R10 ∥ R18 |
| LED4 | PB15 | LED3 | LED4 | SW4 | R12 ∥ R19 |

三路 GPIO 均为推挽输出，初始低电平，高电平点亮。SW4～SW6 的 1–2 脚接通时由 GPIO 控制，2–3 脚接通时 LED 阳极接地，灯熄灭。排查灯号时按 PCB 位号和 CubeMX 标签对应，注意原理图网络名与位号有差异。

每路使用 220 Ω ∥ 100 Ω，标称等效阻值为 68.75 Ω。常亮时用万用表直流电压档跨接该组任一电阻，支路总电流约为 **压降（mV）÷ 68.75 = 电流（mA）**。例如 550 mV 对应 8 mA。R17 只反映电源灯电流，三路 GPIO 需各自测量。

## 按键与光敏电阻

| 位号 | 引脚 | 配置 | 读取方式 |
|---|---|---|---|
| SW1 | PB8 | KEY1，上拉输入 | 按下为 0 |
| SW2 | PA12 | KEY2，上拉输入 | 按下为 0 |
| SW3 | PA8 | KEY3，上拉输入（2026-12-16 已从 USART1_CK 修正） | 按下为 0 |
| R16 | PB1 | ADC1_IN9，ADC 时钟 12 MHz，采样 239.5 周期 | 环境越亮，读数越低 |

光敏分压路径为 3.3 V → R14（10 kΩ）→ PB1 → R16（GL5506）→ GND。

## 串口与 I²C

| 接口 | 连接 | 工程配置 |
|---|---|---|
| U3 / CH340N | PA9/TX → CH340N RXD，PA10/RX ← CH340N TXD | USART1 异步，115200 波特 |
| U5 / I²C1 | 1 GND · 2 3.3 V · 3 PB6/SCL · 4 PB7/SDA | 100 kHz |
| P1 / I²C2 | 1 3.3 V · 2 PB10/SCL · 3 PB11/SDA · 4 GND | 100 kHz，网表中 5、6 也接地 |

**U5 和 P1 的电源脚顺序不同。** 两组总线已有 R5～R8 共四颗 4.7 kΩ 上拉电阻。Type-C 串口由 CH340N 提供，PA11、PA12 保留给 LED1 和 SW2。

## 扩展接口

| 位号 | 按针号从 1 开始排列 |
|---|---|
| U6 | 1 3.3 V · 2 PA7 · 3 GND |
| U7 | 1 3.3 V · 2 PA6 · 3 GND |
| U9 | 1 3.3 V · 2 GND · 3 SW7 的 1 脚 · 4 SW7 的 3 脚 |
| H5 | 1–2 3.3 V · 3–4 GND · 5–7 PC13～PC15 · 8–14 PA0～PA6 |
| H6 | 1–3 GND · 4 PB7 · 5 PB6 · 6 PB5 · 7 PB4 · 8 PB3 · 9 PA15 · 10 PB14 · 11 PB13 · 12 PB12 · 13 PA7 · 14 PB0 |

SW7 的公共端（2 脚）接 PA5，可选择连接 U9 的 3 脚或 4 脚。扩展排针与板载接口共用同一 MCU 引脚时，配置和外部接线需保持一致。

依据为[原理图网表](../hardware/schematic/netlist.enet)、[BOM](../hardware/bom.csv)、工程 `firmware/AUTO_STREETLIGHT_CONTROL.ioc` 和 [HAL 引脚定义](../firmware/Core/Inc/main.h)。以上为设计连接与工程配置，未逐针实测。
