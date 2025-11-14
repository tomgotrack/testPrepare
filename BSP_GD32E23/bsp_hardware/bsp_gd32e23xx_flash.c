#include "gd32e23x.h"
#include "bsp_flash.h"



void bsp_cpu_uid(uint8_t *uid)
{
    uint8_t *id_bytes = (uint8_t*)UID_BASE_ADDRESS;
    for (uint8_t i = 0; i < 12; i++) {
        uid[i] = id_bytes[i];
    }
}

void bsp_gd32_lock_chip(void)
{
  fmc_unlock();
  ob_unlock();
  ob_security_protection_config(FMC_LSPC);
  ob_lock();
  fmc_lock();
}
