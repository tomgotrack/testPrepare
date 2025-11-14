/**
 ******************************************************************************
 * @file    fsv9563_device.c
 * @author  MCD Application Team
 * @version V1.0
 * @date    20-Oct-2023
 * @brief
 *          RevA from
 ******************************************************************************
 * @attention
 *
 *
 *
 ******************************************************************************
 */

/* Includes ------------------------------------------------------------------*/
#include "fsv9563_device.h"
#include "bsp_tm.h"

// #define USING_TAG_DETECTION
#ifdef USING_TAG_DETECTION
#define USING_CALIBRATION_TAG_DETECTION
#endif

static uint8_t *DetectTag;
static uint8_t SentCMD = 0;

static uint16_t IinventoryPolling_interval = 50;
static int8_t MonitorProcess = -1;

#define FSV_RFID_IDLE_CMD 0
#define FSV_RFID_SET_PROTOCOL_CMD 1
#define FSV_RFID_REQUEST_INVENTORY_CMD 2
#define FSV_RFID_READ_BLOCK_CMD 3
#define FSV_RFID_WRITE_BLOCK_CMD 4
#define FSV_RFID_ECHO_CMD 5

typedef enum
{
  POLLING_CARD_STATE = 0,
  POLLING_PROCES_RESPONSE = 1,
  POLLING_CMD_ISSUE = 2
} POLLING_ENUM;

#define RFID_MONITORx

static uint8_t communicationstate = 0;
static HW_Pwr_Pin_Ctrl_def *HW_Pwr_PinCtrl;
static fsv9563_iic_rw_def *fsv_iic_read;
static fsv9563_iic_rw_def *fsv_iic_write;

#define FSV9563_READ_REGISTER_FLAG_OP_ERROR (-3)
#define FSV9563_READ_REGISTER_FLAG_OP_INPROG (-2)
#define FSV9563_READ_REGISTER_FLAG_OP_REQUEST (-1)
#define FSV9563_READ_REGISTER_FLAG_OP_RESET (0)
#define FSV9563_READ_REGISTER_FLAG_OP_SUCCESS (1)
uint8_t FSV9563_ReadReg(uint8_t add_reg);
void FSV9563_WriteReg(uint8_t add_reg, uint8_t reg_data);

void fsv9563_device_config(fsv9563_iic_rw_def *fsviic_rw_fnc[], HW_Pwr_Pin_Ctrl_def *hReset, uint8_t *tagdetect)
{
  fsv_iic_read = (fsviic_rw_fnc[0]);
  fsv_iic_write = (fsviic_rw_fnc[1]);
  DetectTag = tagdetect;
  HW_Pwr_PinCtrl = hReset;
  return;
}

void FSV9563_WriteReg(uint8_t add_reg, uint8_t reg_data)
{
  fsv_iic_write(add_reg, &reg_data);
}
uint8_t FSV9563_ReadReg(uint8_t add_reg)
{
  uint8_t reg_dat = 0;
  fsv_iic_read(add_reg, &reg_dat);
  return reg_dat;
}

void FSV9563_SetBitMask(uint8_t reg, uint8_t mask)
{
  uint8_t tmp = 0;
  tmp = FSV9563_ReadReg(reg);
  FSV9563_WriteReg(reg, tmp | mask);
}
/*

  None-Blocking processes
  return value: = 0: work done, = 1: work in progress, < 0: done with an error

 */
#define FSV9563_ISO15693_PROTOCOL_TX 0x0A
#define FSV9563_ISO15693_PROTOCOL_RX 0x0A
int8_t FSV9563_PcdComTransceive(struct TranSciveBuffer *pi)
{
  static uint8_t comtrans_step = 0, comtrans_step_cap = 0x0f;
  static uint32_t comtrans_time = 0;

  int8_t comtrans_res = 1;
  uint8_t reg_res = 0, temp = 0, lastBits = 0; // reg0,
  uint8_t errReg = 0, i = 0;

  if (comtrans_step_cap != comtrans_step)
  {
    // if ((MonitorProcess == FSV_RFID_MON_ALL))
    // DebugInfoPrintf("-->FSV9563_PcdComTransceive stat: %d -> %d\n", comtrans_step_cap, comtrans_step);
    comtrans_step_cap = comtrans_step;
  }

  switch (comtrans_step)
  {
  case 0:
    // Terminate any running command.
    FSV9563_WriteReg(rRegCommand, FSV9563_Idle);
    FSV9563_SetBitMask(rRegFIFOControl, 0x10); // Flush_FiFo
    // Clear all IRQ 0,1 flags
    FSV9563_WriteReg(rRegIRQ0, 0x7F);
    FSV9563_WriteReg(rRegIRQ1, 0x7F);

    for (i = 0; i < pi->Length; i++)
      FSV9563_WriteReg(rRegFIFOData, pi->Data[i]);
    // Idle interrupt(Command terminated), FSV9563_BIT_IDLEIRQ=0x10
    FSV9563_WriteReg(rRegIRQ0En, 0x18); // IdleIRQEn,TxIRQEn
    FSV9563_WriteReg(rRegIRQ1En, 0x42); // Global IRQ,Timer1IRQEn
    //>  Start FSV9563 command "Transcieve"=0x07. Activate Rx after Tx finishes.
    FSV9563_WriteReg(rRegCommand, pi->Command); // FSV9563_Transceive
    comtrans_time = bsp_systick_get();
    comtrans_step = 1;
  // continue to next step
  case 1:
    reg_res = FSV9563_ReadReg(rRegIRQ1); // 07h //wait for TxIRQ
    if ((reg_res & 0x40))
    {
      comtrans_step = 2;
      // continue to next step
      // if ((MonitorProcess == FSV_RFID_MON_ALL))
      // DebugInfoPrintf("-->FSV9563_PcdComTransceive stat: 1 -> %d\n", comtrans_step_cap = comtrans_step);
    }
    else
    {
      if (bsp_systick_get() - comtrans_time >= 5000)
      {
        comtrans_res = MI_ERR;
        comtrans_step = 0;
      }
      break;
    }

  case 2:
    if (pi->Command == FSV9563_Transceive)
    {
      FSV9563_WriteReg(rRegIRQ0En, 0x54); // HiAlertIRQEN,IdleIRQEn,RxIRQEn
      FSV9563_WriteReg(rRegIRQ1En, 0x42); // Global IRQ,Timer1IRQEn

      comtrans_time = bsp_systick_get();
      comtrans_step = 3;
      reg_res = 0;
      // continue to next step
      // if ((MonitorProcess == FSV_RFID_MON_ALL))
      // DebugInfoPrintf("-->FSV9563_PcdComTransceive stat: 2 -> %d\n", comtrans_step_cap = comtrans_step);
    }
    else
    {
      comtrans_res = MI_ERR;
      comtrans_step = 0;
      break;
    }
  case 3:
    // wating
    if (bsp_systick_get() - comtrans_time < 1)
      ;
    else
    {
      comtrans_time = bsp_systick_get();
      comtrans_step = 4;
    }
    break;

  case 4:
    reg_res = FSV9563_ReadReg(rRegIRQ1); // 07h //wait for TxIRQ
    if ((reg_res & 0x40))                // GlobalIrq 0x63,0x61
    {
      comtrans_res = MI_OK;
    }
    else
    {
      if (bsp_systick_get() - comtrans_time >= 40000)
      {
        comtrans_res = MI_ERR;
      }
      else
        break;
    }

    FSV9563_WriteReg(rRegIRQ0En, 0);
    FSV9563_WriteReg(rRegIRQ1En, 0);

    errReg = FSV9563_ReadReg(rRegError);

    if (comtrans_res == MI_ERR)
    {
      comtrans_res = MI_QUIT;
    }

    else if (reg_res & 0x02) // Timer1IRQ
    {
      comtrans_res = MI_NOTAGERR; // K vào
    }
    else if (errReg)
    { // 0Bh
      if (errReg & 0x04)
        comtrans_res = MI_COLLERR;
      else if (errReg & 0x01)
      {
        comtrans_res = MI_FRAMINGERR;
        temp = FSV9563_ReadReg(rRegFIFOLength); // 04h
        for (i = 0; i < temp; i++)
          pi->Data[i] = FSV9563_ReadReg(rRegFIFOData); // 05h
        pi->Length = temp * 8;
      }
      else
        comtrans_res = MI_ERR;
      // DebugInfoPrintf("--> ERROR %d\n", (int16_t)comtrans_res);
      if ((MonitorProcess != FSV_RFID_MON_OFF))
      {
        DebugInfoString((uint8_t *)"--> ERROR", 9);
      }
    }
    else
    {
      comtrans_res = MI_OK;

      if (pi->Command == FSV9563_Transceive)
      {

        temp = FSV9563_ReadReg(rRegFIFOLength);           // 04h
        lastBits = FSV9563_ReadReg(rRegRxBitCtrl) & 0x07; // 0ch
        if (lastBits)
        {
          pi->Length = (temp - 1) * 8 + lastBits;
        }
        else
        {
          pi->Length = temp * 8;
        }
        if (temp == 0)
          temp = 1;
        if (temp > 250)
          temp = 250; // maxlen ...

        // FSV9563_ReadArrayReg(rRegFIFOData, pi->Data, temp);

        // DebugInfoPrintf("-->[%d] ", temp);
        for (i = 0; i < temp; i++)
        {
          pi->Data[i] = FSV9563_ReadReg(rRegFIFOData);
          // DebugInfoPrintf("%x ", (uint16_t)pi->Data[i]);
        }
        // DebugInfoPrintf("\n");
      }
    }

    comtrans_step = 0;
    break;
  }

  return comtrans_res;
}
int8_t FSV9563_ISO15693_LoadProtocol(void)
{
  static uint8_t loadp_step = 0, loadp_step_cap = 0xf;
  static uint32_t loadp_time = 0;
  int8_t loadp_res = 1;
  uint8_t j, n;

  if (loadp_step_cap != loadp_step)
  {
    if ((MonitorProcess != FSV_RFID_MON_OFF))
      DebugInfoPrintf("-->FSV9563_ISO15693_LoadProtocol stat: %d -> %d\n", loadp_step_cap, loadp_step);
    loadp_step_cap = loadp_step;
  }
  switch (loadp_step)
  {
  case 0:
    FSV9563_WriteReg(rRegCommand, FSV9563_Idle);
    FSV9563_SetBitMask(rRegFIFOControl, 0x10); // FlushFifo
    FSV9563_WriteReg(rRegIRQ0, 0x7F);
    FSV9563_WriteReg(rRegIRQ1, 0x7F);

    FSV9563_WriteReg(rRegFIFOData, FSV9563_ISO15693_PROTOCOL_RX);
    FSV9563_WriteReg(rRegFIFOData, FSV9563_ISO15693_PROTOCOL_TX);
    FSV9563_WriteReg(rRegCommand, FSV9563_LoadProtocol);
    loadp_time = bsp_systick_get();
    loadp_step = 1;
  // continue to next step
  case 1:
    n = FSV9563_ReadReg(rRegIRQ0);
    if (n & 0x10)
    {
      n = FSV9563_ReadReg(rRegFIFOLength);
      for (j = 0; j < n; j++)
        FSV9563_ReadReg(rRegFIFOData);
      loadp_step = 0;
      loadp_res = 0;
    }
    else if (bsp_systick_get() - loadp_time >= 10000)
    {
      // if ((MonitorProcess != FSV_RFID_MON_OFF))
      //   DebugInfoPrintf("-->Timeout!\n");
      loadp_res = MI_ERR;
      loadp_step = 0;
    }
    break;
  }
  return loadp_res;
}

int8_t FSV9563_ISO15693_PcdConfig(void)
{
  static uint8_t cfg_step = 0, cfg_step_cap = 0xf;
  int8_t cfg_res = 1;
  int8_t step_res = 0;

  if (cfg_step_cap != cfg_step)
  {
    // if ((MonitorProcess != FSV_RFID_MON_OFF))
    //   DebugInfoPrintf("-->FSV9563_ISO15693_PcdConfig stat: %d -> %d\n", cfg_step_cap, cfg_step);
    cfg_step_cap = cfg_step;
  }

  switch (cfg_step)
  {
  case 0:

    FSV9563_WriteReg(rRegT0Control, 0x98);  // Starts at the end of Tx. Stops after Rx of first data. Auto-reloaded. 13.56 MHz input clock.
    FSV9563_WriteReg(rRegT1Control, 0x92);  // Starts at the end of Tx. Stops after Rx of first data. Input clock - cascaded with Timer-0.
    FSV9563_WriteReg(rRegT2Control, 0x20);  // Timer used for LFO trimming
    FSV9563_WriteReg(rRegT2ReloadHi, 0x03); //
    FSV9563_WriteReg(rRegT2ReloadLo, 0xFF); //
    FSV9563_WriteReg(rRegT3Control, 0x00);  // Not started automatically. Not reloaded. Input clock 13.56 MHz

    FSV9563_WriteReg(rRegWaterLevel, 0xfe); // Set WaterLevel =(FIFO length -1)

    FSV9563_WriteReg(rRegRxBitCtrl, 0x80); // Received bit after collision are replaced with 1.
    FSV9563_WriteReg(rRegDrvMod, 0x89);    // Tx2Inv=1 0x80   //0x89
    FSV9563_WriteReg(rRegTxAmp, 0x04);     // 0	//0x04  //0x10
    FSV9563_WriteReg(rRegDrvCon, 0x09);    // 0x09
    FSV9563_WriteReg(rRegTxl, 0x0A);       // 0x05
    FSV9563_WriteReg(rRegRxSofD, 0x00);    //
    cfg_step = 1;
  // continue to next step
  case 1:
    step_res = FSV9563_ISO15693_LoadProtocol();
    if (step_res == 0)
    {

      FSV9563_WriteReg(rRegIRQ0En, 0);
      FSV9563_WriteReg(rRegIRQ1En, 0);

      FSV9563_WriteReg(rRegFIFOControl, 0xB0);

      FSV9563_WriteReg(rRegTxModWidth, 0x00);   // Length of the pulse modulation in carrier clks+1
      FSV9563_WriteReg(rRegTxSym10BurstLen, 0); // Symbol 1 and 0 burst lengths = 8 bits.

      FSV9563_WriteReg(rRegFrameCon, 0x0F);

      FSV9563_WriteReg(rRegRxCtrl, 0x02);      // Set Rx Baudrate 26 kBaud
      FSV9563_WriteReg(rRegRxThreshold, 0x74); // Set min-levels for Rx and phase shift  0x4e  0x5C
      FSV9563_WriteReg(rRegRcv, 0x12);
      FSV9563_WriteReg(rRegRxAna, 0x07); // 0xa 0x04

      FSV9563_WriteReg(rRegRxWait, 0x9C); // 0x8C

      FSV9563_WriteReg(rRegDrvMod, 0x81); // 0x81
      FSV9563_WriteReg(rRegStatus, 0);
      FSV9563_WriteReg(rRegDrvMod, 0x89); // 0x89
      FSV9563_WriteReg(rRegTestMode, 0xC0);
      //	FSV9563_WriteReg(rRegTestInSel,0x66);	//rx
      FSV9563_WriteReg(rRegAUX1Sel, 0x03); // I(0x03),Q(0x01);
      FSV9563_WriteReg(rRegAUX2Sel, 0x01);
      //	FSV9563_WriteReg(rReg_6E,0x23);	//VIR:SCL; 3,4,6:SDA //0x23
      //	FSV9563_WriteReg(rRegAUX1Sel,0x0A); //vref aux1
      FSV9563_WriteReg(rRegSigOut, 0x09); // RX-bit signal
      cfg_res = 0;
      cfg_step = 0;
    }
    else
    {
      if (step_res < 0)
      {
        // if ((MonitorProcess != FSV_RFID_MON_OFF))
        //   DebugInfoPrintf("-->res: %d\n", step_res);
        cfg_res = step_res;
        cfg_step = 0;
      }
    }
    break;
  }
  return cfg_res;
}
void FSV9563_ISO15693_PcdInventoryV_cmd(struct TranSciveBuffer *ComData)
{
  FSV9563_WriteReg(rRegTxCrcPreset, 0x7B);
  FSV9563_WriteReg(rRegRxCrcPreset, 0x7B);
  FSV9563_WriteReg(rRegTxDataNum, 0x08);

  FSV9563_WriteReg(rRegTXWaitCtrl, 0x88); //  TxWaitStart at the end of Rx data 0xC0
  FSV9563_WriteReg(rRegTxWaitLo, 0xA9);   // Set min.time between Rx and Tx or between two Tx   0
  // Set timeout for this command cmd. Init reload values for timers-0,1
  FSV9563_WriteReg(rRegT0ReloadHi, 0x00); // 2196/fc 0x0080
  FSV9563_WriteReg(rRegT0ReloadLo, 0x80); // 0x94
  FSV9563_WriteReg(rRegT1ReloadHi, 0x03); // 0x0232
  FSV9563_WriteReg(rRegT1ReloadLo, 0x22); // timerout ~= 10ms

  //> Send the ReqF command
  ComData->Command = FSV9563_Transceive;
  ComData->Length = 3;
  ComData->Data[0] = 0x26; // flags:NBSLOTS,no AFI
  ComData->Data[1] = 0x01; // invetory
  ComData->Data[2] = 0;    // masklen
}
void FSV9563_ReadMultiBlockV_cmd(struct TranSciveBuffer *ComData, uint8_t block_start, uint8_t block_nmb)
{
  FSV9563_WriteReg(rRegT0ReloadHi, 0x24); // 2196/fc 0x0080
  FSV9563_WriteReg(rRegT0ReloadLo, 0xEB); // 0x94
  FSV9563_WriteReg(rRegT1ReloadHi, 0x03); // 0x0232
  FSV9563_WriteReg(rRegT1ReloadLo, 0x22); // timerout ~= 10ms
  ComData->Command = FSV9563_Transceive;
  ComData->Length = 4;
  ComData->Data[0] = 0x02;          // bflag 0x12: select mode; 0x02: address mode
  ComData->Data[1] = 0x23;          // PHAL_ICODE_CMD_READ_SINGLE_BLOCK
  ComData->Data[2] = block_start;   // start block
  ComData->Data[3] = block_nmb - 1; // end block
}

void FSV9563_WriteSingleBlockV_cmd(struct TranSciveBuffer *ComData, uint8_t block, uint8_t *pDat)
{
  FSV9563_WriteReg(rRegT0ReloadHi, 0x00);
  FSV9563_WriteReg(rRegT0ReloadLo, 0x80);
  FSV9563_WriteReg(rRegT1ReloadHi, 0x08);
  FSV9563_WriteReg(rRegT1ReloadLo, 0x6E); // timerout ~= 20ms

  ComData->Command = FSV9563_Transceive;
  ComData->Length = 4 + 3; // Len+3
  ComData->Data[0] = 0x02; // bflag
  ComData->Data[1] = 0x21; // PHAL_ICODE_CMD_WRITE_SINGLE_BLOCK
  ComData->Data[2] = block;

  memcpy(&ComData->Data[3], pDat, 4);
}
// static uint8_t FirstRun = 0;
static uint8_t hstate = FSV_READER_HANDL_RESTART_CHIP;
static uint8_t hstate_sub = FSV_READER_HANDL_RESTART_CHIP;
static int8_t TagIsPresent = 0;
void fsv9563_Start(void)
{
  if (communicationstate != COMM_FAULT)
    communicationstate = COMM_POWER_SAVE;
  hstate = FSV_READER_HANDL_RESTART_CHIP;
}

#define FSV9563_PWR_DOWN 0
#define FSV9563_PWR_ON 1

int16_t fsv9563_CtrlEx(Rfid_Cmd_def *Rfid_Cmd)
{
  static uint8_t pwr_stat = FSV9563_PWR_ON;
  static uint32_t ctrl_time = 0;
  static struct TranSciveBuffer ComData_strans;
  static uint8_t rw_block_cnt = 0;
  static uint8_t err_comm_cnt = 0;
  static uint8_t hstate_cap = 0xff;
  int8_t fsv9563_res = 0;

  if (hstate_cap != hstate)
  {
    // if ((MonitorProcess != FSV_RFID_MON_OFF))
    // DebugInfoPrintf("fsv9563_CtrlEx stat: %d -> %d\n", hstate_cap, hstate);
    hstate_cap = hstate;
  }

  switch (hstate)
  {

  case FSV_READER_HANDL_RESTART_CHIP:
    if (pwr_stat == FSV9563_PWR_ON)
    {
      HW_Pwr_PinCtrl(FSV9563_PWR_DOWN);
      pwr_stat = FSV9563_PWR_DOWN;
      ctrl_time = bsp_systick_get();
    }
    else if (pwr_stat == FSV9563_PWR_DOWN && bsp_systick_get() - ctrl_time >= 10)
    {
      HW_Pwr_PinCtrl(FSV9563_PWR_ON);
      err_comm_cnt = 0;
      pwr_stat = FSV9563_PWR_ON;
      hstate = FSV_READER_HANDL_VER_CHIP;
      IinventoryPolling_interval = 100;
    }
    break;
  case FSV_READER_HANDL_VER_CHIP:
    // if ((MonitorProcess != FSV_RFID_MON_OFF))
    //   DebugInfoPrintf("-->FSV9563_PWR_ON: 0x%02x\n", FSV9563_ReadReg(rRegVersion));
    hstate = FSV_READER_HANDL_SET_PROTOCOL;
    break;
  case FSV_READER_HANDL_SET_PROTOCOL:
    fsv9563_res = FSV9563_ISO15693_PcdConfig();
    if (fsv9563_res != 1)
    {
      hstate = FSV_READER_HANDL_PRE_POLLING_INVENTORY;
    }
    break;

  case FSV_READER_HANDL_PRE_POLLING_INVENTORY:
    ctrl_time = bsp_systick_get();
    hstate = FSV_READER_HANDL_POLLING_INVENTORY;
    break;
  case FSV_READER_HANDL_POLLING_INVENTORY:
    if (bsp_systick_get() - ctrl_time < IinventoryPolling_interval)
    {
      break;
    }
    FSV9563_ISO15693_PcdInventoryV_cmd(&ComData_strans);
    hstate_sub = FSV_READER_HANDL_POLLING_INVENTORY;
    hstate = FSV_READER_HANDL_TRANSCEIVER_STAT;
    break;

  case FSV_READER_HANDL_TRANSCEIVER_STAT:
    fsv9563_res = FSV9563_PcdComTransceive(&ComData_strans);
    if (fsv9563_res == 0)
    {

      // if ((MonitorProcess != FSV_RFID_MON_OFF))
      // DebugInfoPrintf("-->FSV_READER_HANDL_TRANSCEIVER_STAT: @%d\n", hstate_sub);
      switch (hstate_sub)
      {
      case FSV_READER_HANDL_POLLING_INVENTORY:
        if (ComData_strans.Length == 0x50)
        {
          uint8_t i = 0;
          rw_block_cnt = 0;
          if (!TagIsPresent)
          {
            *DetectTag = 1;
            TagIsPresent = 1;
            // memcpy(Rfid_Cmd->UID, &ComData_strans.Data[2], 8);
            for (i = 0; i < 8; i++)
            {
              Rfid_Cmd->UID[7 - i] = ComData_strans.Data[2 + i];
            }
            if ((MonitorProcess != FSV_RFID_MON_OFF))
            {
              uint8_t str_arr[3] = {0};
              DebugInfoString((uint8_t *)"-->UID : ", 10);
              for (i = 0; i < 8; i++)
              {
                gtool_hex_to_string_array(&Rfid_Cmd->UID[i], 1, str_arr);
                DebugInfoString(str_arr, 2);
              }
              DebugInfoString((uint8_t *)"\n", 1);
            }
          }
          hstate_sub = FSV_READER_HANDL_IDLE;
          hstate = FSV_READER_HANDL_RW_BLOCK;
        }
        else
        {
          hstate_sub = FSV_READER_HANDL_IDLE;
          hstate = FSV_READER_HANDL_ECHO;
        }
        break;
      case FSV_READER_HANDL_RW_BLOCK:
        if (Rfid_Cmd->cmd == FSV_RFID_OP_READ)
        {

          if (ComData_strans.Length != 0) //== 0x50)
          {
            uint8_t dat_len = 0;
            dat_len = ComData_strans.Length / 8 - 1;
            memcpy((void *)&Rfid_Cmd->Data[rw_block_cnt * 4], &ComData_strans.Data[1], dat_len);
            if ((MonitorProcess != FSV_RFID_MON_OFF))
            {
              uint8_t i = 0;
              uint8_t str_arr[3] = {0};
              DebugInfoString("Block data: ", 13);
              for (i = 0; i < dat_len; i++)
              {
                gtool_hex_to_string_array(&Rfid_Cmd->Data[rw_block_cnt * 4 + i], 1, str_arr);
                DebugInfoString(str_arr, 2);
              }
              DebugInfoString("\n", 1);
            }
            rw_block_cnt += dat_len / 4;
          }
          else
          {
            Rfid_Cmd->state = FSV_RFID_WRITE_READ_DATA_FAILED;
          }
          hstate_sub = FSV_READER_HANDL_IDLE;
          hstate = FSV_READER_HANDL_RW_BLOCK;
        }
        else if (Rfid_Cmd->cmd == FSV_RFID_OP_WRITE)
        {

          if (ComData_strans.Length == 0 || ComData_strans.Data[0] != 0)
          {
            fsv9563_res = MI_VALERR;
            Rfid_Cmd->state = FSV_RFID_WRITE_READ_DATA_FAILED;
          }
          else
          {
            rw_block_cnt++;
          }
          hstate_sub = FSV_READER_HANDL_IDLE;
          hstate = FSV_READER_HANDL_RW_BLOCK;
        }

        break;
      default:
        hstate_sub = FSV_READER_HANDL_IDLE;
        hstate = FSV_READER_HANDL_ECHO;
        break;
      }
    }
    else
    {
      if (fsv9563_res == -1)
      {
        TagIsPresent = 0;
        IinventoryPolling_interval = 250;
        if (Rfid_Cmd->cmd == FSV_RFID_OP_READ || Rfid_Cmd->cmd == FSV_RFID_OP_WRITE)
        {
          Rfid_Cmd->state = FSV_RFID_WRITE_READ_DATA_FAILED;
          hstate_sub = FSV_READER_HANDL_IDLE;
          hstate = FSV_READER_HANDL_RW_BLOCK;
          // if ((MonitorProcess != FSV_RFID_MON_OFF))
          // {
          //   DebugInfoPrintf("-->FSV_READER_HANDL_TRANSCEIVER_RES: =%d\n", fsv9563_res);
          // }
        }
        else
          hstate = FSV_READER_HANDL_PRE_POLLING_INVENTORY;
      }
      else if (fsv9563_res != 1)
      {
        TagIsPresent = 0;
        hstate = FSV_READER_HANDL_ECHO;
        if (Rfid_Cmd->cmd == FSV_RFID_OP_READ || Rfid_Cmd->cmd == FSV_RFID_OP_WRITE)
        {
          Rfid_Cmd->bufCmd = Rfid_Cmd->cmd;
          Rfid_Cmd->cmd = FSV_RFID_OP_NOTHING;
          Rfid_Cmd->state = FSV_RFID_WRITE_READ_DATA_FAILED;
        }
        // if ((MonitorProcess != FSV_RFID_MON_OFF))
        //   DebugInfoPrintf("-->FSV_READER_HANDL_TRANSCEIVER_RES: =%d\n", fsv9563_res);
      }
    }
    break;
  case FSV_READER_HANDL_RW_BLOCK:
    if (TagIsPresent == 0)
    {
      Rfid_Cmd->bufCmd = Rfid_Cmd->cmd;
      Rfid_Cmd->cmd = FSV_RFID_OP_NOTHING;
      Rfid_Cmd->state = FSV_RFID_NOCARD;
      rw_block_cnt = 0;
      Rfid_Cmd->nmbBlock = 0;
      // if (MonitorProcess != FSV_RFID_MON_OFF)
      //   DebugInfoPrintf("-->No Card To Read/Write\n");
      hstate = FSV_READER_HANDL_PRE_POLLING_INVENTORY;
    }
    else
    {
      if (Rfid_Cmd->cmd != FSV_RFID_OP_READ && Rfid_Cmd->cmd != FSV_RFID_OP_WRITE)
      {
        hstate = FSV_READER_HANDL_PRE_POLLING_INVENTORY;
        break;
      }
      if (rw_block_cnt < Rfid_Cmd->nmbBlock)
      {
        if (Rfid_Cmd->state == FSV_RFID_WRITE_READ_DATA_FAILED)
        {
          rw_block_cnt = 0;
          Rfid_Cmd->bufCmd = Rfid_Cmd->cmd;
          Rfid_Cmd->cmd = FSV_RFID_OP_NOTHING;
          hstate = FSV_READER_HANDL_PRE_POLLING_INVENTORY;
          // if ((MonitorProcess != FSV_RFID_MON_OFF))
          // {
          //   DebugInfoPrintf("-->Read/write cmd[%d] failed\n", Rfid_Cmd->bufCmd);
          // }
        }
        else
        {
          hstate_sub = FSV_READER_HANDL_RW_BLOCK;
          if (Rfid_Cmd->cmd == FSV_RFID_OP_READ)
          {
            FSV9563_ReadMultiBlockV_cmd(&ComData_strans, rw_block_cnt + Rfid_Cmd->StartBlock, Rfid_Cmd->nmbBlock);
            // if ((MonitorProcess != FSV_RFID_MON_OFF))
            // {
            //   DebugInfoPrintf("-->Read cmd, Mubti-blocks: %d\n", rw_block_cnt + Rfid_Cmd->StartBlock);
            // }
            hstate = FSV_READER_HANDL_TRANSCEIVER_STAT;
          }
          else if (Rfid_Cmd->cmd == FSV_RFID_OP_WRITE)
          {
            FSV9563_WriteSingleBlockV_cmd(&ComData_strans, rw_block_cnt + Rfid_Cmd->StartBlock, &Rfid_Cmd->Data[rw_block_cnt * 4]);
            // if ((MonitorProcess != FSV_RFID_MON_OFF))
            //   DebugInfoPrintf("-->Write cmd, block: %d\n", rw_block_cnt + Rfid_Cmd->StartBlock);
            hstate = FSV_READER_HANDL_TRANSCEIVER_STAT;
          }
          else
          {
            // Rfid_Cmd->bufCmd = FSV_RFID_OP_UNKNOW;
            // Rfid_Cmd->cmd = FSV_RFID_OP_NOTHING;
            // Rfid_Cmd->state = FSV_RFID_UNKNOW;
            hstate = FSV_READER_HANDL_PRE_POLLING_INVENTORY;
          }
        }
      }
      else
      {
        rw_block_cnt = 0;
        Rfid_Cmd->bufCmd = Rfid_Cmd->cmd;
        Rfid_Cmd->cmd = FSV_RFID_OP_NOTHING;
        Rfid_Cmd->state = FSV_RFID_WRITE_READ_DATA_OK;
        hstate = FSV_READER_HANDL_PRE_POLLING_INVENTORY;
        // if ((MonitorProcess != FSV_RFID_MON_OFF))
        // {
        //   DebugInfoPrintf("-->Read/write[%d] finished\n", Rfid_Cmd->bufCmd);
        // }
      }
    }

    break;

  case FSV_READER_HANDL_ECHO:

    if (!FSV9563_ReadReg(rRegVersion))
    {
      err_comm_cnt++;
    }
    if (err_comm_cnt >= 120)
      hstate = FSV_READER_HANDL_RESTART_CHIP;
    else
    {
      hstate = FSV_READER_HANDL_SET_PROTOCOL;
    }

    break;
  case FSV_READER_HANDL_IDLE:

    hstate = FSV_READER_HANDL_ECHO;
    break;
  }
  if (*DetectTag && !TagIsPresent)
    *DetectTag = 0;
  return fsv9563_res;
}

static uint8_t rw_tmp_buffer[64] = {0};
int8_t fsv9563_Set_RW_op(Rfid_Cmd_def *Rfid_Cmd, int8_t cmd, uint8_t *data_rw, uint16_t offset, uint16_t nBrw)
{
  if ((data_rw == NULL) && (cmd == FSV_RFID_OP_WRITE))
    return -1;

  if ((MonitorProcess != FSV_RFID_MON_OFF))
  {
    DebugInfoPrintf("-->Set_RW_op\n");
  }
  Rfid_Cmd->StartBlock = offset;
  Rfid_Cmd->state = FSV_RFID_RES_NOTHING;
  Rfid_Cmd->bufCmd = FSV_RFID_OP_NOTHING;
  Rfid_Cmd->nmbBlock = nBrw / 4 + ((nBrw % 4) ? 1 : 0);
  if (cmd == FSV_RFID_OP_READ)
  {
    Rfid_Cmd->cmd = FSV_RFID_OP_READ;
    if (!data_rw)
    {
      if (Rfid_Cmd->Data)
      {
        Rfid_Cmd->Data = NULL;
      }
      Rfid_Cmd->Data = rw_tmp_buffer;
    }
    else
      Rfid_Cmd->Data = data_rw; // lưu vào data_rw
    if (!Rfid_Cmd->Data)
      return -1;
    memset(Rfid_Cmd->Data, 0x0, Rfid_Cmd->nmbBlock * 4);
  }
  else if (cmd == FSV_RFID_OP_WRITE)
  {
    Rfid_Cmd->cmd = FSV_RFID_OP_WRITE;
    if (Rfid_Cmd->Data)
    {
      Rfid_Cmd->Data = NULL;
    }
    Rfid_Cmd->Data = rw_tmp_buffer;
    if (!Rfid_Cmd->Data)
      return -1;
    memcpy(Rfid_Cmd->Data, data_rw, nBrw);
  }
  else
    Rfid_Cmd->cmd = FSV_RFID_OP_NOTHING;

  if (MonitorProcess != -1)
  {
    DebugInfoPrintf("-->%s info\n", (Rfid_Cmd->cmd == FSV_RFID_OP_READ) ? "Read" : (Rfid_Cmd->cmd == FSV_RFID_OP_WRITE) ? "Write"
                                                                                                                        : "No command");
    DebugInfoPrintf("-->StartBlock: %d\n", Rfid_Cmd->StartBlock);
    DebugInfoPrintf("-->NumbrBlock: %d[%d]\n", Rfid_Cmd->nmbBlock, nBrw);
    DebugInfoPrintf("-->Content   : {%.*s}\n", nBrw, Rfid_Cmd->Data);
//    DebugInfoPrintf("-->buffer@   : 0x%x\n", Rfid_Cmd->Data);
  }
  return 0;
}
void Monitor_RfidReader(int8_t in)
{
  if (MonitorProcess != in)
    MonitorProcess = in;
  else
    MonitorProcess = FSV_RFID_MON_OFF;
}

/*
void RFID_VIEWER(void)
{
  DebugInfoPrintf("[Monitor_RFIDTASK[%d], crc_er cnt %d: %d, detect: %d, MCU<->fsv9563 connection: %s]\n", MonitorProcess, TagIsPresent, *DetectTag, (communicationstate == COMM_FAULT) ? "Fault" : "OK");
  if (TagIsPresent == 1)
  {
    if (UID != NULL)
      DebugInfoPrintf("-->UID tag : %02x-%02x-%02x-%02x-%02x-%02x-%02x-%02x\r\n", UID[0], UID[1], UID[2], UID[3], UID[4], UID[5], UID[6], UID[7]);
  }
  DebugInfoPrintf("hstate: %s\n", (hstate == FSV_READER_HANDL_SET_PROTOCOL) ? "HANDL_SET_PROTOCOL" : (hstate == FSV_READER_HANDL_ECHO)            ? "HANDL_ECHO"
                                                                                                 : (hstate == FSV_READER_HANDL_RW_BLOCK)          ? "HANDL_RW_BLOCK"
                                                                                                 : (hstate == FSV_READER_HANDL_RESTART_CHIP)      ? "HANDL_SET_PROC"
                                                                                                 : (hstate == FSV_READER_HANDL_TRANSCEIVER_STAT)  ? "HANDL_VICC_RESPONSE"
                                                                                                 : (hstate == FSV_READER_HANDL_POLLING_INVENTORY) ? "HANDL_POLLING_INVENTORY"
                                                                                                                                                  : "UNKNOW");
  DebugInfoPrintf("SentCMD: %s\n", (SentCMD == FSV_RFID_ECHO_CMD) ? "ECHO_CMD" : (SentCMD == FSV_RFID_READ_BLOCK_CMD)      ? "READ_BLOCK_CMD"
                                                                             : (SentCMD == FSV_RFID_WRITE_BLOCK_CMD)       ? "WRITE_BLOCK_CMD"
                                                                             : (SentCMD == FSV_RFID_REQUEST_INVENTORY_CMD) ? "REQUEST_INVENTORY_CMD"
                                                                             : (SentCMD == FSV_RFID_ECHO_CMD)              ? "ECHO_CMD"
                                                                                                                           : "UNKNOW");
  DebugInfoPrintf("CheckTag interval: %3d\n", IinventoryPolling_interval);
}
*/
/****END OF FILE****/