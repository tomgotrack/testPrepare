/**
 ******************************************************************************
 * @file    RFID_reader_driv.h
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
#ifndef __RFID_READER_DRIV_H
#define __RFID_READER_DRIV_H

#ifdef __cplusplus
extern "C"
{
#endif

  /* Includes ------------------------------------------------------------------*/

#if defined(RFID_IC_CR95HF_SEL)
#include "StCr95HF_device.h"
#else
#include "fsv9563_device.h"
#endif
// rfid cmd
#define RFID_WRITE_READ_DATA_OK 01     // th�ng b�o qu� tr�nh ghi th�nh c�ng
#define RFID_WRITE_DATA_LOCKED_CARD 02 // the bi khoa
#define RFID_NOCARD 03                 // khong nhan the
#define RFID_READ_DATA_FAILED 05       // th�ng b�o qu� tr�nh doc ko thanh con
#define RFID_UNKNOW 04                 // loi kh�c khong xac dinh

#define RFID_OP_NOTHING (-1)
#define RFID_OP_READ 1
#define RFID_OP_WRITE 0

#define RFID_MON_OFF -1
#define RFID_MON_READ 1
#define RFID_MON_WRITE 0
#define RFID_MON_ALL 2
  typedef struct
  {
    uint8_t enable;
    uint8_t comm_status;
    DriverTag_def *qcvn31;
  } rfid_reader_def;

  typedef enum
  {
    RFID_CARD_NOT_READY = 0,
    RFID_CARD_AVAIIALBLE = 1
  } rfid_detect_stat;

  typedef int16_t RfidTagControl_def(Rfid_Cmd_def *Rfid_Cmd);
  // typedef uint8_t *RfidTagRead_def(Rfid_Cmd_def *Rfid_Cmd);

  extern ReceiveMethod_def *Rfid_ReaderReceiver;
  extern func_timming *Rfid_ReaderTimeout;
  rfid_reader_def *Rfid_Reader_MsgData_get(void);
  rfid_reader_def *Rfid_ReaderConfig(uint8_t nstate);
  uint8_t Rfid_Reader_Comm_stat(void);
  void Rfid_ReaderUninstall(void);
  void Rfid_ReaderReInstall(void);
  uint16_t Rfid_Reader_Read_op(uint8_t *buf, uint16_t leng, uint16_t blockNumbStart);
  uint16_t Rfid_Reader_Write_op(uint8_t *buf, uint16_t leng, uint16_t blockNumbStart);
  uint16_t Rfid_Reader_WriteDriverLicense(uint8_t *buf);
  uint16_t Rfid_Reader_WriteDriverName(uint8_t *buf);
  void Rfid_Reader_Monitor(int8_t i);
  uint8_t Rfid_Reader_Running_stat(void);
  uint8_t Rfid_Reader_Handler(uint32_t tick);
  uint8_t Rfid_Reader_Handler_ex(uint32_t tick);

  uint8_t Rfid_Reader_startstop(start_stop_module_def op);
  int8_t Rfid_Reader_Simulate_Swiping(char *drv_tag, char *drv_name, char *drv_lic);
  rfid_detect_stat Rfid_Reader_CardInfield_stat(void);
#ifdef __cplusplus
}
#endif

/**
 * @}
 */
#endif /* __DRIVERTAGINTERFACE_H */
/****END OF FILE****/
