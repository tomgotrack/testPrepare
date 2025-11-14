#ifndef __Bsp_FLASH_H
#define __Bsp_FLASH_H
#include "stdint.h"

#define UID_BASE_ADDRESS  ((uint32_t *)0x1FFFF7AC)       

void bsp_cpu_uid(uint8_t *uid);
void bsp_gd32_lock_chip(void);

#endif
