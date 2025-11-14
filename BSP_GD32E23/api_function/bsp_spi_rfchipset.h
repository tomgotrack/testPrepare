#ifndef _BSP_SPI_RFCHIPSET_
#define _BSP_SPI_RFCHIPSET_
#include "stdint.h"
#include "bsp_gpio.h"

#define __RFID_READER_PWR_ON   bsp_api_gpio_set(RF_PWN, 0);     
#define __RFID_READER_PWR_OFF  bsp_api_gpio_set(RF_PWN, 1);

void bsp_gd32e23xx_fsv9563inf_init(void);
uint8_t bsp_gd32e23xx_spi_WriteReg(uint8_t RegAddr, uint8_t *pBuffer);
uint8_t bsp_gd32e23xx_spi_ReadByte(uint8_t RegAddr, uint8_t *pBuffer);

#define BSP_RF_GPIO1_CLK              RCU_GPIOA
#define BSP_RF_GPIO2_CLK              RCU_GPIOB
#define BSP_RF_SPI_CLK                RCU_SPI0
#define BSP_RF_PORT                   GPIOA
#define BSP_RF_CLK_PIN                GPIO_PIN_5
#define BSP_RF_MISO_PIN               GPIO_PIN_6
#define BSP_RF_MOSI_PIN               GPIO_PIN_7
#define BSP_RF_AF_GPIO                GPIO_AF_0
#define BSP_RF_SPI0_IDX               SPI0

#endif
