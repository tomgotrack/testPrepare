/*
 * File: RFID_reader_app_common.c
 * Author: R&D team-GoTrack
 * Date: 22/04/2024.
 * Description: Thư viện chung phục vụ chương trình đọc thẻ RFID dùng N76Exx
 *********************************************************************************************************
 */

#ifndef _RFID_READER_APP_COMMON_
#define _RFID_READER_APP_COMMON_
#include "stdint.h"

uint8_t bsp_gd32e23xx_debug_rfid(void);
void Driver_Change_Event(void);
void RFID_reader_app_common_init(void);
void RFID_reader_QCVN31_RS232_receiving_data(void);
void RFID_reader_QCVN31_RS232_sending_data(void);
void RFID_reader_QCVN31_DB9_receiving_data(void);

typedef void (*RFID_reader_rw_process_cb_def)(uint8_t buff_def[], uint16_t leng);
void Rfid_Reader_Read_Done_Register_cb(RFID_reader_rw_process_cb_def afterRead_process);
void Rfid_Reader_read_complete(uint8_t *buf, uint16_t leng);
void RFID_reader_app_introduction(void);
int16_t general_cmd_handle(char *general_cmd_ptr, uint16_t ln);
 uint8_t RFID_reader_general_cmd_adding(uint8_t srcidx, uint8_t *data_bufer, uint32_t len);
void RFID_reader_rs232cmd_handle(void);
void RFID_reader_db9_communication_idd(void);
#endif
