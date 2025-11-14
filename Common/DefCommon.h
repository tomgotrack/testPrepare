/**
 ******************************************************************************
 * @file    DefCommon.h
 * @author  MCD Application Team
 * @version V1.0.1
 * @date    05-Feb-2014
 * @brief   This file contains definitions for STM32F407_TGgen2 board's hardware resources.
 ******************************************************************************
 * @attention
 *
 *
 *
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __DEFCOMMON_H
#define __DEFCOMMON_H

#ifdef __cplusplus
extern "C"
{
#endif

#define LITTLE_ENDIAN 0
#define BIG_ENDIAN 1
#define BYTE_ORDRING LITTLE_ENDIAN

/* Includes ------------------------------------------------------------------*/
#include "stdio.h"
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "BSP.h"



  /* Request status flag -------------------------------------------------------*/

  typedef void func_timming(uint32_t tick);
  typedef void func_void(void);
  typedef int MethodSendData(uint8_t *dat, uint16_t numb);
  typedef void MethodSendData_def(uint8_t *dat, uint16_t numb);
  typedef void HW_Pwr_Pin_Ctrl_def(uint8_t);
  typedef void ReceiveMethod_def(uint8_t);
  typedef uint16_t IIC_LLReadWrite_def(uint8_t DeviceAddr, uint8_t RegAddr, uint8_t *pBuffer, uint16_t NumByteToRead);


  typedef struct
  {
    char *rev;
    char *buildExtra;
    char *buildDate;
  } revision_def;
  typedef enum
  {
    //    8: DATA_REJECTED
    COMM_DATA_NOT_MATCH = 8,
    //    7: disable
    COMM_DISABLED = 7,
    //    6: forced reset
    COMM_FORCED_RESET = 6,
    //    5: stop temporarily
    COMM_TEMPO_STOPPED = 5,
    //    4: connection fault
    COMM_FAULT = 4,
    //    3: packet incorrect
    COMM_PACKET_INCORR = 3,
    //    2: CS incorrect
    COMM_CS_INCORR = 2,
    //    1: power save/sleep
    COMM_POWER_SAVE = 1,
    //    0: OK
    COMM_OK = 0
  } comm_stat_def;

  typedef enum
  {
    MOD_START = 0,
    MOD_STOP = 1,
    MOD_CHECK = 2
  } start_stop_module_def;
  /************************************** relative to Driver************************************/
  // Rfid_Cmd_def
  typedef struct
  {
    uint16_t StartBlock;
    uint16_t nmbBlock;
    int16_t MemorySize;
    uint8_t *UID;
    uint8_t *Data;
    int8_t cmd;
    uint8_t DSFID;
    uint8_t AFI;
    int8_t bufCmd;
    uint8_t state;
  } Rfid_Cmd_def;

  // DriverTag_def
  typedef struct
  {
    uint8_t DriverTag[8];
    uint8_t _NULL0;
    uint8_t DriverLicense[15];
    uint8_t crc_0;
    uint8_t DriverName[43];
    uint8_t crc_1;
    uint8_t datstat;
  } DriverTag_def;
#ifdef __cplusplus
}
#endif

/**
 * @}
 */
#endif /* __DEFCOMMON_H */
  /****END OF FILE****/
