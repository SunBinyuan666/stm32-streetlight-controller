/* PB1 / ADC1_IN9: higher voltage means darker surroundings. */
#include "app_light.h"
#include "app_settings.h"
#include "adc.h"

enum { SAMPLE_MS = 50, CONFIRM_MS = 500, BAND_PERCENT = 5 };
static int filtered = -1;

int app_dark_percent(void)
{
    return filtered < 0 ? -1 : (filtered * 100 + 2047) / 4095;
}

static int sample(void)
{
    int raw = -1;
    if (HAL_ADC_Start(&hadc1) == HAL_OK &&
        HAL_ADC_PollForConversion(&hadc1, 2U) == HAL_OK)
        raw = (int)HAL_ADC_GetValue(&hadc1);
    if (HAL_ADC_Stop(&hadc1) != HAL_OK)
        return -1;
    return raw;
}

void app_light_tick(lm_ui_t *ui, uint32_t now)
{
    static uint32_t last, since;
    static int pending = -1, applied = -1, previous_limit = -1;
    if (!lm_setting(ui, S_AUTO))
        applied = pending = -1;
    if (now - last < SAMPLE_MS)
        return;
    last = now;

    int raw = sample();
    if (raw < 0) {
        /* Keep the current outputs until fresh samples are confirmed. */
        filtered = pending = -1;
        return;
    }
    filtered = filtered < 0 ? raw : (3 * filtered + raw + 2) / 4;
    if (!lm_setting(ui, S_AUTO))
        return;

    int limit = lm_setting(ui, S_LIMIT);
    if (limit != previous_limit) {
        previous_limit = limit;
        pending = -1;
    }
    int dark = app_dark_percent();
    /* On entry use the midpoint so mixed manual outputs converge to one state. */
    int target = applied;
    if (applied < 0) target = dark >= limit;
    else if (dark >= limit + BAND_PERCENT) target = 1;
    else if (dark <= limit - BAND_PERCENT) target = 0;

    if (target == applied) {
        pending = -1;
    } else if (pending != target) {
        pending = target;
        since = now;
    } else if (now - since >= CONFIRM_MS) {
        applied = target;
        pending = -1;
        /* Same observers drive GPIO and menu indicators in both modes. */
        lm_setting_set(ui, S_LAMP4, target);
        lm_setting_set(ui, S_LAMP1, target);
        lm_setting_set(ui, S_LAMP3, target);
    }
}
