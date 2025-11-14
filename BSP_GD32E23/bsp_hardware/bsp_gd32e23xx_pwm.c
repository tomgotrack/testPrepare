#include "gd32e23x.h"
#include "bsp_pwm.h"

void bsp_api_pwm_config(void)
{
    // rcu_periph_clock_enable(RCU_GPIOA);
    rcu_periph_clock_enable(BSP_SPK_GPIO_CLK);

    /*configure PA8/PA9/PA10(TIMER0/CH0/CH1/CH2) as alternate function*/
    gpio_mode_set(BSP_SPK_PORT, GPIO_MODE_AF, GPIO_PUPD_NONE, BSP_SPK_PIN);
    gpio_output_options_set(BSP_SPK_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, BSP_SPK_PIN);
    gpio_af_set(BSP_SPK_PORT, BSP_SPK_AF_GPIO, BSP_SPK_PIN);

    timer_oc_parameter_struct timer_ocinitpara;
    timer_parameter_struct timer_initpara;
    rcu_periph_clock_enable(BSP_SPK_TMR_CLK);

    timer_deinit(BSP_SPK_TMR_CLK);
    /* initialize TIMER init parameter struct */
    timer_struct_para_init(&timer_initpara);
    /* TIMER0 configuration */
    timer_initpara.prescaler = 45;
    timer_initpara.alignedmode = TIMER_COUNTER_EDGE;
    timer_initpara.counterdirection = TIMER_COUNTER_UP;
    timer_initpara.period = 496; //(1000000 / 3150) / 0.63888888888; // 496; ~ 3150 Hz
    timer_initpara.clockdivision = TIMER_CKDIV_DIV1;
    timer_initpara.repetitioncounter = 0;
    timer_init(BSP_SPK_TIMER, &timer_initpara);

    /* initialize TIMER channel output parameter struct */
    timer_channel_output_struct_para_init(&timer_ocinitpara);
    /* CH0, CH1 and CH2 configuration in PWM mode */
    timer_ocinitpara.outputstate = TIMER_CCX_ENABLE;
    timer_ocinitpara.outputnstate = TIMER_CCXN_ENABLE;
    timer_ocinitpara.ocpolarity = TIMER_OC_POLARITY_HIGH;
    timer_ocinitpara.ocnpolarity = TIMER_OCN_POLARITY_HIGH;
    timer_ocinitpara.ocidlestate = TIMER_OC_IDLE_STATE_LOW;
    timer_ocinitpara.ocnidlestate = TIMER_OCN_IDLE_STATE_LOW;
    timer_channel_output_config(BSP_SPK_TIMER, BSP_SPK_TIMER_CH_SPK, &timer_ocinitpara);

    /* configure TIMER channel 0 output pulse value */
    timer_channel_output_pulse_value_config(BSP_SPK_TIMER, BSP_SPK_TIMER_CH_SPK, 248);
    /* configure TIMER channel 0 PWM0 mode */
    timer_channel_output_mode_config(BSP_SPK_TIMER, BSP_SPK_TIMER_CH_SPK, TIMER_OC_MODE_PWM0);
    /* disable TIMER channel output shadow function */
    timer_channel_output_shadow_config(BSP_SPK_TIMER, BSP_SPK_TIMER_CH_SPK, TIMER_OC_SHADOW_DISABLE);
    /* enable TIMER primary output function */
    timer_primary_output_config(BSP_SPK_TIMER, ENABLE);

    /* auto-reload preload enable */
    timer_auto_reload_shadow_enable(BSP_SPK_TIMER);
}

void bsp_api_enable_pwm(uint8_t status)
{
    if (status)
    {
        timer_enable(BSP_SPK_TIMER);
    }
    else
    {
        timer_disable(BSP_SPK_TIMER);
    }
}

void bsp_api_multi_pwm_config(void)
{
    {
        /* enable the GPIOA clock */
        // rcu_periph_clock_enable(RCU_GPIOA);
        /* enable the GPIOB clock */
        rcu_periph_clock_enable(BSP_RGB_GPIO_CLK);

        /*configure PB0(TIMER2 CH2) as alternate function*/
        gpio_mode_set(BSP_RGB_PORT, GPIO_MODE_AF, GPIO_PUPD_PULLUP, BSP_RGB_RED_PIN); // GPIO_PUPD_NONE
        gpio_output_options_set(BSP_RGB_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, BSP_RGB_RED_PIN);
        gpio_af_set(BSP_RGB_PORT, GPIO_AF_1, BSP_RGB_RED_PIN);

        /*configure PA7(TIMER2 CH1) as alternate function*/
        gpio_mode_set(BSP_RGB_PORT, GPIO_MODE_AF, GPIO_PUPD_PULLUP, BSP_RGB_GREEN_PIN); // GPIO_PUPD_NONE
        gpio_output_options_set(BSP_RGB_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, BSP_RGB_GREEN_PIN);
        gpio_af_set(BSP_RGB_PORT, GPIO_AF_1, BSP_RGB_GREEN_PIN);

        /*configure PA6(TIMER2 CH0) as alternate function*/
        gpio_mode_set(BSP_RGB_PORT, GPIO_MODE_AF, GPIO_PUPD_PULLUP, BSP_RGB_BLUE_PIN); // GPIO_PUPD_NONE
        gpio_output_options_set(BSP_RGB_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, BSP_RGB_BLUE_PIN);
        gpio_af_set(BSP_RGB_PORT, GPIO_AF_1, BSP_RGB_BLUE_PIN);
    }
    {
        /* -----------------------------------------------------------------------
      TIMER2 configuration: generate 3 PWM signals with 3 different duty cycles:
      TIMER2CLK = SystemCoreClock / 281 = ? Hz. the PWM frequency = TIMER2CLK /period = 1kHz.

      TIMER2 channel0 duty cycle = (0/ 256)* 100  = 0%
      TIMER2 channel1 duty cycle = (128/ 256)* 100  = 50%
      TIMER2 channel2 duty cycle = (256/ 256)* 100 = 100%

      ----------------------------------------------------------------------- */
        timer_oc_parameter_struct timer_ocinitpara;
        timer_parameter_struct timer_initpara;

        /* enable the TIMER clock */
        rcu_periph_clock_enable(BSP_RGB_TMR_CLK);
        /* deinit a TIMER */
        timer_deinit(BSP_RGB_TIMER);
        /* initialize TIMER init parameter struct */
        timer_struct_para_init(&timer_initpara);
        /* TIMER2 configuration */
        timer_initpara.prescaler = 280;
        timer_initpara.alignedmode = TIMER_COUNTER_EDGE;
        timer_initpara.counterdirection = TIMER_COUNTER_UP;
        timer_initpara.period = 255;
        timer_initpara.clockdivision = TIMER_CKDIV_DIV1;
        timer_initpara.repetitioncounter = 0;
        timer_init(BSP_RGB_TIMER, &timer_initpara);

        /* initialize TIMER channel output parameter struct */
        timer_channel_output_struct_para_init(&timer_ocinitpara);
        /* configure TIMER channel output function */
        timer_ocinitpara.outputstate = TIMER_CCX_ENABLE;
        timer_ocinitpara.outputnstate = TIMER_CCXN_DISABLE;
        timer_ocinitpara.ocpolarity = TIMER_OC_POLARITY_LOW;   // TIMER_OC_POLARITY_HIGH
        timer_ocinitpara.ocnpolarity = TIMER_OCN_POLARITY_LOW; // TIMER_OCN_POLARITY_HIGH
        timer_ocinitpara.ocidlestate = TIMER_OC_IDLE_STATE_HIGH;
        timer_ocinitpara.ocnidlestate = TIMER_OC_IDLE_STATE_HIGH;
        timer_channel_output_config(BSP_RGB_TIMER, BSP_RGB_TIMER_CH_R, &timer_ocinitpara);
        timer_channel_output_config(BSP_RGB_TIMER, BSP_RGB_TIMER_CH_G, &timer_ocinitpara);
        timer_channel_output_config(BSP_RGB_TIMER, BSP_RGB_TIMER_CH_B, &timer_ocinitpara);

        timer_channel_output_mode_config(BSP_RGB_TIMER, BSP_RGB_TIMER_CH_R, TIMER_OC_MODE_PWM0);
        timer_channel_output_shadow_config(BSP_RGB_TIMER, BSP_RGB_TIMER_CH_R, TIMER_OC_SHADOW_DISABLE);

        timer_channel_output_mode_config(BSP_RGB_TIMER, BSP_RGB_TIMER_CH_G, TIMER_OC_MODE_PWM0);
        timer_channel_output_shadow_config(BSP_RGB_TIMER, BSP_RGB_TIMER_CH_G, TIMER_OC_SHADOW_DISABLE);

        timer_channel_output_mode_config(BSP_RGB_TIMER, BSP_RGB_TIMER_CH_B, TIMER_OC_MODE_PWM0);
        timer_channel_output_shadow_config(BSP_RGB_TIMER, BSP_RGB_TIMER_CH_B, TIMER_OC_SHADOW_DISABLE);

        /* auto-reload preload enable */
        timer_auto_reload_shadow_enable(BSP_RGB_TIMER);
    }
}
// disable tmrtmr
void bsp_api_multi_pwm_duty(uint8_t CH0_duty, uint8_t CH1_duty, uint8_t CH2_duty)
{
    timer_channel_output_pulse_value_config(BSP_RGB_TIMER, BSP_RGB_TIMER_CH_R, CH0_duty);
    timer_channel_output_pulse_value_config(BSP_RGB_TIMER, BSP_RGB_TIMER_CH_G, CH1_duty);
    timer_channel_output_pulse_value_config(BSP_RGB_TIMER, BSP_RGB_TIMER_CH_B, CH2_duty);
    timer_channel_output_state_config(BSP_RGB_TIMER, BSP_RGB_TIMER_CH_R, TIMER_CCX_ENABLE);
    timer_channel_output_state_config(BSP_RGB_TIMER, BSP_RGB_TIMER_CH_G, TIMER_CCX_ENABLE);
    timer_channel_output_state_config(BSP_RGB_TIMER, BSP_RGB_TIMER_CH_B, TIMER_CCX_ENABLE);
    timer_enable(BSP_RGB_TIMER);
}
void bsp_api_multi_pwm_disable(void)
{

    timer_channel_output_state_config(BSP_RGB_TIMER, BSP_RGB_TIMER_CH_R, TIMER_CCX_DISABLE);
    timer_channel_output_state_config(BSP_RGB_TIMER, BSP_RGB_TIMER_CH_G, TIMER_CCX_DISABLE);
    timer_channel_output_state_config(BSP_RGB_TIMER, BSP_RGB_TIMER_CH_B, TIMER_CCX_DISABLE);
    timer_disable(BSP_RGB_TIMER);
}