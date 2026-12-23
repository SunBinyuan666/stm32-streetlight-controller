#ifndef APP_LIGHT_H
#define APP_LIGHT_H

#include "lm_ui.h"

/* Called independently of display power. Negative reading means ADC unavailable. */
void app_light_tick(lm_ui_t *ui, uint32_t now);
int app_dark_percent(void);

#endif
