#include "gd32e23x.h"
#include "bsp_gpio.h"

const gpio_component_t GPIO_PINS[GPIO_CNT] = {
    {GPIOB, GPIO_PIN_9, RCU_GPIOB, GPIO_MODE_OUTPUT, GPIO_PUPD_PULLUP},  // LTE
    {GPIOB, GPIO_PIN_8, RCU_GPIOB, GPIO_MODE_OUTPUT, GPIO_PUPD_PULLUP},  // GPS
    {GPIOA, GPIO_PIN_8, RCU_GPIOA, GPIO_MODE_OUTPUT, GPIO_PUPD_PULLUP},  // LED MEM
    {GPIOB, GPIO_PIN_14, RCU_GPIOB, GPIO_MODE_OUTPUT, GPIO_PUPD_PULLUP}, // driver
    {GPIOB, GPIO_PIN_12, RCU_GPIOB, GPIO_MODE_OUTPUT, GPIO_PUPD_PULLUP}, // CAM1
    {GPIOB, GPIO_PIN_13, RCU_GPIOB, GPIO_MODE_OUTPUT, GPIO_PUPD_PULLUP}, // CAM2
    {GPIOA, GPIO_PIN_12, RCU_GPIOA, GPIO_MODE_OUTPUT, GPIO_PUPD_PULLUP}, // CAM3
    {GPIOB, GPIO_PIN_15, RCU_GPIOB, GPIO_MODE_OUTPUT, GPIO_PUPD_PULLUP}, // CAM4
    {GPIOA, GPIO_PIN_11, RCU_GPIOA, GPIO_MODE_OUTPUT, GPIO_PUPD_PULLUP}, // spk

    {GPIOA, GPIO_PIN_4, RCU_GPIOA, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE},  // rfss
    {GPIOA, GPIO_PIN_5, RCU_GPIOA, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE},  // CLK
    {GPIOA, GPIO_PIN_7, RCU_GPIOA, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE},  // MOSI
    {GPIOA, GPIO_PIN_6, RCU_GPIOA, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE},  // MISO
    {GPIOB, GPIO_PIN_10, RCU_GPIOB, GPIO_MODE_INPUT, GPIO_PUPD_NONE},  // IRQ    IRQ
    {GPIOB, GPIO_PIN_2, RCU_GPIOB, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE},  // SEL0   SEL
    {GPIOB, GPIO_PIN_1, RCU_GPIOB, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE},  // SEL1   SEL
    {GPIOB, GPIO_PIN_11, RCU_GPIOB, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE}, // RF_PWN
};
const gpio_exti_component_t EXTI_PIN[EXTI_CNT] = {GPIOA, GPIO_PIN_1, RCU_GPIOA, EXTI_1, EXTI_SOURCE_GPIOA, EXTI_SOURCE_PIN1, EXTI0_1_IRQn};

void bsp_api_gpio_Pin_Init(uint8_t led)
{
  rcu_periph_clock_enable(GPIO_PINS[led].gpio_clk);
  gpio_mode_set(GPIO_PINS[led].port, GPIO_PINS[led].mode_idx, GPIO_PINS[led].pull_idx, GPIO_PINS[led].pin);
  gpio_output_options_set(GPIO_PINS[led].port, GPIO_PINS[led].pull_idx, GPIO_OSPEED_50MHZ, GPIO_PINS[led].pin);
  gpio_bit_set(GPIO_PINS[led].port, GPIO_PINS[led].pin);
}

void bsp_api_gpio_set(uint32_t led, uint8_t level)
{
  gpio_bit_write(GPIO_PINS[led].port, GPIO_PINS[led].pin, level);
}
uint8_t bsp_api_gpio_get(uint32_t input_pin)
{
  return gpio_input_bit_get(EXTI_PIN[input_pin].port, EXTI_PIN[input_pin].pin);
}
void bsp_api_config_EXTI_PIN(uint8_t pin) // use pb12
{
  /* enable the key clock */
  rcu_periph_clock_enable(EXTI_PIN[pin].gpio_clk);
  rcu_periph_clock_enable(RCU_CFGCMP); // int
  gpio_mode_set(EXTI_PIN[pin].port, GPIO_MODE_INPUT, GPIO_PUPD_NONE, EXTI_PIN[pin].pin);

  /* enable and set key EXTI interrupt to the lowest priority */
  nvic_irq_enable(EXTI_PIN[pin].exti_IRQn, 2U);
  /* connect key EXTI line to key GPIO pin */
  syscfg_exti_line_config(EXTI_PIN[pin].port_source, EXTI_PIN[pin].pin_source);

  /* configure key EXTI line */
  exti_init(EXTI_PIN[pin].line, EXTI_INTERRUPT, EXTI_TRIG_BOTH);
  exti_interrupt_flag_clear(EXTI_PIN[pin].line);
}
