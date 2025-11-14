#include "bsp_spi_rfchipset.h"
#include "bsp_gpio.h"
#include "gd32e23x.h"

// pw_state: 0: -> power down, 1: Power  up
void bsp_fsv9563inf_PWN_set(uint8_t pw_state)
{
  bsp_api_gpio_set(RF_PWN, pw_state);
}

void bsp_gd32e23xx_fsv9563inf_init(void)
{
  bsp_api_gpio_Pin_Init(RF_SS);
  bsp_api_gpio_Pin_Init(RF_CLK);
  bsp_api_gpio_Pin_Init(RF_MOSI);
  bsp_api_gpio_Pin_Init(RF_MISO);
  bsp_api_gpio_Pin_Init(RF_IRQ);
  bsp_api_gpio_Pin_Init(RF_SEL0);
  bsp_api_gpio_Pin_Init(RF_SEL1);
  bsp_api_gpio_Pin_Init(RF_PWN);
  // CONFIG SPI
  {
    /* enable peripheral clock */
    rcu_periph_clock_enable(BSP_RF_GPIO1_CLK);
    rcu_periph_clock_enable(BSP_RF_GPIO2_CLK);
    rcu_periph_clock_enable(BSP_RF_SPI_CLK);
  }
  { /* GPIO */
    /* configure SPI0 GPIO: SCK/PA5, MISO/PA6, MOSI/PA7 */
    gpio_af_set(BSP_RF_PORT, BSP_RF_AF_GPIO, BSP_RF_CLK_PIN | BSP_RF_MISO_PIN | BSP_RF_MOSI_PIN);
    gpio_mode_set(BSP_RF_PORT, GPIO_MODE_AF, GPIO_PUPD_NONE, BSP_RF_CLK_PIN | BSP_RF_MISO_PIN | BSP_RF_MOSI_PIN);
    gpio_output_options_set(BSP_RF_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_50MHZ, BSP_RF_CLK_PIN | BSP_RF_MISO_PIN | BSP_RF_MOSI_PIN);
  }
  { /* SPI */
    spi_parameter_struct spi_init_struct;
    /* deinitilize SPI and the parameters */
    spi_i2s_deinit(BSP_RF_SPI0_IDX);
    spi_struct_para_init(&spi_init_struct);

    /* configure SPI0 parameter */
    spi_init_struct.trans_mode = SPI_TRANSMODE_FULLDUPLEX;
    spi_init_struct.device_mode = SPI_MASTER;
    spi_init_struct.frame_size = SPI_FRAMESIZE_8BIT;
    spi_init_struct.clock_polarity_phase = SPI_CK_PL_HIGH_PH_2EDGE;
    spi_init_struct.nss = SPI_NSS_SOFT;
    spi_init_struct.prescale = SPI_PSC_4; 
    spi_init_struct.endian = SPI_ENDIAN_MSB;
    spi_init(BSP_RF_SPI0_IDX, &spi_init_struct);

    spi_enable(BSP_RF_SPI0_IDX);
    bsp_api_gpio_set(RF_SEL0, 0);
    bsp_api_gpio_set(RF_SEL1, 1);
  }
}

uint8_t bsp_gd32e23xx_spi_WriteByte(uint8_t byte)
{
  while (RESET == spi_i2s_flag_get(BSP_RF_SPI0_IDX, SPI_FLAG_TBE))
    ;
  spi_i2s_data_transmit(BSP_RF_SPI0_IDX, byte);

  while (RESET == spi_i2s_flag_get(BSP_RF_SPI0_IDX, SPI_FLAG_RBNE))
    ;
  return spi_i2s_data_receive(BSP_RF_SPI0_IDX);
}

uint8_t bsp_gd32e23xx_spi_WriteReg(uint8_t RegAddr, uint8_t *pBuffer)
{
  bsp_api_gpio_set(RF_SS, 0);

  bsp_gd32e23xx_spi_WriteByte(RegAddr << 1);
  bsp_gd32e23xx_spi_WriteByte(*pBuffer);

  bsp_api_gpio_set(RF_SS, 1);
  return 1;
}

uint8_t bsp_gd32e23xx_spi_ReadByte(uint8_t RegAddr, uint8_t *pBuffer)
{
  bsp_api_gpio_set(RF_SS, 0);

  bsp_gd32e23xx_spi_WriteByte((RegAddr << 1) | 0x01);

  *pBuffer = bsp_gd32e23xx_spi_WriteByte(0x00);

  bsp_api_gpio_set(RF_SS, 1);

  return 1;
}
