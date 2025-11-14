#ifndef __Bsp_HANDLE_BUZZER_H
#define __Bsp_HANDLE_BUZZER_H

#include "bsp_pwm.h"
#include "bsp_gpio.h"


void bsp_pwm_buzzer_init(void);
void bsp_pwm_buzzer_speak(uint8_t b_cycle_cnt, uint16_t b_cycle);
void bsp_pwm_buzzer_handler(void);
uint8_t bsp_pwm_buzzer_biping(void);
void bsp_pwm_buzzer_mute(void);

#endif
