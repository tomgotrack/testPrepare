#ifndef __Bsp_PWM_H
#define __Bsp_PWM_H
#include "stdint.h"

#define BSP_PWM_SPK_FREQ                    3150
//Buzzer   new che: PA11-TMR0 CH3
#define BSP_SPK_GPIO_CLK              RCU_GPIOA
#define BSP_SPK_PORT                  GPIOA
#define BSP_SPK_PIN                   GPIO_PIN_11
#define BSP_SPK_AF_GPIO               GPIO_AF_2
#define BSP_SPK_TMR_CLK               RCU_TIMER0
#define BSP_SPK_TIMER                 TIMER0
#define BSP_SPK_TIMER_CH_SPK          TIMER_CH_3
//RGB
#define BSP_RGB_GPIO_CLK              RCU_GPIOB
#define BSP_RGB_PORT                  GPIOB
#define BSP_RGB_RED_PIN               GPIO_PIN_4
#define BSP_RGB_GREEN_PIN             GPIO_PIN_5         
#define BSP_RGB_BLUE_PIN              GPIO_PIN_0
#define BSP_RGB_AF_GPIO               GPIO_AF_1   
#define BSP_RGB_TMR_CLK               RCU_TIMER2        
#define BSP_RGB_TIMER                 TIMER2       
#define BSP_RGB_TIMER_CH_R            TIMER_CH_0 
#define BSP_RGB_TIMER_CH_G            TIMER_CH_1 
#define BSP_RGB_TIMER_CH_B            TIMER_CH_2 

void bsp_api_pwm_config(void);
void bsp_api_enable_pwm(uint8_t status);
void bsp_api_multi_pwm_config(void);
void bsp_api_multi_pwm_duty(uint8_t CH0_duty, uint8_t CH1_duty, uint8_t CH2_duty);
void bsp_api_multi_pwm_disable(void);
#endif
