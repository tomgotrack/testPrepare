/**
 ******************************************************************************
 * @file    RFID_reader_driv.c
 * @author  MCD Application Team
 * @version V1.0
 * @date    6-Mar-2013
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
#include "RFID_reader_driv.h"
#include "RFID_reader_app_common.h"
//
#include "fsv9563_device.h"
#include "bsp_spi_rfchipset.h"  
#include "bsp_handle_buzzer.h" 

typedef struct
{
  uint8_t led_green_card_avaliable : 1;
} one_bit_flag;

one_bit_flag rfid_reader_flag = {0};

static uint8_t iReaderRun = 1;
static void tmp(void);
static void Rfid_Reader_HwPwrPin(uint8_t turnval);

#if defined(RFID_IC_CR95HF_SEL)
#else
// static fsv9563_iic_rw_def *iic_inf_rw[2] = {
//     BSP_IIC_ex_LLRead,
//     BSP_IIC_ex_LLWrite};
static fsv9563_iic_rw_def *iic_inf_rw[2] = {
    &bsp_gd32e23xx_spi_ReadByte,
    &bsp_gd32e23xx_spi_WriteReg};
#endif

RfidTagControl_def *Rfid_ReaderCtrl;
func_timming *Rfid_ReaderTimeout;
func_void *Rfid_ReaderStart = &tmp;
static uint8_t CardDetect = 0;
rfid_reader_def rfid_reader = {0};
static Rfid_Cmd_def *RfidCmd;
static DriverTag_def *DriverInfo;
static Rfid_Cmd_def RfidCmd_mem = {0};
static DriverTag_def DriverInfo_mem = {0};
static start_stop_module_def startstop_temporarily = MOD_START; // 0: start/ 1: stop

rfid_reader_def *Rfid_Reader_MsgData_get(void)
{
  if (rfid_reader.enable)
    return &rfid_reader;
  else
    return NULL;
}
uint8_t *rd_block_data;
rfid_reader_def *Rfid_ReaderConfig(uint8_t nstate)
{
  if (nstate)
  {
    if (!RfidCmd)
    {
      RfidCmd = &RfidCmd_mem;
    }
    if (!DriverInfo)
    {
      DriverInfo = &DriverInfo_mem;
      rd_block_data = DriverInfo_mem.DriverLicense;
    }
    if (DriverInfo && RfidCmd)

    {
      Rfid_ReaderStart = &fsv9563_Start;
      Rfid_ReaderCtrl = &fsv9563_CtrlEx;
      DriverInfo->_NULL0 = 0;
      DriverInfo->crc_0 = 0;
      DriverInfo->crc_1 = 0;
      DriverInfo->datstat = 0;
      RfidCmd->UID = DriverInfo->DriverTag;
      RfidCmd->cmd = RFID_OP_NOTHING;
      RfidCmd->bufCmd = RFID_OP_NOTHING;
#if defined(RFID_IC_CR95HF_SEL)
      CR95HF_Parameter(&Rfid_Reader_SendData, &Rfid_Reader_HwPwrPin, RFIDReader_buffer, BUF_E_RFID_MSG, &CardDetect);
#else
      fsv9563_device_config(iic_inf_rw, &Rfid_Reader_HwPwrPin, &CardDetect);

#endif
      rfid_reader.qcvn31 = DriverInfo;
      rfid_reader.enable = nstate;
      rfid_reader.comm_status = COMM_OK;
    }
    else
    {
      rfid_reader.enable = 0;
      rfid_reader.comm_status = COMM_DISABLED;
    }
  }
  else
  {
    rfid_reader.enable = 0;
    rfid_reader.comm_status = COMM_DISABLED;
  }
  return &rfid_reader;
}

uint16_t Rfid_Reader_Read_op(uint8_t *buf, uint16_t leng, uint16_t blockNumbStart) // leng is Byte_num not Block_num
{
  return fsv9563_Set_RW_op(RfidCmd, RFID_OP_READ, buf, blockNumbStart, leng);
}
uint16_t Rfid_Reader_Write_op(uint8_t *buf, uint16_t leng, uint16_t blockNumbStart)
{
  return fsv9563_Set_RW_op(RfidCmd, RFID_OP_WRITE, buf, blockNumbStart, leng);
}

void Rfid_Reader_Monitor(int8_t i)
{
  Monitor_RfidReader(i);
}
static void Rfid_Reader_HwPwrPin(uint8_t turnval)
{
  if (turnval)
  {
    __RFID_READER_PWR_ON;
  }
  else
  {
    __RFID_READER_PWR_OFF;
  }
}
static void tmp(void)
{
  return;
}

uint8_t Rfid_Reader_startstop(start_stop_module_def op)
{
  if (!(op < MOD_CHECK))
    return startstop_temporarily;
  startstop_temporarily = op;
  return startstop_temporarily;
}
RFID_reader_rw_process_cb_def RFID_ReadComplete_process_cb;
uint8_t Rfid_Reader_Handler(uint32_t tick)
{
  static uint8_t rd_part_cnt = 0;
  static uint8_t read_qcvn_driver_tag_flag = 0;
  int8_t push_an_CMD = RFID_OP_NOTHING;

  /* Rfid reader process*/
  // if (debug->info.all_module && Rfid_Reader_irq_stat())
  // {
  //   DebugInfoPrintf("Rfid_Reader_irq set\n");
  // }

  if (rfid_reader.enable)
  {
    /* run iReader */
    if (iReaderRun)
    {
      if (Rfid_ReaderTimeout)
        Rfid_ReaderTimeout(tick);
      rfid_reader.comm_status = Rfid_ReaderCtrl(RfidCmd);
      switch (CardDetect)
      {
      case 0:
        rd_part_cnt = 0;
        read_qcvn_driver_tag_flag = 1;
        CardDetect = 0xff;
        break;
      case 1:
        /* need to read qcvn31 driver tag for first before allowing to read or write, read 2 times */
        if (rd_part_cnt < 2)
        {

          if (rd_part_cnt == 0)
          {
//            if (!bsp_pwm_buzzer_biping())
//              bsp_pwm_buzzer_speak(1, 100);
          }
          if (!read_qcvn_driver_tag_flag)
            read_qcvn_driver_tag_flag = 1;
          Rfid_Reader_Read_op(&rd_block_data[rd_part_cnt * 32], 32, (rd_part_cnt * 32) / 4);
          rd_part_cnt++;
        }
        else
        {
          rd_part_cnt = 0;
          read_qcvn_driver_tag_flag = 0;
          //     memcpy(DriverInfo->DriverLicense, rd_block_data, 60);
          Replace_HumanUnReadable(DriverInfo->DriverName, 43, 0);
          Replace_HumanUnReadable(DriverInfo->DriverLicense, 15, 0);
          Driver_Change_Event();
          if (!bsp_pwm_buzzer_biping())
            bsp_pwm_buzzer_speak(1, 100);
        }
        CardDetect = 2;
        break;
      case 2:
        if ((RfidCmd->bufCmd != RFID_OP_NOTHING) && (RfidCmd->cmd == RFID_OP_NOTHING))
        {
          switch (RfidCmd->bufCmd)
          {
          case RFID_OP_READ:

            /* reply for read command */
            if (RfidCmd->state == RFID_WRITE_READ_DATA_OK)
            {
              if (read_qcvn_driver_tag_flag)
              {
                CardDetect = 1;
              }
              else
              {
                // my process
                if (RfidCmd->Data != NULL)
                {
                  RFID_ReadComplete_process_cb(RfidCmd->Data, RfidCmd->nmbBlock);
                }

                // push an intenal CMD here
                push_an_CMD = RFID_OP_READ;
              }
            }
            else
            {

              rd_part_cnt = 0;
              read_qcvn_driver_tag_flag = 0;
            }

            break;
          /* reply for write command */
          case RFID_OP_WRITE:
            // push an intenal CMD here
            push_an_CMD = RFID_OP_WRITE;
            if (!bsp_pwm_buzzer_biping())
              bsp_pwm_buzzer_speak(2, 200);
            break;
          }
          if (push_an_CMD != RFID_OP_NOTHING)
          {
            if (RfidCmd->Data)
            {
            }
          }
          RfidCmd->Data = NULL;
          push_an_CMD = RFID_OP_NOTHING;
          RfidCmd->bufCmd = RFID_OP_NOTHING;
          RfidCmd->state = 0;
          RfidCmd->nmbBlock = 0;
        }

        break;
      default:

        break;
      }

      /* disable Reader */
      if ((rfid_reader.comm_status == COMM_OK) && (startstop_temporarily == MOD_STOP))
      {
        if (rfid_reader.enable)
        {
          iReaderRun = 0;
          Rfid_Reader_HwPwrPin(0);
          rfid_reader.comm_status = COMM_POWER_SAVE;
        }
      }
    }
    else
    {
      /* enable Reader */
      if (!iReaderRun && ((startstop_temporarily == MOD_START)))
      {
        if (rfid_reader.enable)
        {
          Rfid_Reader_HwPwrPin(1);
          Rfid_ReaderStart();
          iReaderRun = 1;
        }
      }
    }
  }
  return iReaderRun;
}

rfid_detect_stat Rfid_Reader_CardInfield_stat(void)
{
  if ((CardDetect == 1) || (CardDetect == 2))
    return RFID_CARD_AVAIIALBLE;
  else
    return RFID_CARD_NOT_READY;
}

void Rfid_Reader_Read_Done_Register_cb(RFID_reader_rw_process_cb_def afterRead_process)
{
  RFID_ReadComplete_process_cb = afterRead_process;
}

/**
 * @brief
 * @param  Led: Specifies the Led to be configured.
 *   This parameter can be one of following parameters:
 * @retval None
 */

/**
 * @}
 */

/****END OF FILE****/