/***********************************************************************************
 * @file      lumen_port.c
 * @author    Sunbinyuan（EEE2409036@xmu.edu.my）
 * @version   V1.3.0
 * @date      2026-12-16
 * @brief     Lumen UI 移植层: SSD1315 I2C1 阻塞刷屏 + KEY1-3 三键布局
 *
 * @history   V1.3.0 首版: 参照上游 C532 例程移植, 阻塞传输版       ---2026-12-16
 *
 * @note      按键映射(低电平有效, 3键布局 LM_LAYOUT_3KEY):
 *            KEY1(PB8)=DOWN  KEY2(PA12)=UP  KEY3(PA8)=ENTER
 *            ENTER 短按=OK, 0.4~1.2s 松开=BACK, 长按1.2s=回主页/息屏
 **********************************************************************************/
#include "lumen_port.h"

#include <stdio.h>
#include <string.h>

#include "app_light.h"
#include "app_settings.h"
#include "i2c.h"
#include "lm_fonts.h"
#include "lm_ui.h"
#include "u8x8.h"

/* OLED 8 位写地址(7 位 0x3C) */
#define OLED_I2C_ADDR8          (0x78U)
/* 单次 I2C 传输超时(ms): 页传输 130 字节约 11.7ms, 取 30ms 上限 */
#define OLED_I2C_TIMEOUT_MS     (30U)
/* 帧周期上限(ms): 静止时框架不发页, 此值只限动画帧率 */
#define LUMEN_FRAME_MS          (16U)

/* u8x8 面板驱动实例(init/contrast/power 走它, 帧数据走 port_flush) */
static u8x8_t s_u8x8;
/* Lumen UI 实例(精简模式使用单帧缓冲, 静态分配) */
static lm_ui_t s_ui;
/* OLED 是否在线(离线时 UI 照常跑, 灯控不受影响) */
static uint8_t s_oled_ok = 0U;

/*************************************
 * 函数名称 ： u8x8_byte_hw_i2c1
 * 描述     ： u8x8 字节回调: 缓冲 START/END 之间的字节整包发 I2C1
 * 输入     ： u8x8_in - 驱动实例, msg - 消息, arg_int - 长度, arg_ptr - 数据
 * 输出     ： 无
 * 返回     ： 1-已处理, 0-未处理
 **************************************/
static uint8_t u8x8_byte_hw_i2c1(u8x8_t *u8x8_in, uint8_t msg,
                                 uint8_t arg_int, void *arg_ptr)
{
    static uint8_t buf[64];
    static uint8_t n;
    switch (msg)
    {
    case U8X8_MSG_BYTE_INIT:
        break;                          /* I2C1 已在 MX_I2C1_Init 配好 */
    case U8X8_MSG_BYTE_START_TRANSFER:
        n = 0U;
        break;
    case U8X8_MSG_BYTE_SEND:
    {
        const uint8_t *p = (const uint8_t *)arg_ptr;
        while (arg_int--)
        {
            if (n < sizeof(buf))
            {
                buf[n++] = *p;
            }
            p++;
        }
        break;
    }
    case U8X8_MSG_BYTE_END_TRANSFER:
        /* 传输失败不阻塞 UI: 掉线时框架页哈希不变自然不再重发 */
        (void)HAL_I2C_Master_Transmit(&hi2c1, OLED_I2C_ADDR8, buf, n,
                                      OLED_I2C_TIMEOUT_MS);
        break;
    case U8X8_MSG_BYTE_SET_DC:          /* I2C: D/C 即控制字节, 无操作 */
        break;
    default:
        return 0U;
    }
    return 1U;
}

/*************************************
 * 函数名称 ： u8x8_gpio_stub
 * 描述     ： u8x8 GPIO 回调桩: I2C 模组无 RST/DC/CS 脚, 只处理延时
 * 输入     ： u8x8_in - 驱动实例, msg - 消息, arg_int - 参数, arg_ptr - 未用
 * 输出     ： 无
 * 返回     ： 1-已处理
 **************************************/
static uint8_t u8x8_gpio_stub(u8x8_t *u8x8_in, uint8_t msg,
                              uint8_t arg_int, void *arg_ptr)
{
    (void)u8x8_in;
    (void)arg_ptr;
    if (msg == U8X8_MSG_DELAY_MILLI)
    {
        HAL_Delay(arg_int);
    }
    return 1U;
}

/*************************************
 * 函数名称 ： port_millis
 * 描述     ： 毫秒时间源(框架动画/按键/息屏时钟)
 * 输入     ： ctx - 未用
 * 输出     ： 无
 * 返回     ： SysTick 毫秒计数
 **************************************/
static uint32_t port_millis(void *ctx)
{
    (void)ctx;
    return HAL_GetTick();
}

/*************************************
 * 函数名称 ： port_keys
 * 描述     ： 读取三键原始电平, 组装框架按键位掩码(低电平=按下)
 * 输入     ： ctx - 未用
 * 输出     ： 无
 * 返回     ： LM_KEYBIT 位掩码: bit0=UP bit1=DOWN bit2=ENTER
 **************************************/
static uint8_t port_keys(void *ctx)
{
    (void)ctx;
    uint8_t m = 0U;
    /* KEY1=PB8->DOWN KEY2=PA12->UP KEY3=PA8=ENTER (KEY1/KEY2按实板习惯互换) */
    if (HAL_GPIO_ReadPin(KEY1_GPIO_Port, KEY1_Pin) == GPIO_PIN_RESET)
    {
        m |= (uint8_t)LM_KEYBIT(LM_KEY_DOWN);
    }
    if (HAL_GPIO_ReadPin(KEY2_GPIO_Port, KEY2_Pin) == GPIO_PIN_RESET)
    {
        m |= (uint8_t)LM_KEYBIT(LM_KEY_UP);
    }
    if (HAL_GPIO_ReadPin(KEY3_GPIO_Port, KEY3_Pin) == GPIO_PIN_RESET)
    {
        m |= (uint8_t)LM_KEYBIT(LM_KEY_ENTER);
    }
    return m;
}

/*************************************
 * 函数名称 ： port_flush
 * 描述     ： lm_port_t.flush: 把脏页按 u8x8 tile 协议发到 SSD1315
 * 输入     ： ctx - 未用, fb - 页格式帧缓冲, pages - 脏页位掩码
 * 输出     ： 无
 * 返回     ： 无
 **************************************/
static void port_flush(void *ctx, const uint8_t *fb, uint8_t pages)
{
    (void)ctx;
    if (s_oled_ok == 0U)
    {
        return;
    }
    for (uint8_t p = 0U; p < LM_PAGES; p++)
    {
        if ((pages & (1U << p)) == 0U)
        {
            continue;
        }
        u8x8_DrawTile(&s_u8x8, 0, p, LM_W / 8,
                      (uint8_t *)(fb + (uint16_t)p * LM_W));
    }
}

/*************************************
 * 函数名称 ： port_contrast
 * 描述     ： 亮度设置项回调(0..255), 走 u8x8 命令通道
 * 输入     ： ctx - 未用, level - 亮度等级
 * 输出     ： 无
 * 返回     ： 无
 **************************************/
static void port_contrast(void *ctx, uint8_t level)
{
    (void)ctx;
    if (s_oled_ok != 0U)
    {
        u8x8_SetContrast(&s_u8x8, level);
    }
}

/*************************************
 * 函数名称 ： port_power
 * 描述     ： 面板电源回调(息屏/唤醒), 0xAE 关显示 0xAF 开显示
 * 输入     ： ctx - 未用, on - true 开屏
 * 输出     ： 无
 * 返回     ： 无
 **************************************/
static void port_power(void *ctx, bool on)
{
    (void)ctx;
    if (s_oled_ok != 0U)
    {
        u8x8_SetPowerSave(&s_u8x8, on ? 0U : 1U);
    }
}

/*************************************
 * 函数名称 ： port_load
 * 描述     ： 设置项加载桩(未做 Flash 存储, 全部走默认值)
 * 输入     ： ctx - 未用, v - 值数组, n - 数量
 * 输出     ： 无
 * 返回     ： false-无存档, 框架用默认值
 **************************************/
static bool port_load(void *ctx, int32_t *v, int n)
{
    (void)ctx;
    (void)v;
    (void)n;
    return false;
}

/*************************************
 * 函数名称 ： port_save
 * 描述     ： 设置项保存桩(框架已做 1s 去抖, 接 Flash 存储时加这里)
 * 输入     ： ctx - 未用, v - 值数组, n - 数量
 * 输出     ： 无
 * 返回     ： 无
 **************************************/
static void port_save(void *ctx, const int32_t *v, int n)
{
    (void)ctx;
    (void)v;
    (void)n;
}

/*************************************
 * 函数名称 ： oled_detect
 * 描述     ： 探测 OLED 并执行 u8x8 初始化(失败置离线, 不阻塞)
 * 输入     ： 无
 * 输出     ： 无
 * 返回     ： 无
 **************************************/
static void oled_detect(void)
{
    /* 冷启动等待模组电源稳定 */
    HAL_Delay(100U);
    if (HAL_I2C_IsDeviceReady(&hi2c1, OLED_I2C_ADDR8, 3U,
                              OLED_I2C_TIMEOUT_MS) != HAL_OK)
    {
        printf("OLED offline, UI hidden but lamps work\r\n");
        return;
    }
    /* SSD1315 兼容 SSD1306 命令集, 用 ssd1306 驱动 */
    u8x8_Setup(&s_u8x8, u8x8_d_ssd1306_128x64_noname,
               u8x8_cad_ssd13xx_fast_i2c, u8x8_byte_hw_i2c1,
               u8x8_gpio_stub);
    u8x8_SetI2CAddress(&s_u8x8, OLED_I2C_ADDR8);
    u8x8_InitDisplay(&s_u8x8);
    u8x8_SetPowerSave(&s_u8x8, 0U);
    s_oled_ok = 1U;
    printf("OLED ready on I2C1\r\n");
}

/*************************************
 * 函数名称 ： lumen_run
 * 描述     ： Lumen UI 启动: 探测 OLED, 组装 lm_port_t, 事件循环
 * 输入     ： 无
 * 输出     ： 无
 * 返回     ： 无(不返回)
 **************************************/
void lumen_run(void)
{
    oled_detect();

    lm_port_t port;
    memset(&port, 0, sizeof(port));
    port.millis = port_millis;
    port.read_keys = port_keys;
    port.flush = port_flush;
    port.set_contrast = port_contrast;
    port.set_power = port_power;
    port.settings_load = port_load;
    port.settings_save = port_save;
    port.key_layout = LM_LAYOUT_3KEY;

    lm_ui_init(&s_ui, &port, app_defaults, S_COUNT);
    app_init(&s_ui);
    lm_ui_start(&s_ui, app_home());

    for (;;)
    {
        /* 按键轮询 + 帧节流: 静止时框架不发页, CPU 占用极低 */
        uint32_t now = HAL_GetTick();
        /* Sensor control continues even when the screen is off or absent. */
        app_light_tick(&s_ui, now);
        lm_ui_tick(&s_ui);
        uint32_t spent = HAL_GetTick() - now;
        if (spent < LUMEN_FRAME_MS)
        {
            HAL_Delay(LUMEN_FRAME_MS - spent);
        }
    }
}
