/***********************************************************************************
 * @file      app_settings.h
 * @author    Sunbinyuan（EEE2409036@xmu.edu.my）
 * @version   V1.3.0
 * @date      2026-12-16
 * @brief     Lumen UI 页面与设置项定义(路灯主页 + 显示设置)
 *
 * @history   V1.3.0 首版: 三路灯开关主页 + 亮度/反显/息屏设置      ---2026-12-16
 **********************************************************************************/
#ifndef __APP_SETTINGS_H
#define __APP_SETTINGS_H

#include "lm_ui.h"

/* 应用级设置项: 三路灯通道(0=灭 1=亮), 顺序对应实板 KEY1/2/3 映射 */
enum
{
    S_LAMP1 = LM_S_USER,    /* LED1 (PA11)  */
    S_LAMP3,                /* LED3 (PB9)   */
    S_LAMP4,                /* LED4 (PB15)  */
    S_AUTO,                 /* automatic control enabled */
    S_LIMIT,                /* darkness midpoint, percent */
    S_COUNT
};

/* 设置项默认值表(灯态默认值与 app_led_init 保持一致) */
extern const int32_t app_defaults[S_COUNT];

/* 页面工厂(各页面为静态单例) */
lm_page_t *app_home(void);

/* 订阅应用观察者(lm_ui_init 之后、lm_ui_start 之前调用一次) */
void app_init(lm_ui_t *ui);

#endif
