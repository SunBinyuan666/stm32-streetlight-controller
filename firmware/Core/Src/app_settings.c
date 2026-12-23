/***********************************************************************************
 * @file      app_settings.c
 * @author    Sunbinyuan（EEE2409036@xmu.edu.my）
 * @version   V1.3.0
 * @date      2026-12-16
 * @brief     Lumen UI 页面: 路灯开关主页菜单 + 显示设置子菜单
 *
 * @history   V1.3.0 首版: 声明式菜单, 路灯状态走设置项观察者       ---2026-12-16
 **********************************************************************************/
#include "app_settings.h"

#include <stdio.h>

#include "app_led.h"
#include "app_light.h"
#include "lm_fonts.h"
#include "lm_menu.h"
#include "lm_overlay.h"
#include "lm_widgets.h"

/* 设置项默认值: 三路灯上电全灭 */
const int32_t app_defaults[S_COUNT] =
{
    [LM_S_BRIGHTNESS] = 80,
    [LM_S_INVERT]     = 0,
    [LM_S_AUTOSLEEP]  = 30,
    [LM_S_MOTION]     = 100,
    [S_LAMP1]         = 0,
    [S_LAMP3]         = 0,
    [S_LAMP4]         = 0,
    [S_AUTO]          = 1,
    [S_LIMIT]         = 50,
};

/* ---- 路灯设置项观察者: 值变即写 GPIO ---- */
static void lamp_changed(void *ctx, int id, int32_t old_v, int32_t new_v)
{
    (void)ctx;
    (void)old_v;
    switch (id)
    {
    case S_LAMP1:
        app_led_set(LAMP_CH_1, (uint8_t)new_v);
        break;
    case S_LAMP3:
        app_led_set(LAMP_CH_3, (uint8_t)new_v);
        break;
    case S_LAMP4:
        app_led_set(LAMP_CH_4, (uint8_t)new_v);
        break;
    default:
        break;
    }
}

/* ---- 亮度底部调节弹层 ---- */
static void on_brightness(lm_ui_t *ui, int32_t v, void *ctx)
{
    (void)ctx;
    lm_setting_set(ui, LM_S_BRIGHTNESS, v);
}

static void open_brightness(lm_menu_t *m, int i)
{
    (void)i;
    lm_sheet_desc_t d =
    {
        "Brightness", lm_setting(m->base.ui, LM_S_BRIGHTNESS),
        10, 100, 10, on_brightness, 0
    };
    lm_sheet(m->base.ui, &d);
}

static void fmt_brightness(lm_ui_t *ui, char *out, int n)
{
    snprintf(out, (size_t)n, "%d%%", (int)lm_setting(ui, LM_S_BRIGHTNESS));
}

/* ---- 息屏时间选项 ---- */
static const lm_option_t SLEEP_OPTS[] =
{
    { 15, "15s" }, { 30, "30s" }, { 60, "60s" }, { 0, "Never" }
};
static const lm_option_t MOTION_OPTS[] =
{
    { 100, "Normal" }, { 50, "Slow" }, { 150, "Fast" }
};

/* Only a user-activated toggle calls done. Automatic updates use lm_setting_set. */
static void manual_override(lm_ui_t *ui, int32_t value)
{
    (void)value;
    lm_setting_set(ui, S_AUTO, 0);
}

static void on_limit(lm_ui_t *ui, int32_t v, void *ctx)
{
    (void)ctx;
    lm_setting_set(ui, S_LIMIT, v);
}

static void open_limit(lm_menu_t *m, int i)
{
    (void)i;
    lm_sheet_desc_t d = {
        "Dark limit", lm_setting(m->base.ui, S_LIMIT),
        5, 95, 5, on_limit, 0
    };
    lm_sheet(m->base.ui, &d);
}

static void fmt_dark(lm_ui_t *ui, char *out, int n)
{
    (void)ui;
    int dark = app_dark_percent();
    if (dark < 0) snprintf(out, (size_t)n, "ERR");
    else snprintf(out, (size_t)n, "%d%%", dark);
}

static void fmt_limit(lm_ui_t *ui, char *out, int n)
{
    snprintf(out, (size_t)n, "%d%%", (int)lm_setting(ui, S_LIMIT));
}

static const lm_option_t MODE_OPTS[] = { { 0, "Manual" }, { 1, "Auto" } };

/* ---- 显示设置子菜单 ---- */
static const lm_menu_item_t DISPLAY_ITEMS[] =
{
    LM_ITEM_SHEET("Dark limit", open_limit, fmt_limit),
    LM_ITEM_SHEET("Brightness", open_brightness, fmt_brightness),
    LM_ITEM_TOGGLE("Invert", LM_S_INVERT),
    LM_ITEM_OPTION("Auto sleep", LM_S_AUTOSLEEP, SLEEP_OPTS),
    LM_ITEM_OPTION("Motion", LM_S_MOTION, MOTION_OPTS),
};
static LM_MENU_DEFINE(s_display, "Settings", DISPLAY_ITEMS);

/* ---- 主页: 三路路灯开关(实板位置顺序 Lamp1=LED4 Lamp2=LED1 Lamp3=LED3) ---- */
static const lm_menu_item_t HOME_ITEMS[] =
{
    LM_ITEM_OPTION("Mode", S_AUTO, MODE_OPTS),
    LM_ITEM_TOGGLE_ASYNC("Lamp1", S_LAMP4, 0, manual_override),
    LM_ITEM_TOGGLE_ASYNC("Lamp2", S_LAMP1, 0, manual_override),
    LM_ITEM_TOGGLE_ASYNC("Lamp3", S_LAMP3, 0, manual_override),
    LM_ITEM_SHEET("Darkness", open_limit, fmt_dark),
    LM_ITEM_SUBMENU("Settings", &s_display.base),
};
_Static_assert(S_COUNT <= LM_MAX_SETTINGS, "Not enough setting slots");
_Static_assert(sizeof HOME_ITEMS / sizeof *HOME_ITEMS <= LM_MENU_MAX_ITEMS, "Home menu overflow");
_Static_assert(sizeof DISPLAY_ITEMS / sizeof *DISPLAY_ITEMS <= LM_MENU_MAX_ITEMS, "Settings menu overflow");
static LM_MENU_DEFINE(s_home, "Streetlight", HOME_ITEMS);

/*************************************
 * 函数名称 ： app_home
 * 描述     ： 主页页面工厂(静态单例)
 * 输入     ： 无
 * 输出     ： 无
 * 返回     ： 主页页面对象指针
 **************************************/
lm_page_t *app_home(void)
{
    return &s_home.base;
}

/*************************************
 * 函数名称 ： app_init
 * 描述     ： 订阅路灯设置项观察者(须在 lm_ui_init 之后调用一次)
 * 输入     ： ui - UI 实例
 * 输出     ： 无
 * 返回     ： 无
 **************************************/
void app_init(lm_ui_t *ui)
{
    (void)lm_subscribe(&ui->settings, lamp_changed, 0);
}
