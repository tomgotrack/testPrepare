#include "gd32e23x.h"
#include <stdio.h>
#include "bsp_handle_led.h"
#include "bsp_handle_buzzer.h"
#include "bsp_handle_button.h"
#include "bsp_flash.h"

#include "RFID_reader_app_common.h"
#include "RFID_reader_driv.h"
#include "RFID_reader_app_config.h"

static uint32_t tick_time = 0;
static uint32_t slot_time_1hz = 0;
static uint32_t slot_time_10hz = 0;
static uint32_t slot_time_100hz = 0;
static uint32_t slot_time_1000hz = 0;

// notice: pool_size >= sizeof(frame_ring_buffer_t)  + ring_size * (sizeof(uint8_t*) + sizeof(uint32_t)) + ring_size * frame_size;
static uint8_t rs232_pool[3880] = {0};
frame_ring_buffer_t *rs232_ring_buffer;
static uint8_t db9_pool[544] = {0};
frame_ring_buffer_t *db9_ring_buffer;

int main(void)
{
  bsp_enable_watchdog();
  bsp_systick_enable(1000);
  RFID_reader_app_common_init();
  Rfid_ReaderConfig(1);
  bsp_api_config_EXTI_PIN(BUTTON);
  rs232_ring_buffer = ring_buffer_create(3, RS232_RCV_BUFFER_SIZE, rs232_pool, sizeof(rs232_pool));
  db9_ring_buffer = ring_buffer_create(2, DB9_RCV_BUFFER_SIZE, db9_pool, sizeof(db9_pool));
  led_effect_init();
  while (bsp_handle_startup_led_effect() != 1)
  {
    bsp_watchdog_clear();
  }
  bsp_gd32_lock_chip();
  RFID_reader_app_introduction();
  RFID_reader_db9_communication_idd();
  while (1)
  {
    tick_time = bsp_systick_get();

    if ((slot_time_1000hz + 1) <= tick_time)
    {
      bsp_handle_gpio_led_handler();
      bsp_pwm_buzzer_handler();
      bsp_handle_button();

      slot_time_1000hz = tick_time;
    }

    if ((slot_time_100hz + 10) <= tick_time)
    {
      Rfid_Reader_Handler(10);
      RFID_reader_rs232cmd_handle();
      if (rs232_ring_buffer->frame_count > 0)
      {

        uint8_t tail_index = (rs232_ring_buffer->frame_head + rs232_ring_buffer->ring_size - rs232_ring_buffer->frame_count) % rs232_ring_buffer->ring_size;

        RFID_reader_general_cmd_adding(0, rs232_ring_buffer->frame_ring[tail_index], rs232_ring_buffer->frame_lengths[tail_index]);
        bsp_DB9_send_data(rs232_ring_buffer->frame_ring[tail_index], rs232_ring_buffer->frame_lengths[tail_index]);
        rs232_ring_buffer->frame_count--;
      }
      if (db9_ring_buffer->frame_count > 0)
      {
        uint8_t tail_index = (db9_ring_buffer->frame_head + db9_ring_buffer->ring_size - db9_ring_buffer->frame_count) % db9_ring_buffer->ring_size;
        bsp_RS232_send_data(db9_ring_buffer->frame_ring[tail_index], db9_ring_buffer->frame_lengths[tail_index]);
        db9_ring_buffer->frame_count--;
      }

      slot_time_100hz = tick_time;
    }

    if ((slot_time_10hz + 100) <= tick_time)
    {
      RFID_reader_QCVN31_RS232_sending_data();
      slot_time_10hz = tick_time;
    }

    if ((slot_time_1hz + 1000) <= tick_time)
    {
      bsp_watchdog_clear();
      slot_time_1hz = tick_time;
    }
  }
}

#ifdef GD_ECLIPSE_GCC
/* retarget the C library printf function to the USART, in Eclipse GCC environment */
int __io_putchar(int ch)
{
  usart_data_transmit(EVAL_COM, (uint8_t)ch);
  while (RESET == usart_flag_get(EVAL_COM, USART_FLAG_TBE))
    ;
  return ch;
}
#else
/* retarget the C library printf function to the USART */
int fputc(int ch, FILE *f)
{
  usart_data_transmit(USART0, (uint8_t)ch);
  while (RESET == usart_flag_get(USART0, USART_FLAG_TBE))
    ;

  return ch;
}
#endif /* GD_ECLIPSE_GCC */
