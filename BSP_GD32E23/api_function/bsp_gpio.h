#ifndef __Bsp_GPIO_H
#define __Bsp_GPIO_H
#include "stdint.h"

typedef enum
{
    LED_LTE     = 0,
    LED_GPS     = 1,
    LED_MEM     = 2,
    LED_DRI     = 3,
    LED_CAM1    = 4,
    LED_CAM2    = 5,
    LED_CAM3    = 6, 
    LED_CAM4    = 7,
    SPK         = 8,
    RF_SS       = 9,
    RF_CLK      = 10,
    RF_MOSI     = 11,
    RF_MISO     = 12,
    RF_IRQ      = 13,
    RF_SEL0     = 14,
    RF_SEL1     = 15,
    RF_PWN      = 16,
    GPIO_CNT    = 17
} bsp_pin_idx_enum_t;

typedef enum
{
    BUTTON   = 0,
    EXTI_CNT = 1
} bsp_exti_idx_enum_t;

typedef struct
{
    uint32_t port;
    uint16_t pin;
    uint32_t gpio_clk;
    uint32_t mode_idx;
    uint32_t pull_idx;
} gpio_component_t;

typedef struct
{
    uint32_t port;
    uint16_t pin;
    uint32_t gpio_clk;
    uint32_t line;
    uint32_t port_source;
    uint32_t pin_source;
    uint32_t exti_IRQn;
} gpio_exti_component_t;

void bsp_api_gpio_Pin_Init(uint8_t led);
void bsp_api_gpio_set(uint32_t led, uint8_t level);
void bsp_api_config_EXTI_PIN(uint8_t pin);
uint8_t bsp_api_gpio_get(uint32_t input_pin);
#endif
