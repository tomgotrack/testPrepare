#ifndef __Bsp_UART_H
#define __Bsp_UART_H
#include "stdint.h"

#define RS232_RCV_BUFFER_SIZE   1280
#define DB9_RCV_BUFFER_SIZE     256

#define BSP_URT_RS232_GPIO_CLK          RCU_GPIOA
#define BSP_URT_RS232_DMA_CLK           RCU_DMA
#define BSP_URT_RS232_USART_CLK         RCU_USART1
#define BSP_URT_RS232_TX_DMA_CHANNEL    DMA_CH3
#define BSP_URT_RS232_RX_DMA_CHANNEL    DMA_CH4
#define BSP_URT_RS232_COM               USART1
#define BSP_URT_RS232_PORT              GPIOA
#define BSP_URT_RS232_TX                GPIO_PIN_2
#define BSP_URT_RS232_RX                GPIO_PIN_3
#define BSP_URT_RS232_AF_GPIO           GPIO_AF_1

#define BSP_URT_DB9_GPIO_CLK            RCU_GPIOA
#define BSP_URT_DB9_DMA_CLK             RCU_DMA
#define BSP_URT_DB9_USART_CLK           RCU_USART0
#define BSP_URT_DB9_TX_DMA_CHANNEL      DMA_CH1
#define BSP_URT_DB9_RX_DMA_CHANNEL      DMA_CH2
#define BSP_URT_DB9_COM                 USART0
#define BSP_URT_DB9_PORT                GPIOA
#define BSP_URT_DB9_TX                  GPIO_PIN_9
#define BSP_URT_DB9_RX                  GPIO_PIN_10
#define BSP_URT_DB9_AF_GPIO             GPIO_AF_1

#define BSP_RAM2RAM_DMA_CHANNEL         DMA_CH0

#define BSP_URT_DB9_IDLE_IRQn           USART0_IRQn
#define BSP_URT_DB9_IDLE_IRQHandler     USART0_IRQHandler
#define BSP_URT_RS232_FULL_IRQn         DMA_Channel3_4_IRQn
#define BSP_URT_RS232_FULL_IRQHandler   DMA_Channel3_4_IRQHandler
#define BSP_URT_DB9_FULL_IRQn           DMA_Channel1_2_IRQn
#define BSP_URT_DB9_FULL_IRQHandler     DMA_Channel1_2_IRQHandler
#define BSP_RAM2RAM_IRQHandler          DMA_Channel0_IRQHandler
#define BSP_URT_RS232_IDLE_IRQn         USART1_IRQn
#define BSP_URT_RS232_IDLE_IRQHandler   USART1_IRQHandler
#define BSP_EXTI_BUTTON_IRQHandler      EXTI0_1_IRQHandler

extern uint8_t RS232_rx[RS232_RCV_BUFFER_SIZE];
extern uint32_t RS232_rx_cnt;
extern uint32_t RS232_rx_wait;

extern uint8_t DB9_rx[DB9_RCV_BUFFER_SIZE];
extern uint32_t DB9_rx_cnt;
extern uint32_t DB9_rx_wait;
// RS232
void bsp_RS232_send_char(uint8_t bytes);
void bsp_RS232_send_data(const void *data, uint32_t length);
void bsp_RS232_wait_data(uint32_t tick);
void bsp_RS232_open(uint32_t u32Baudrate);
void bsp_RS232_reset_data(void);
void bsp_RS232_sending_complete(void);
// DB9
void bsp_DB9_reset_data(void);
void bsp_DB9_open(uint32_t u32Baudrate);
void bsp_api_DB9_send_data(uint8_t *str, uint8_t len);
void bsp_DB9_send_data(const void *data, uint32_t length);
void bsp_DB9_sending_complete(void);
#endif
