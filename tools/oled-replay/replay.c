#include "app_settings.h"
#include "app_led.h"
#include "app_light.h"
#include <string.h>
static lm_ui_t ui;
static uint32_t now;
static uint8_t keys, contrast, power;
int sensor;
static uint32_t clock_ms(void *ctx){return now;}
static uint8_t read_keys(void *ctx){return keys;}
static void screen_power(void *ctx,bool on){power=on;}
static void brightness(void *ctx,uint8_t v){contrast=v;}
void app_led_set(uint8_t ch,uint8_t on){(void)ch;(void)on;}
__declspec(dllexport) void start(void){
 lm_port_t port={0};
 port.millis=clock_ms; port.read_keys=read_keys; port.set_power=screen_power;
 port.set_contrast=brightness; port.key_layout=LM_LAYOUT_3KEY;
 lm_ui_init(&ui,&port,app_defaults,S_COUNT);
 app_init(&ui); lm_ui_start(&ui,app_home());
}
__declspec(dllexport) void step(uint32_t t,int mask,int adc,unsigned char *fb,int *state){
 now=t; keys=mask; sensor=adc; app_light_tick(&ui,t); lm_ui_tick(&ui);
 memcpy(fb,lm_gfx_screen(&ui.gfx),1024);
 int ids[]={S_AUTO,S_LAMP4,S_LAMP1,S_LAMP3,S_LIMIT,LM_S_BRIGHTNESS,LM_S_INVERT,LM_S_AUTOSLEEP,LM_S_MOTION};
 for(int i=0;i<9;i++)state[i]=lm_setting(&ui,ids[i]);
 state[9]=app_dark_percent(); state[10]=power; state[11]=contrast;
}
