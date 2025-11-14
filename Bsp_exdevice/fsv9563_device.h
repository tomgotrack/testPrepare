/**
 ******************************************************************************
 * @file    fsv9563_device.h
 * @author  MCD Application Team
 * @version V1.0.1
 * @date    20-Oct-2034
 * @brief
 ******************************************************************************
 * @attention
 *
 *
 *
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __FSV9563_DEVICE_H
#define __FSV9563_DEVICE_H

#ifdef __cplusplus
extern "C"
{
#endif

/* Includes ------------------------------------------------------------------*/
#include "DefCommon.h"
#include "general_tools.h"
  

#define FSV9563_IIC_ADDR (0x50)
// rfid cmd
#define FSV_RFID_RES_NOTHING 00            //
#define FSV_RFID_WRITE_READ_DATA_OK 01     // th�ng b�o qu� tr�nh ghi th�nh c�ng
#define FSV_RFID_WRITE_DATA_LOCKED_CARD 02 // the bi khoa
#define FSV_RFID_NOCARD 03                 // khong nhan the
#define FSV_RFID_WRITE_READ_DATA_FAILED 05 // th�ng b�o qu� tr�nh doc ko thanh con
#define FSV_RFID_UNKNOW 04                 // loi kh�c khong xac dinh

#define FSV_RFID_OP_UNKNOW (-2)
#define FSV_RFID_OP_NOTHING (-1)
#define FSV_RFID_OP_READ 1
#define FSV_RFID_OP_WRITE 0

#define FSV_RFID_MON_OFF -1
#define FSV_RFID_MON_WRITE 0
#define FSV_RFID_MON_READ 1
#define FSV_RFID_MON_ALL 2

  typedef enum
  {
    FSV_READER_HANDL_ECHO = 0,
    FSV_READER_HANDL_SET_PROTOCOL = 1, //
    FSV_READER_HANDL_PRE_POLLING_INVENTORY = 2,
    FSV_READER_HANDL_POLLING_INVENTORY = 3,
    FSV_READER_HANDL_TRANSCEIVER_STAT = 4,
    FSV_READER_HANDL_RW_BLOCK = 5,
    FSV_READER_HANDL_RESTART_CHIP = 6, //
    FSV_READER_HANDL_VER_CHIP = 7,     //
    FSV_READER_HANDL_IDLE = 0x0f
  } FSV_READER_HANDL_ENUM;

////////////////////FSV9563-REGs/////////////////////////
#define rRegCommand 0x00          // Starts and stops command execution
#define rRegHostCtrl 0x01         // Host control register
#define rRegFIFOControl 0x02      // Control register of the FIFO
#define rRegWaterLevel 0x03       // Level of the FIFO underflow and overflow warning
#define rRegFIFOLength 0x04       // Length of the FIFO
#define rRegFIFOData 0x05         // Data In/Out exchange register of FIFO buffer
#define rRegIRQ0 0x06             // Interrupt register 0
#define rRegIRQ1 0x07             // Interrupt register 1
#define rRegIRQ0En 0x08           // Interrupt enable register 0
#define rRegIRQ1En 0x09           // Interrupt enable register 1
#define rRegError 0x0A            // Error bits showing the error status of the last command execution
#define rRegStatus 0x0B           // Contains status of the communication
#define rRegRxBitCtrl 0x0C        // Control register for anticollision adjustments for bit oriented protocols
#define rRegRxColl 0x0D           // Collision position register
#define rRegTControl 0x0E         // Control of Timer 0..3
#define rRegT0Control 0x0F        // Control of Timer0
#define rRegT0ReloadHi 0x10       // High register of the reload value of Timer0
#define rRegT0ReloadLo 0x11       // Low register of the reload value of Timer0
#define rRegT0CounterValHi 0x12   // Counter value high register of Timer0
#define rRegT0CounterValLo 0x13   // Counter value low register of Timer0
#define rRegT1Control 0x14        // Control of Timer1
#define rRegT1ReloadHi 0x15       // High register of the reload value of Timer1
#define rRegT1ReloadLo 0x16       // Low register of the reload value of Timer1
#define rRegT1CounterValHi 0x17   // Counter value high register of Timer1
#define rRegT1CounterValLo 0x18   // Counter value low register of Timer1
#define rRegT2Control 0x19        // Control of Timer2
#define rRegT2ReloadHi 0x1A       // High byte of the reload value of Timer2
#define rRegT2ReloadLo 0x1B       // Low byte of the reload value of Timer2
#define rRegT2CounterValHi 0x1C   // Counter value high byte of Timer2
#define rRegT2CounterValLo 0x1D   // Counter value low byte of Timer2
#define rRegT3Control 0x1E        // Control of Timer3
#define rRegT3ReloadHi 0x1F       // High byte of the reload value of Timer3
#define rRegT3ReloadLo 0x20       // Low byte of the reload value of Timer3
#define rRegT3CounterValHi 0x21   // Counter value high byte of Timer3
#define rRegT3CounterValLo 0x22   // Counter value low byte of Timer3
#define rRegT4Control 0x23        // Control of Timer4
#define rRegT4ReloadHi 0x24       // High byte of the reload value of Timer4
#define rRegT4ReloadLo 0x25       // Low byte of the reload value of Timer4
#define rRegT4CounterValHi 0x26   // Counter value high byte of Timer4
#define rRegT4CounterValLo 0x27   // Counter value low byte of Timer4
#define rRegDrvMod 0x28           // Driver mode register
#define rRegTxAmp 0x29            // Transmitter amplifier register
#define rRegDrvCon 0x2A           // Driver configuration register
#define rRegTxl 0x2B              // Transmitter register
#define rRegTxCrcPreset 0x2C      // Transmitter CRC control register, preset value
#define rRegRxCrcPreset 0x2D      // Receiver CRC control register, preset value
#define rRegTxDataNum 0x2E        // Transmitter data number register
#define rRegTxModWidth 0x2F       // Transmitter modulation width register
#define rRegTxSym10BurstLen 0x30  // Transmitter symbol 1 + symbol 0 burst length register
#define rRegTXWaitCtrl 0x31       // Transmitter wait control
#define rRegTxWaitLo 0x32         // Transmitter wait low
#define rRegFrameCon 0x33         // Transmitter frame control
#define rRegRxSofD 0x34           // Receiver start of frame detection
#define rRegRxCtrl 0x35           // Receiver control register
#define rRegRxWait 0x36           // Receiver wait register
#define rRegRxThreshold 0x37      // Receiver threshold register
#define rRegRcv 0x38              // Receiver register
#define rRegRxAna 0x39            // Receiver analog register
#define rRegRFU_3A 0x3A           // -
#define rRegSerialSpeed 0x3B      // Serial speed register
#define rRegLFO_Trimm 0x3C        // Low-power oscillator trimming register
#define rRegPLL_Ctrl 0x3D         // IntegerN PLL control register, for microcontroller clock output adjustment
#define rRegPLL_DivOut 0x3E       // IntegerN PLL control register, for microcontroller clock output adjustment
#define rRegLPCD_QMin 0x3F        // Low-power card detection Q channel minimum threshold
#define rRegLPCD_QMax 0x40        // Low-power card detection Q channel maximum threshold
#define rRegLPCD_IMin 0x41        // Low-power card detection I channel minimum threshold
#define rRegLPCD_I_Result 0x42    // Low-power card detection I channel result register
#define rRegLPCD_Q_Result 0x43    // Low-power card detection Q channel result register
#define rRegPadEn 0x44            // PIN enable register
#define rRegPadOut 0x45           // PIN out register
#define rRegPadIn 0x46            // PIN in register
#define rRegSigOut 0x47           // Enables and controls the SIGOUT Pin
#define rRegTxBitMod 0x48         // Transmitter bit mode register
#define rRegRFU_49 0x49           // -
#define rRegTxDataCon 0x4A        // Transmitter data configuration register
#define rRegTxDataMod 0x4B        // Transmitter data modulation register
#define rRegTxSymFreq 0x4C        // Transmitter symbol frequency
#define rRegTxSym0H 0x4D          // Transmitter symbol 0 high register
#define rRegTxSym0L 0x4E          // Transmitter symbol 0 low register
#define rRegTxSym1H 0x4F          // Transmitter symbol 1 high register
#define rRegTxSym1L 0x50          // Transmitter symbol 1 low register
#define rRegTxSym2 0x51           // Transmitter symbol 2 register
#define rRegTxSym3 0x52           // Transmitter symbol 3 register
#define rRegTxSym10Len 0x53       // Transmitter symbol 1 + symbol 0 length register
#define rRegTxSym32Len 0x54       // Transmitter symbol 3 + symbol 2 length register
#define rRegTxSym10BurstCtrl 0x55 // Transmitter symbol 1 + symbol 0 burst control register
#define rRegTxSym10Mod 0x56       // Transmitter symbol 1 + symbol 0 modulation register
#define rRegTxSym32Mod 0x57       // Transmitter symbol 3 + symbol 2 modulation register
#define rRegRxBitMod 0x58         // Receiver bit modulation register
#define rRegRxEofSym 0x59         // Receiver end of frame symbol register
#define rRegRxSyncValH 0x5A       // Receiver synchronisation value high register
#define rRegRxSyncValL 0x5B       // Receiver synchronisation value low register
#define rRegRxSyncMod 0x5C        // Receiver synchronisation mode register
#define rRegRxMod 0x5D            // Receiver modulation register
#define rRegRxCorr 0x5E           // Receiver correlation register
#define rRegFabCal 0x5F           // Calibration register of the receiver, calibration performed at production
#define rReg_60 0x60              //
#define rReg_61 0x61              //
#define rRegTestMode 0x66         //
#define rReg_6A 0x6A              //
#define rRegTestInSel 0x6B        //
#define rRegAUX1Sel 0x6C          //
#define rRegAUX2Sel 0x6D          //
#define rReg_6E 0x6E              //
#define rReg_6F 0x6F              //
#define rRegVersion 0x7F          // Version and subversion register
//////////////////////////////////////////////////////////
//		Command 			No. Parameter (bytes) 	Short description
#define FSV9563_Idle 0x00         //- 					no action, cancels current command execution
#define FSV9563_LPCD 0x01         //- 					low-power card detection
#define FSV9563_LoadKey 0x02      //(keybyte1..6); 		reads a MIFARE key (size of 6 bytes) from FIFO buffer and puts it into Key buffer
#define FSV9563_MFAuthent 0x03    // 60h or 61h,(block address),(card serial number byte0..3) 	performs the MIFARE standard authentication in MIFARE read/write mode only
#define FSV9563_AckReq 0x04       //- 					performs a query, an Ack and a Req-Rn for ISO/IEC 18000-3 mode 3/ EPC Class-1 HF
#define FSV9563_Receive 0x05      //- 					activates the receive circuit
#define FSV9563_Transmit 0x06     //- 					transmits data from the FIFO buffer
#define FSV9563_Transceive 0x07   //- 					transmits data from the FIFO buffer and automatically activates the receiver after transmission finished
#define FSV9563_WriteE2 0x08      // addressH, addressL, data; 	gets one byte from FIFO buffer and writes it to the internal EEPROM,
#define FSV9563_WriteE2Page 0x09  //(page Address), data0, [data1..data63]; 	gets up to 64 bytes (one EEPROM page) from the FIFO buffer and writes it to the EEPROM
#define FSV9563_ReadE2 0x0A       // address H, addressL,length; 	reads data from the EEPROM and copies it into the FIFO buffer
#define FSV9563_LoadReg 0x0C      //(EEPROM addressL), (EEPROM addressH), RegAdr, (number of Register to be copied);  reads data from the internal EEPROM and initializes the CLFSV9563 registers. EEPROM address needs to be within EEPROM sector 2
#define FSV9563_LoadProtocol 0x0D //(Protocol number RX), (Protocol number TX);		reads data from the internal EEPROM and initializes the CLFSV9563 registers needed for a Protocol change
#define FSV9563_LoadKeyE2 0x0E    // KeyNr; 				copies a key of the EEPROM into the key buffer
#define FSV9563_StoreKeyE2 0x0F   // KeyNr, byte1..6;	stores a MIFARE key (size of 6 bytes) into the EEPROM
#define FSV9563_ReadRNR 0x1C      //- 					Copies bytes from the Random Number generator into the FIFO until the FiFo is full
#define FSV9563_Soft_Reset 0x1F   //- 					resets the CLFSV9563

//////////////////////////////////////////////////////////
#define MI_OK 0
#define MI_CHK_OK 0

#define MI_NOTAGERR (-1)
#define MI_CHK_FAILED (-1)
#define MI_CRCERR (-2)
#define MI_CHK_COMPERR (-2)
#define MI_EMPTY (-3)
#define MI_AUTHERR (-4)
#define MI_PARITYERR (-5)
#define MI_CODEERR (-6)
#define MI_SERNRERR (-8)
#define MI_KEYERR (-9)
#define MI_NOTAUTHERR (-10)
#define MI_BITCOUNTERR (-11)
#define MI_BYTECOUNTERR (-12)
#define MI_IDLE (-13)
#define MI_TRANSERR (-14)
#define MI_WRITEERR (-15)
#define MI_INCRERR (-16)
#define MI_DECRERR (-17)
#define MI_READERR (-18)
#define MI_OVFLERR (-19)
#define MI_POLLING (-20)
#define MI_FRAMINGERR (-21)
#define MI_ACCESSERR (-22)
#define MI_UNKNOWN_COMMAND (-23)
#define MI_COLLERR (-24)
#define MI_RESETERR (-25)
#define MI_INITERR (-25)
#define MI_INTERFACEERR (-26)
#define MI_ACCESSTIMEOUT (-27)
#define MI_NOBITWISEANTICOLL (-28)
#define MI_QUIT (-30)
#define MI_RECBUF_OVERFLOW (-50)
#define MI_SENDBYTENR (-51)
#define MI_SENDBUF_OVERFLOW (-53)
#define MI_BAUDRATE_NOT_SUPPORTED (-54)
#define MI_SAME_BAUDRATE_REQUIRED (-55)
#define MI_WRONG_PARAMETER_VALUE (-60)
#define MI_BREAK (-99)
#define MI_NY_IMPLEMENTED (-100)
#define MI_NO_MFRC (-101)
#define MI_MFRC_NOTAUTH (-102)
#define MI_WRONG_DES_MODE (-103)
#define MI_HOST_AUTH_FAILED (-104)
#define MI_WRONG_LOAD_MODE (-106)
#define MI_WRONG_DESKEY (-107)
#define MI_MKLOAD_FAILED (-108)
#define MI_FIFOERR (-109)
#define MI_WRONG_ADDR (-110)
#define MI_DESKEYLOAD_FAILED (-111)
#define MI_WRONG_SEL_CNT (-114)
#define MI_WRONG_TEST_MODE (-117)
#define MI_TEST_FAILED (-118)
#define MI_TOC_ERROR (-119)
#define MI_COMM_ABORT (-120)
#define MI_INVALID_BASE (-121)
#define MI_MFRC_RESET (-122)
#define MI_WRONG_VALUE (-123)
#define MI_VALERR (-124)
#define MI_COM_ERR (-125)
#define MI_ERR (-126)

// #define DEF_FIFO_LENGTH 256 // FIFO size=64byte
#define DEF_FIFO_LENGTH 65 // FIFO size=64byte            //base 64

  struct TranSciveBuffer
  {
    uint8_t Command;
    uint16_t Length;
    uint8_t Data[DEF_FIFO_LENGTH];
  };

  // typedef uint16_t fsv9563_iic_rw_def(uint8_t DeviceAddr, uint8_t RegAddr, uint8_t *pBuffer, uint16_t NumByteToRead);
  typedef uint8_t fsv9563_iic_rw_def(uint8_t RegAddr, uint8_t *pBuffer);

  // void fsv9563_device_config(fsv9563_iic_rw_def *fsviic_rw_fnc[], HW_Pwr_Pin_Ctrl_def *hReset, uint8_t *buffer, uint8_t bufferleng, uint8_t *tagdetect);
  // void fsv9563_device_config(HW_Pwr_Pin_Ctrl_def *hReset, uint8_t *tagdetect);
  void fsv9563_device_config(fsv9563_iic_rw_def *fsviic_rw_fnc[2], HW_Pwr_Pin_Ctrl_def *hReset, uint8_t *tagdetect);

  void fsv9563_Timeout(uint32_t tick);
  void fsv9563_Receiver(uint8_t dat);
  int8_t fsv9563_Set_RW_op(Rfid_Cmd_def *Rfid_Cmd, int8_t cmd, uint8_t *data_rw, uint16_t offset, uint16_t nBrw);
  void fsv9563_Start(void);
  int16_t fsv9563_CtrlEx(Rfid_Cmd_def *Rfid_Cmd);
  void RFID_VIEWER(void);
  void Monitor_RfidReader(int8_t in);
#ifdef __cplusplus
}
#endif

/**
 * @}
 */
#endif /* __fsv9563_H */
       /****END OF FILE****/