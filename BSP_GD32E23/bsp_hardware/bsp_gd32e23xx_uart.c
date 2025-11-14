#include "gd32e23x.h"
#include "bsp_uart.h"
#include <stdio.h>
#define USART0_TDATA_ADDRESS ((uint32_t)&USART_TDATA(USART0))
#define USART0_RDATA_ADDRESS ((uint32_t)&USART_RDATA(USART0))
#define USART1_TDATA_ADDRESS ((uint32_t)&USART_TDATA(USART1))
#define USART1_RDATA_ADDRESS ((uint32_t)&USART_RDATA(USART1))

#define ARRAYNUM(arr_nanme) (uint32_t)(sizeof(arr_nanme) / sizeof(*(arr_nanme)))
uint8_t RS232_rx[RS232_RCV_BUFFER_SIZE];
uint32_t RS232_rx_cnt = 0;
uint32_t RS232_rx_wait = 0;
extern uint8_t delete_data_flag;

uint8_t DB9_rx[DB9_RCV_BUFFER_SIZE] = {0};
uint32_t DB9_rx_cnt = 0;
uint32_t DB9_rx_wait = 0;

static __IO FlagStatus g_usart0_transfer_busy = RESET; // test
static __IO FlagStatus g_usart1_transfer_busy = RESET;

// usart1 PA2 PA3 AF1
void bsp_RS232_open(uint32_t u32Baudrate)
{
  dma_parameter_struct dma_init_struct = {0};

  /* Enable clocks cho DMA, GPIOA và USART0 */
  rcu_periph_clock_enable(BSP_URT_RS232_DMA_CLK);
  rcu_periph_clock_enable(BSP_URT_RS232_GPIO_CLK);
  rcu_periph_clock_enable(BSP_URT_RS232_USART_CLK);

  gpio_af_set(BSP_URT_RS232_PORT, BSP_URT_RS232_AF_GPIO, BSP_URT_RS232_TX | BSP_URT_RS232_RX);
  gpio_mode_set(BSP_URT_RS232_PORT, GPIO_MODE_AF, GPIO_PUPD_PULLUP, BSP_URT_RS232_TX | BSP_URT_RS232_RX);
  gpio_output_options_set(BSP_URT_RS232_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_10MHZ, BSP_URT_RS232_TX | BSP_URT_RS232_RX);

  usart_deinit(BSP_URT_RS232_COM);
  usart_baudrate_set(BSP_URT_RS232_COM, u32Baudrate);
  usart_receive_config(BSP_URT_RS232_COM, USART_RECEIVE_ENABLE);
  usart_transmit_config(BSP_URT_RS232_COM, USART_TRANSMIT_ENABLE);
  usart_enable(BSP_URT_RS232_COM);

  nvic_irq_enable(BSP_URT_RS232_FULL_IRQn, 1);
  // DMA_TX
  dma_deinit(BSP_URT_RS232_TX_DMA_CHANNEL);
  dma_struct_para_init(&dma_init_struct);
  dma_init_struct.direction = DMA_MEMORY_TO_PERIPHERAL;
  dma_init_struct.memory_inc = DMA_MEMORY_INCREASE_ENABLE;
  dma_init_struct.memory_width = DMA_MEMORY_WIDTH_8BIT;
  dma_init_struct.periph_addr = USART1_TDATA_ADDRESS;
  dma_init_struct.periph_inc = DMA_PERIPH_INCREASE_DISABLE;
  dma_init_struct.periph_width = DMA_PERIPHERAL_WIDTH_8BIT;
  dma_init_struct.priority = DMA_PRIORITY_ULTRA_HIGH;
  dma_init(BSP_URT_RS232_TX_DMA_CHANNEL, &dma_init_struct);
  dma_circulation_disable(BSP_URT_RS232_TX_DMA_CHANNEL);
  dma_memory_to_memory_disable(BSP_URT_RS232_TX_DMA_CHANNEL);
  dma_interrupt_enable(BSP_URT_RS232_TX_DMA_CHANNEL, DMA_INT_FTF);
  // DMA_RX
  dma_deinit(BSP_URT_RS232_RX_DMA_CHANNEL);
  dma_struct_para_init(&dma_init_struct);
  dma_init_struct.direction = DMA_PERIPHERAL_TO_MEMORY;
  dma_init_struct.memory_addr = (uint32_t)RS232_rx;
  dma_init_struct.memory_inc = DMA_MEMORY_INCREASE_ENABLE;
  dma_init_struct.memory_width = DMA_MEMORY_WIDTH_8BIT;
  dma_init_struct.number = RS232_RCV_BUFFER_SIZE;
  dma_init_struct.periph_addr = USART1_RDATA_ADDRESS;
  dma_init_struct.periph_inc = DMA_PERIPH_INCREASE_DISABLE;
  dma_init_struct.periph_width = DMA_PERIPHERAL_WIDTH_8BIT;
  dma_init_struct.priority = DMA_PRIORITY_ULTRA_HIGH;
  dma_init(BSP_URT_RS232_RX_DMA_CHANNEL, &dma_init_struct);
  dma_circulation_enable(BSP_URT_RS232_RX_DMA_CHANNEL);
  dma_memory_to_memory_disable(BSP_URT_RS232_RX_DMA_CHANNEL);
  dma_interrupt_enable(BSP_URT_RS232_RX_DMA_CHANNEL, DMA_INT_FTF);
  dma_channel_enable(BSP_URT_RS232_RX_DMA_CHANNEL);
  dma_channel_disable(BSP_URT_RS232_TX_DMA_CHANNEL);
  usart_dma_receive_config(BSP_URT_RS232_COM, USART_DENR_ENABLE);
  usart_dma_transmit_config(BSP_URT_RS232_COM, USART_DENT_ENABLE);

  // IDLE_interrupt
  usart_interrupt_enable(BSP_URT_RS232_COM, USART_INT_IDLE);
  nvic_irq_enable(BSP_URT_RS232_IDLE_IRQn, 0);
}
void bsp_RS232_send_data(const void *data, uint32_t length)
{
  while (SET == g_usart1_transfer_busy)
    ;
  dma_channel_disable(BSP_URT_RS232_TX_DMA_CHANNEL);
  dma_memory_address_config(BSP_URT_RS232_TX_DMA_CHANNEL, (uint32_t)data);
  dma_transfer_number_config(BSP_URT_RS232_TX_DMA_CHANNEL, length);
  g_usart1_transfer_busy = SET;
  dma_channel_enable(BSP_URT_RS232_TX_DMA_CHANNEL);
}
void bsp_RS232_sending_complete(void)
{
  g_usart1_transfer_busy = RESET;
}
void bsp_RS232_send_char(uint8_t data)
{
  while (RESET == usart_flag_get(BSP_URT_RS232_COM, USART_FLAG_TBE))
    ;
  usart_data_transmit(BSP_URT_RS232_COM, data);
}

void bsp_RS232_reset_data(void)
{
  uint8_t cnt = 0;
  for (cnt = 0; cnt < RS232_rx_cnt; cnt++)
  {
    RS232_rx[cnt] = 0;
  }
  RS232_rx_cnt = 0;
}
///////// DB9 ////////////////////////////////////////////////////////////////////////////////
void bsp_DB9_open(uint32_t u32Baudrate)
{
  dma_parameter_struct dma_init_struct = {0};

  /* Enable clocks cho DMA, GPIOA và USART0 */
  rcu_periph_clock_enable(BSP_URT_DB9_DMA_CLK);
  rcu_periph_clock_enable(BSP_URT_DB9_GPIO_CLK);
  rcu_periph_clock_enable(BSP_URT_DB9_USART_CLK);

  gpio_af_set(BSP_URT_DB9_PORT, BSP_URT_DB9_AF_GPIO, BSP_URT_DB9_TX | BSP_URT_DB9_RX);
  gpio_mode_set(BSP_URT_DB9_PORT, GPIO_MODE_AF, GPIO_PUPD_PULLUP, BSP_URT_DB9_TX | BSP_URT_DB9_RX);
  gpio_output_options_set(BSP_URT_DB9_PORT, GPIO_OTYPE_PP, GPIO_OSPEED_10MHZ, BSP_URT_DB9_TX | BSP_URT_DB9_RX);

  usart_deinit(BSP_URT_DB9_COM);
  usart_baudrate_set(BSP_URT_DB9_COM, u32Baudrate);
  usart_receive_config(BSP_URT_DB9_COM, USART_RECEIVE_ENABLE);
  usart_transmit_config(BSP_URT_DB9_COM, USART_TRANSMIT_ENABLE);
  usart_enable(BSP_URT_DB9_COM);

  nvic_irq_enable(BSP_URT_DB9_FULL_IRQn, 0);
  // DMA_TX
  dma_deinit(BSP_URT_DB9_TX_DMA_CHANNEL);
  dma_struct_para_init(&dma_init_struct);
  dma_init_struct.direction = DMA_MEMORY_TO_PERIPHERAL;
  //  dma_init_struct.memory_addr     = (uint32_t)txbuffer;
  dma_init_struct.memory_inc = DMA_MEMORY_INCREASE_ENABLE;
  dma_init_struct.memory_width = DMA_MEMORY_WIDTH_8BIT;
  //  dma_init_struct.number          = ARRAYNUM(txbuffer);
  dma_init_struct.periph_addr = USART0_TDATA_ADDRESS;
  dma_init_struct.periph_inc = DMA_PERIPH_INCREASE_DISABLE;
  dma_init_struct.periph_width = DMA_PERIPHERAL_WIDTH_8BIT;
  dma_init_struct.priority = DMA_PRIORITY_ULTRA_HIGH;
  dma_init(BSP_URT_DB9_TX_DMA_CHANNEL, &dma_init_struct);
  dma_circulation_disable(BSP_URT_DB9_TX_DMA_CHANNEL);
  dma_memory_to_memory_disable(BSP_URT_DB9_TX_DMA_CHANNEL);
  dma_interrupt_enable(BSP_URT_DB9_TX_DMA_CHANNEL, DMA_INT_FTF);
  // DMA_RX
  dma_deinit(BSP_URT_DB9_RX_DMA_CHANNEL);
  dma_struct_para_init(&dma_init_struct);
  dma_init_struct.direction = DMA_PERIPHERAL_TO_MEMORY;
  dma_init_struct.memory_addr = (uint32_t)DB9_rx;
  dma_init_struct.memory_inc = DMA_MEMORY_INCREASE_ENABLE;
  dma_init_struct.memory_width = DMA_MEMORY_WIDTH_8BIT;
  dma_init_struct.number = 256;
  dma_init_struct.periph_addr = USART0_RDATA_ADDRESS;
  dma_init_struct.periph_inc = DMA_PERIPH_INCREASE_DISABLE;
  dma_init_struct.periph_width = DMA_PERIPHERAL_WIDTH_8BIT;
  dma_init_struct.priority = DMA_PRIORITY_ULTRA_HIGH;
  dma_init(BSP_URT_DB9_RX_DMA_CHANNEL, &dma_init_struct);
  dma_circulation_enable(BSP_URT_DB9_RX_DMA_CHANNEL);
  dma_memory_to_memory_disable(BSP_URT_DB9_RX_DMA_CHANNEL);
  dma_interrupt_enable(BSP_URT_DB9_RX_DMA_CHANNEL, DMA_INT_FTF);
  dma_channel_enable(BSP_URT_DB9_RX_DMA_CHANNEL);
  dma_channel_disable(BSP_URT_DB9_TX_DMA_CHANNEL);
  usart_dma_receive_config(USART0, USART_DENR_ENABLE);
  usart_dma_transmit_config(USART0, USART_DENT_ENABLE);

  // idle_interrupt
  usart_interrupt_enable(USART0, USART_INT_IDLE);
  nvic_irq_enable(BSP_URT_DB9_IDLE_IRQn, 0);
}
void bsp_DB9_send_data(const void *data, uint32_t length)
{
  while (SET == g_usart0_transfer_busy)
    ;
  dma_channel_disable(BSP_URT_DB9_TX_DMA_CHANNEL);
  dma_memory_address_config(BSP_URT_DB9_TX_DMA_CHANNEL, (uint32_t)data);
  dma_transfer_number_config(BSP_URT_DB9_TX_DMA_CHANNEL, length);

  g_usart0_transfer_busy = SET;
  dma_channel_enable(BSP_URT_DB9_TX_DMA_CHANNEL);
}
void bsp_DB9_sending_complete(void)
{
  g_usart0_transfer_busy = RESET;
}
void bsp_DB9_reset_data(void)
{
  if (g_usart1_transfer_busy != RESET)
    return;
  uint8_t cnt = 0;
  for (cnt = 0; cnt < DB9_rx_cnt; cnt++)
  {
    DB9_rx[cnt] = 0;
  }
  DB9_rx_cnt = 0;
  delete_data_flag = 1;
}
