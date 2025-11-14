#ifndef __Bsp_TM_H
#define __Bsp_TM_H
#include "stdint.h"

void bsp_systick_enable(uint16_t hz);
uint32_t bsp_systick_get(void);
void bsp_systick_init(void);
void bsp_software_reset(void);
void bsp_enable_watchdog(void);
void bsp_watchdog_clear(void);
#endif
