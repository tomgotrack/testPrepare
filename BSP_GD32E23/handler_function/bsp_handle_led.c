#include "bsp_handle_led.h"
#include "bsp_tm.h"
#include "bsp_pwm.h"
void bsp_handle_gpio_led_init(void)
{
    bsp_api_gpio_Pin_Init(LED_LTE);
    bsp_api_gpio_Pin_Init(LED_GPS);
    bsp_api_gpio_Pin_Init(LED_CAM1);
    bsp_api_gpio_Pin_Init(LED_CAM2);
    bsp_api_gpio_Pin_Init(LED_CAM3);
    bsp_api_gpio_Pin_Init(LED_CAM4);
    bsp_api_gpio_Pin_Init(LED_MEM);
    bsp_api_gpio_Pin_Init(LED_DRI);
}
void bsp_handle_gpio_led_on_control(uint8_t ledindx)
{
    switch (ledindx)
    {
    case LED_LTE:
        bsp_api_gpio_set(LED_LTE, 0);
        break;
    case LED_GPS:
        bsp_api_gpio_set(LED_GPS, 0);
        break;
    case LED_CAM1:
        bsp_api_gpio_set(LED_CAM1, 0);
        break;
    case LED_CAM2:
        bsp_api_gpio_set(LED_CAM2, 0);
        break;
    case LED_CAM3:
        bsp_api_gpio_set(LED_CAM3, 0);
        break;
    case LED_CAM4:
        bsp_api_gpio_set(LED_CAM4, 0);
        break;
    case LED_MEM:
        bsp_api_gpio_set(LED_MEM, 0);
        break;
    case LED_DRI:
        bsp_api_gpio_set(LED_DRI, 0);
        break;
    default:
        break;
    }
}

void bsp_handle_gpio_led_off_control(uint8_t ledindx)
{
    switch (ledindx)
    {
    case LED_LTE:
        bsp_api_gpio_set(LED_LTE, 1);
        break;
    case LED_GPS:
        bsp_api_gpio_set(LED_GPS, 1);
        break;
    case LED_CAM1:
        bsp_api_gpio_set(LED_CAM1, 1);
        break;
    case LED_CAM2:
        bsp_api_gpio_set(LED_CAM2, 1);
        break;
    case LED_CAM3:
        bsp_api_gpio_set(LED_CAM3, 1);
        break;
    case LED_CAM4:
        bsp_api_gpio_set(LED_CAM4, 1);
        break;
    case LED_MEM:
        bsp_api_gpio_set(LED_MEM, 1);
        break;
    case LED_DRI:
        bsp_api_gpio_set(LED_DRI, 1);
        break;
    default:
        break;
    }
}

typedef struct
{
    uint8_t led_nonstop : 1;
    uint8_t led_state : 1;
} one_bit_flag;
typedef struct
{
    uint32_t tick_time;
    uint32_t time_on;
    uint32_t time_off;
    uint16_t duty_on;
    uint8_t cycle_cnt;
    one_bit_flag lstate;
} led_properties_def;

led_properties_def led_prop_ctrl[LED_TOTAL_NUMBER] = {0};

void bsp_handle_gpio_led_flash(uint8_t ledindx, uint8_t l_cycle_cnt, uint16_t l_duty_on)
{
    if ((l_duty_on == 0) || (ledindx >= LED_TOTAL_NUMBER))
    {
        led_prop_ctrl[ledindx].cycle_cnt = 0;
        led_prop_ctrl[ledindx].duty_on = 0;
        led_prop_ctrl[ledindx].lstate.led_nonstop = 0;
        led_prop_ctrl[ledindx].lstate.led_state = 0;
        bsp_handle_gpio_led_off_control(ledindx);
        return;
    }

    if (l_cycle_cnt == 0)
    {
        led_prop_ctrl[ledindx].lstate.led_nonstop = 1;
    }
    else
        led_prop_ctrl[ledindx].lstate.led_nonstop = 0;

    led_prop_ctrl[ledindx].cycle_cnt = l_cycle_cnt;
    led_prop_ctrl[ledindx].duty_on = l_duty_on;
}
static void bsp_handle_gpio_led_controler(uint8_t ledindx, led_properties_def *ledcontrol)
{
    if (!ledcontrol->cycle_cnt && !ledcontrol->lstate.led_nonstop)
        return;

    ledcontrol->tick_time = bsp_systick_get();
    if (((ledcontrol->time_on + (1000 - ledcontrol->duty_on * 10)) <= ledcontrol->tick_time) && ledcontrol->lstate.led_state == 0)
    {
        bsp_handle_gpio_led_on_control(ledindx);
        ledcontrol->lstate.led_state = 1;
        ledcontrol->time_off = ledcontrol->tick_time;
    }

    if (((ledcontrol->time_off + (ledcontrol->duty_on * 10)) <= ledcontrol->tick_time) && ledcontrol->lstate.led_state == 1)
    {
        bsp_handle_gpio_led_off_control(ledindx);
        ledcontrol->lstate.led_state = 0;
        if (ledcontrol->cycle_cnt > 0)
        {
            ledcontrol->cycle_cnt--;
            if (!ledcontrol->cycle_cnt)
                ledcontrol->lstate.led_state = 0;
        }
        ledcontrol->time_on = ledcontrol->tick_time;
    }
}
void bsp_handle_gpio_led_handler(void)
{
    uint8_t i = 0;
    for (i = 0; i < LED_TOTAL_NUMBER; i++)
    {
        bsp_handle_gpio_led_controler(i, &led_prop_ctrl[i]);
    }
}
// neu all 0, turn off pwm. (all 0 tắt, bonuts white )
void bsp_handle_gpio_led_RGB(uint8_t R_hex, uint8_t G_hex, uint16_t B_hex)
{
    if (R_hex == 0 && G_hex == 0 && B_hex == 0)
    {
        bsp_api_multi_pwm_disable();
        return;
    }

    bsp_api_multi_pwm_duty(R_hex, G_hex, B_hex);
}
led_effect_t led_effect;
uint8_t bsp_handle_startup_led_effect(void)
{

    if (!led_effect.active)
    {
        return (led_effect.state == EFFECT_DONE) ? 1 : 0;
    }

    uint32_t tick = bsp_systick_get();
    if ((tick - led_effect.last_tick) < EFFECT_INTERVAL_MS)
    {
        return 0;
    }
    led_effect.last_tick = tick;

    switch (led_effect.state)
    {
    case EFFECT_SINGLE_FADE_IN:
        bsp_handle_gpio_led_on_control(led_effect.currentSingleIndex);
        if (led_effect.currentSingleIndex < (LED_TOTAL_NUMBER - 1))
        {
            led_effect.currentSingleIndex++;
        }
        else
        {
            led_effect.state = EFFECT_RGB_FADE_IN;
        }
        break;

    case EFFECT_RGB_FADE_IN:
        if (led_effect.currentRGBIndex == 0)
        {
            bsp_handle_gpio_led_RGB(0xFF, 0x00, 0x00);
        }
        else if (led_effect.currentRGBIndex == 1)
        {
            bsp_handle_gpio_led_RGB(0x00, 0xFF, 0x00);
        }
        else
        {
            bsp_handle_gpio_led_RGB(0x00, 0x00, 0xFF);
        }
        led_effect.currentRGBIndex++;
        led_effect.state = EFFECT_SINGLE_FADE_OUT;
        led_effect.currentSingleIndex = 0;
        break;

    case EFFECT_SINGLE_FADE_OUT:
        bsp_handle_gpio_led_off_control(led_effect.currentSingleIndex);
        if (led_effect.currentSingleIndex < (LED_TOTAL_NUMBER - 1))
        {
            led_effect.currentSingleIndex++;
        }
        else
        {
            led_effect.state = EFFECT_RGB_FADE_OUT;
        }
        break;

    case EFFECT_RGB_FADE_OUT:
        bsp_handle_gpio_led_RGB(0x00, 0x00, 0x00);

        if (led_effect.cycle_count++ < TOTAL_CYCLES)
        {
            led_effect.state = EFFECT_SINGLE_FADE_IN;
            led_effect.currentSingleIndex = 0;
            for (uint8_t i = 0; i < LED_TOTAL_NUMBER; i++)
            {
                bsp_handle_gpio_led_off_control(i);
            }
        }
        else
        {
            led_effect.state = EFFECT_DONE;
            led_effect.active = 0;
        }
        break;

    case EFFECT_DONE:
        break;
    }
    return (led_effect.state == EFFECT_DONE) ? 1 : 0;
}

void led_effect_init(void)
{
    led_effect.active = 1;
    led_effect.state = EFFECT_SINGLE_FADE_IN;
    led_effect.currentSingleIndex = 0;
    led_effect.currentRGBIndex = 0;
    led_effect.cycle_count = 0;
    led_effect.last_tick = bsp_systick_get();
}