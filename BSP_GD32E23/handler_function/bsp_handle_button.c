#include "bsp_handle_button.h"
#include <stdio.h>
#include "bsp_uart.h"
#include "string.h"

uint32_t t_on = 0;
extern uint8_t handle_button_flag;

void bsp_handle_button(void)
{
  if (handle_button_flag == 0)
    return;

  char buf[50];
  sprintf(buf, "button,active,%u#", t_on);
  bsp_RS232_send_data(buf, strlen(buf));
  handle_button_flag = 0;
}
