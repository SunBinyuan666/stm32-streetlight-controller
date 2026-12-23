/***********************************************************************************
 * @file      app_led.c
 * @author    Sunbinyuan（EEE2409036@xmu.edu.my）
 * @version   V1.3.0
 * @date      2026-12-16
 * @brief     三路路灯通道(LED1/LED3/LED4)控制, 高电平点亮
 *
 * @history   V1.3.0 增加单路开关与状态查询, 查表驱动               ---2026-12-16
 *            V1.1.0 首版: 三路统一切换, 按板载位号映射             ---2026-12-16
 **********************************************************************************/
#include "app_led.h"

/* 查表: 通道->端口/引脚(实板按键对应 KEY1->LED1 KEY2->LED4 KEY3->LED3) */
static GPIO_TypeDef *const g_lamp_port[LAMP_CH_NUM] =
{ LED1_GPIO_Port, LED3_GPIO_Port, LED4_GPIO_Port };
static const uint16_t g_lamp_pin[LAMP_CH_NUM] =
{ LED1_Pin, LED3_Pin, LED4_Pin };
/* 当前灯态缓存 */
static uint8_t g_lamp_state[LAMP_CH_NUM];

/*************************************
 * 函数名称 ： app_led_init
 * 描述     ： 三路路灯初始状态写熄灭(初始低电平已在 MX_GPIO_Init 配置)
 * 输入     ： 无
 * 输出     ： 无
 * 返回     ： 无
 **************************************/
void app_led_init(void)
{
    for (uint8_t i = 0U; i < LAMP_CH_NUM; i++)
    {
        g_lamp_state[i] = 0U;
        HAL_GPIO_WritePin(g_lamp_port[i], g_lamp_pin[i], GPIO_PIN_RESET);
    }
}

/*************************************
 * 函数名称 ： app_led_set
 * 描述     ： 单路路灯开关(非0点亮, 0熄灭), 非法通道忽略
 * 输入     ： ch - 通道号, on - 1点亮 0熄灭
 * 输出     ： 无
 * 返回     ： 无
 **************************************/
void app_led_set(uint8_t ch, uint8_t on)
{
    if (ch >= LAMP_CH_NUM)
    {
        return;
    }
    g_lamp_state[ch] = (on != 0U) ? 1U : 0U;
    HAL_GPIO_WritePin(g_lamp_port[ch], g_lamp_pin[ch],
                      (on != 0U) ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

/*************************************
 * 函数名称 ： app_led_get
 * 描述     ： 查询单路路灯当前状态(非法通道返回熄灭)
 * 输入     ： ch - 通道号
 * 输出     ： 无
 * 返回     ： 1-点亮, 0-熄灭
 **************************************/
uint8_t app_led_get(uint8_t ch)
{
    return (ch < LAMP_CH_NUM) ? g_lamp_state[ch] : 0U;
}
