#ifndef _BSP_
#define _BSP_

#include "bsp_uart.h"
#include "bsp_tm.h"

#define BSP_WD_Clear() set_WDCLR
#define BSP_SW_RESET bsp_software_reset

// Tools
#include "general_tools.h"

// Debug
#define USE_DEBUG_INFO_PRINTF
#if defined(USE_DEBUG_INFO_PRINTF)
#define DebugInfoPrintf printf
#define US_sprintf sprintf
#endif
#define DebugInfoString bsp_DB9_send_data    // UART1
#define DebugInfoString0 bsp_RS232_send_data // UART0
// Global variables

#endif