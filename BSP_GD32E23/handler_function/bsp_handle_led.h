#ifndef __Bsp_HANDLE_LED_H
#define __Bsp_HANDLE_LED_H

#include "bsp_gpio.h"
#define LED_TOTAL_NUMBER 8
#define EFFECT_INTERVAL_MS 30
#define TOTAL_CYCLES 2

typedef enum
{
    EFFECT_SINGLE_FADE_IN,
    EFFECT_RGB_FADE_IN,
    EFFECT_SINGLE_FADE_OUT,
    EFFECT_RGB_FADE_OUT,
    EFFECT_DONE
} led_effect_state_t;

typedef struct
{
    uint8_t currentSingleIndex;
    uint8_t currentRGBIndex;
    uint32_t last_tick;
    uint8_t active;
    led_effect_state_t state;
    uint8_t cycle_count;
} led_effect_t;

typedef struct
{
    const char *name;
    uint8_t r;
    uint8_t g;
    uint8_t b;
} RGB_Color;
static const RGB_Color color_table[] = {
    {"red",     0xFF, 0x00, 0x00},
    {"green",   0x00, 0x80, 0x00},
    {"blue",    0x00, 0x00, 0xFF},
    {"yellow",  0xFF, 0xA5, 0x00},
    {"aqua",    0x00, 0xFF, 0xFF},
    {"pink",    0xFF, 0x00, 0xFF},
    {"orange",  0xFF, 0x19, 0x00},
    {"olive",   0x80, 0x80, 0x00},
    {"violet",  0x94, 0x00, 0xD3},
    {"black",   0x00, 0x00, 0x00},
    {"white",   0xFF, 0xFF, 0xFF}};

#define COLOR_TABLE_SIZE (sizeof(color_table) / sizeof(color_table[0]))

void bsp_handle_gpio_led_init(void);
void bsp_handle_gpio_led_flash(uint8_t ledindx, uint8_t l_cycle_cnt, uint16_t l_duty_on);
void bsp_handle_gpio_led_off_control(uint8_t ledindx);
void bsp_handle_gpio_led_handler(void);
void bsp_handle_gpio_led_RGB(uint8_t R_hex, uint8_t G_hex, uint16_t B_hex);

void led_effect_init(void);
uint8_t bsp_handle_startup_led_effect(void);

#endif
