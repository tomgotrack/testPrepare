#include "bsp_handle_buzzer.h"
#include "bsp_tm.h"
#include <stdio.h>

static uint32_t tick_time_buzzer = 0;
static uint32_t buzzer_T_duty = 0;
static uint8_t buzzer_cycle_cnt = 0;
static uint16_t buzzer_duty_on = 0;
typedef struct
{
    uint8_t buzzer_nonstop : 1;
    uint8_t buzzer_bip_state : 1;
} one_bit_flag;

one_bit_flag buzzer_status_flag = {0};

void bsp_pwm_buzzer_init(void)
{
    bsp_api_gpio_Pin_Init(SPK);
    bsp_api_gpio_set(SPK, 0);
    bsp_api_pwm_config();
}

uint8_t bsp_pwm_buzzer_biping(void)
{
    return buzzer_status_flag.buzzer_nonstop;
}

void bsp_pwm_buzzer_mute(void)
{
    buzzer_cycle_cnt = 0;
    buzzer_duty_on = 0;
    buzzer_status_flag.buzzer_nonstop = 0;
    buzzer_status_flag.buzzer_bip_state = 0;
    bsp_api_enable_pwm(0);
}

void bsp_pwm_buzzer_speak(uint8_t b_cycle_cnt, uint16_t b_cycle)
{
    if (b_cycle == 0)
    {
        bsp_pwm_buzzer_mute();
        return;
    }

    if (b_cycle_cnt == 0)
    {
        buzzer_status_flag.buzzer_nonstop = 1;
    }
    else
        buzzer_status_flag.buzzer_nonstop = 0;

    buzzer_cycle_cnt = b_cycle_cnt;
    buzzer_duty_on = b_cycle >> 1;
    buzzer_T_duty = 0;
    buzzer_status_flag.buzzer_bip_state = 0;
}

void bsp_pwm_buzzer_handler(void)
{
    if ((!buzzer_cycle_cnt && !buzzer_status_flag.buzzer_nonstop))
        return;
    // ________-----_____-----_________
    tick_time_buzzer = bsp_systick_get();

    if (((buzzer_T_duty + buzzer_duty_on) <= tick_time_buzzer) || buzzer_T_duty == 0)
    {
        buzzer_T_duty = tick_time_buzzer;
        buzzer_status_flag.buzzer_bip_state = ~buzzer_status_flag.buzzer_bip_state;
        if (buzzer_status_flag.buzzer_bip_state)
        {
            bsp_api_enable_pwm(1);
        }
        else
        {
            bsp_api_enable_pwm(0);
            if (!buzzer_status_flag.buzzer_nonstop)
                buzzer_cycle_cnt--;
        }
    }
}
