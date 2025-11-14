#include "gd32e23x.h"
#include "bsp_tm.h"

#define WATCHDOG_TIMEOUT 2 // Second unit!
volatile uint32_t tick_cnt = 0;

void bsp_systick_enable(uint16_t hz)
{
    SysTick_Config(SystemCoreClock / hz);
}
uint32_t bsp_systick_get(void)
{
    return tick_cnt;
}
void bsp_software_reset(void)
{
    nvic_system_reset();
}

void bsp_enable_watchdog(void)
{
    // irc40k_config();
    /* enable IRC40K */
    rcu_osci_on(RCU_IRC40K);
    /* wait till IRC40K is ready */
    rcu_osci_stab_wait(RCU_IRC40K);

    /* enable write access to FWDGT_PSC and FWDGT_RLD registers.
       FWDGT counter clock: 40KHz(IRC40K) / 64 = 0.625 KHz */
    fwdgt_config(625 * WATCHDOG_TIMEOUT, FWDGT_PSC_DIV64);
    fwdgt_enable();
}
void bsp_watchdog_clear(void)
{
    /* reload FWDGT counter */
    fwdgt_counter_reload();
}
