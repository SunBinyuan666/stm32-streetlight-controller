/***********************************************************************************
 * @file      app_led.h
 * @author    Sunbinyuan（EEE2409036@xmu.edu.my）
 * @version   V1.3.0
 * @date      2026-12-16
 * @brief     三路路灯通道(LED1/LED3/LED4)控制接口, 高电平点亮
 *
 * @history   V1.3.0 增加单路开关与状态查询(供 UI 设置项观察者调用) ---2026-12-16
 *            V1.1.0 首版: 三路统一切换接口                         ---2026-12-16
 **********************************************************************************/
#ifndef __APP_LED_H
#define __APP_LED_H

#include "main.h"

/* 路灯通道编号(与 UI 设置项一一对应) */
typedef enum
{
    LAMP_CH_1 = 0,      /* LED1 = PA11 */
    LAMP_CH_3,          /* LED3 = PB9  */
    LAMP_CH_4,          /* LED4 = PB15 */
    LAMP_CH_NUM
} lamp_ch_t;

void app_led_init(void);
void app_led_set(uint8_t ch, uint8_t on);
uint8_t app_led_get(uint8_t ch);

#endif
