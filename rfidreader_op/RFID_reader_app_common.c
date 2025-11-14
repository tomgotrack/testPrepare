#include "RFID_reader_app_common.h"
#include "RFID_reader_driv.h"
#include "general_tools.h"
#include "RFID_reader_app_config.h"

#include "bsp_handle_led.h"
#include "bsp_handle_buzzer.h"
#include "bsp_uart.h"
#include "bsp_tm.h"
#include "bsp_flash.h"
#include "bsp_spi_rfchipset.h"
uint8_t delete_data_flag = 1;
int16_t general_cmd_handle(char *general_cmd_ptr, uint16_t ln);

#define DATA_INDEX_CNT 18 // base 15
typedef struct
{
    uint8_t data_receive_cmd_flag : 1;
    uint8_t data_rfid_flag : 1;

} bsp_one_bit_flag;

bsp_one_bit_flag debug_device = {0};

static uint8_t send_data_status_flag = 0;

void Driver_Change_Event(void)
{
    send_data_status_flag = 1;
}

uint8_t bsp_debug_rfid(void)
{
    return debug_device.data_rfid_flag;
}
void RFID_reader_app_introduction(void)
{
    DebugInfoString0(DEVICE_NAME, strlen(DEVICE_NAME));
    DebugInfoString0(",", 1);
    DebugInfoString0(FW_REVISION, strlen(FW_REVISION));
    DebugInfoString0("#\n", 2);
}
//=======================================================================
/*
 * Function: RFID_reader_app_common_init
 * Description: Hàm khởi tạo các chức năng chính, UART, SPI, led, buzzer.
 * Input:
 * Output:
 */
void RFID_reader_app_common_init(void)
{
    bsp_api_multi_pwm_config();
    bsp_handle_gpio_led_init();
    bsp_pwm_buzzer_init();
    bsp_RS232_open(115200);
    bsp_DB9_open(115200);
    bsp_gd32e23xx_fsv9563inf_init();
    bsp_pwm_buzzer_speak(1, 500);
}


//=======================================================================
/*
 * Function: RFID_reader_QCVN31_RS232_receiving_data
 * Description: Hàm chính xử lý dữ liệu nhận từ Host (RX UART0).
 * Input:
 * Output:
 */
static uint32_t speak_time = 0;

static char *rs232_cmd_ptr = NULL;
static char *cmd_tk_ptr = NULL;

void RFID_reader_rs232cmd_handle(void)
{
    // start frame work
    if (rs232_cmd_ptr)
    {
        int16_t ret = 0;
        uint32_t idx = 0;
        //
        if (cmd_tk_ptr == NULL)
        {
            cmd_tk_ptr = rs232_cmd_ptr;
        }
        idx = utl_findfirstkey(cmd_tk_ptr, '#', strlen(cmd_tk_ptr));
        if (idx && idx != 0xffff)
        {
            cmd_tk_ptr[idx] = 0;
        }
        else
            cmd_tk_ptr = NULL;
        //
        if (cmd_tk_ptr)
        {
            ret = general_cmd_handle(cmd_tk_ptr, strlen(cmd_tk_ptr));
            cmd_tk_ptr = &cmd_tk_ptr[idx + 1];
        }
        else
        {
            cmd_tk_ptr = NULL;
            rs232_cmd_ptr = NULL;
        }
    }
    if (bsp_pwm_buzzer_biping() && (bsp_systick_get() - speak_time >= 70000))
    {
        bsp_pwm_buzzer_mute();
    }
}
uint8_t RFID_reader_general_cmd_adding(uint8_t srcidx, uint8_t *data_bufer, uint32_t len)
{
    static char usrcmd[256] = {0};
    if (!data_bufer || !len)
        return 1;
    if (rs232_cmd_ptr == NULL && len < 255)
    {
        rs232_cmd_ptr = usrcmd;
        memcpy(rs232_cmd_ptr, data_bufer, len);
        rs232_cmd_ptr[len] = 0;
    }
    else
    {
        return 1;
    }
    return 1;
}
/*
return:
   0: every done
  -1: not found '#'
  -2: the number of fields too larger
  -3: cmd not match
  -4: param cnt not correct
  -5: param text not match
  -6: cmd not defined
  -7: buffer have not data
  greater than 0: payload length
*/
int16_t general_cmd_handle(char *general_cmd_ptr, uint16_t ln)
{

    char general_cmd[256] = {0};
    uint32_t cmdlength = 0;
    uint16_t params_cnt = 0;
    uint16_t i = 0;
    char *Parameters[DATA_INDEX_CNT] = {NULL};
    uint8_t Parameter_leng[DATA_INDEX_CNT] = {0};

    cmdlength = ln;
    params_cnt = utl_findtotaltkey(general_cmd_ptr, cmdlength, ',') + 1;
    if (params_cnt >= DATA_INDEX_CNT)
        return -2;

    general_cmd_ptr[cmdlength] = 0;
    memcpy(general_cmd, general_cmd_ptr, cmdlength);

    for (i = 0; i < params_cnt; i++)
    {
        if (i == 0)
            Parameters[i] = strtok(general_cmd, ",");
        else
            Parameters[i] = strtok(NULL, ",");

        if (Parameters[i])
        {
            Parameter_leng[i] = strlen(Parameters[i]);
            if (debug_device.data_receive_cmd_flag == 1)
                printf("%d/%d<%s>,%d\n", i, params_cnt, Parameters[i], Parameter_leng[i]);
        }
        else
            break;
    }

    // correct cmd
    if (!strncmp(Parameters[0], "debug", Parameter_leng[0]) && Parameter_leng[0] == 5)
    {

        if (params_cnt == 2)
        {
            // debug,cmd#
            if (!strncmp(Parameters[1], "cmd", Parameter_leng[1]) && Parameter_leng[1] == 3)
            {
                debug_device.data_receive_cmd_flag = ~debug_device.data_receive_cmd_flag;
            }
            // debug,rfid#
            else if (!strncmp(Parameters[1], "rfid", Parameter_leng[1]) && Parameter_leng[1] == 4)
            {
                debug_device.data_rfid_flag = ~debug_device.data_rfid_flag;
                Rfid_Reader_Monitor(debug_device.data_rfid_flag);
            }
            else
                return -5;
        }
        else
            return -4;
    }
    else if (!strncmp(Parameters[0], "rfreadercmd", Parameter_leng[0]) && Parameter_leng[0] == 11)
    {
        if (params_cnt == 2)
        {
            // rfreadercmd,ping#
            if (!strncmp(Parameters[1], "ping", Parameter_leng[1]) && Parameter_leng[1] == 4)
            {
                speak_time = bsp_systick_get();
            }
            // debug,rfid#
            else if (!strncmp(Parameters[1], "info", Parameter_leng[1]) && Parameter_leng[1] == 4)
            {
                RFID_reader_app_introduction();
            }
            else if (!strncmp(Parameters[1], "rfstart", Parameter_leng[1]) && Parameter_leng[1] == 7)
            {
                Rfid_Reader_startstop(MOD_START);
            }
            else if (!strncmp(Parameters[1], "rfstop", Parameter_leng[1]) && Parameter_leng[1] == 6)
            {
                Rfid_Reader_startstop(MOD_STOP);
            }
            else
                return -5;
        }
        else
            return -4;
    }
    // buzzerspeak,3,500##
    else if (!strncmp(Parameters[0], "buzzerspeak", Parameter_leng[0]) && Parameter_leng[0] == 11)
    {
        if (params_cnt == 3)
        {
            uint8_t b_cycle_cnt = 0;
            uint16_t b_cycle = 0;
            b_cycle_cnt = atoi(Parameters[1]);
            b_cycle = atoi(Parameters[2]);
            bsp_pwm_buzzer_speak(b_cycle_cnt, b_cycle);
            if (b_cycle_cnt == 0 && b_cycle)
            {
                speak_time = bsp_systick_get();
            }
        }
        else
            return -4;
    }
    // rfreader,<read/write>,<block pos>,<dat-string>#
    else if (!strncmp(Parameters[0], "rfreader", Parameter_leng[0]) && Parameter_leng[0] == 8)
    {
        if (params_cnt == 4)
        {
            if (!strncmp(Parameters[1], "write", Parameter_leng[1]) && Parameter_leng[1] == 5)
            {
                Rfid_Reader_Write_op((uint8_t *)Parameters[3], Parameter_leng[3], atoi(Parameters[2]));
            }
            // rfreader,writehex,0,393837363534333231##
            else if (!strncmp(Parameters[1], "writehex", Parameter_leng[1]) && Parameter_leng[1] == 8)
            {
                char text_array[64] = {0};
                uint8_t leng_text_array = gtool_string_to_hex_array(Parameters[3], text_array);
                Rfid_Reader_Write_op((uint8_t *)text_array, leng_text_array, atoi(Parameters[2]));
            }
            else if (!strncmp(Parameters[1], "read", Parameter_leng[1]) && Parameter_leng[1] == 4)
            {
                uint16_t blk_nmb = atoi(Parameters[3]);
                if (blk_nmb > 16)
                {
                    return -5;
                }
                Rfid_Reader_Read_op(NULL, 4 * blk_nmb, atoi(Parameters[2]));
                Rfid_Reader_Read_Done_Register_cb(Rfid_Reader_read_complete);
            }
            else
                return -5;
        }
        else
            return -4;
    }
    // rfreaderqcvn31,<write>,name,lic#
    // rfreaderqcvn31,write,Nguyen Van F,R&D123456789##
    else if (!strncmp(Parameters[0], "rfreaderqcvn31", Parameter_leng[0]) && Parameter_leng[0] == 14)
    {
        if (params_cnt == 4)
        {
            char text_array[64] = {0};
            memcpy(text_array, Parameters[3], strlen(Parameters[3])); // lic
            text_array[15] = gtool_Plus_CheckSum((unsigned char *)&text_array[0], 14);

            memcpy(&text_array[16], Parameters[2], strlen(Parameters[2])); // name
            text_array[59] = gtool_Plus_CheckSum((unsigned char *)&text_array[16], 42);
            Rfid_Reader_Write_op((uint8_t *)text_array, 64, 0);
        }
        else
            return -4;
    }
    // led,2,30,50#
    // led,255,<Led0_duty_on>,<Led1_duty_on>,<Led2_duty_on>,<Led3_duty_on>#
    else if (!strncmp(Parameters[0], "led", Parameter_leng[0]) && Parameter_leng[0] == 3)
    {
        if (params_cnt == 4) // led,0,5,59#
        {
            uint8_t i = 0;
            uint32_t led_ind = 0;
            led_ind = atoi(Parameters[1]);

            if ((led_ind >= LED_TOTAL_NUMBER))
            {
                for (i = 0; i < LED_TOTAL_NUMBER; i++)
                {
                    bsp_handle_gpio_led_flash(i, 3, 0);
                }
                bsp_handle_gpio_led_RGB(0, 0, 0);
            }
            else
                bsp_handle_gpio_led_flash(led_ind, atoi(Parameters[2]), atoi(Parameters[3]));
        }
        else if (params_cnt == 11)
        {
            uint32_t led_ind = 0;
            char *color_name = Parameters[10];
            led_ind = atoi(Parameters[1]);
            if (led_ind == 255)
            {
                for (int i = 0; i < LED_TOTAL_NUMBER; i++)
                {
                    char *p = Parameters[2 + i];
                    if (strcmp(p, "-") != 0)
                    {
                        char *endptr;
                        long v = strtol(p, &endptr, 10);

                        if (*endptr != '\0' || v < 0 || v > 100)
                        {
                            return -5;
                        }
                    }
                }
                uint8_t found = 0;
                for (int i = 0; i < COLOR_TABLE_SIZE; i++)
                {
                    if (strcmp(color_name, "-") != 0)
                    {
                        if (strcmp(color_name, color_table[i].name) == 0)
                        {
                            found = 1;
                            break;
                        }
                    }
                    else
                        found = 1;
                }
                if (!found)
                {
                    return -5;
                }

                for (int i = 0; i < LED_TOTAL_NUMBER; i++)
                {
                    uint8_t duty;
                    if (strcmp(Parameters[2 + i], "-") == 0)
                    {
                        ;
                    }

                    else
                    {
                        duty = (uint8_t)atoi(Parameters[2 + i]);
                        bsp_handle_gpio_led_flash(i, 0, duty);
                    }
                }

                for (int i = 0; i < COLOR_TABLE_SIZE; i++)
                {

                    if (strcmp(color_name, color_table[i].name) == 0)
                    {

                        bsp_handle_gpio_led_RGB(color_table[i].r, color_table[i].g, color_table[i].b);
                        break;
                    }
                }
            }
        }
        else
            return -4;
    }
    else if (!strncmp(Parameters[0], "rf_reset", Parameter_leng[0]) && Parameter_leng[0] == 8)
    {
        if (params_cnt == 1)
        {
            BSP_SW_RESET();
        }
        else
            return -4;
    }
    // ledrgbhex,80,FF,56#
    else if (!strncmp(Parameters[0], "ledrgbhex", Parameter_leng[0]) && Parameter_leng[0] == 9)
    {
        if (params_cnt == 4)
        {
            uint8_t rgb[3];
            for (int i = 0; i < 3; i++)
            {
                char *endptr = NULL;
                long val = strtol(Parameters[i + 1], &endptr, 16);
                if (*endptr != '\0' || val < 0 || val > 0xFF)
                {
                    return -5;
                }

                rgb[i] = (uint8_t)val;
            }

            bsp_handle_gpio_led_RGB(rgb[0], rgb[1], rgb[2]);
        }
        else
            return -4;
    }
    //
    else if (!strncmp(Parameters[0], "ledrgb", Parameter_leng[0]) && Parameter_leng[0] == 6)
    {
        if (params_cnt == 2)
        {
            char *color_name = Parameters[1];
            uint8_t found = 0;

            for (int i = 0; i < COLOR_TABLE_SIZE; i++)
            {
                if (strcmp(color_name, color_table[i].name) == 0)
                {

                    bsp_handle_gpio_led_RGB(color_table[i].r, color_table[i].g, color_table[i].b);

                    found = 1;
                    break;
                }
            }
            if (!found)
            {

                return -3;
            }
        }
        else
            return -4;
    }

    else
    {

        return -3;
    }

    return 0;
}

//=======================================================================
void Rfid_Reader_read_complete(uint8_t *buf, uint16_t leng)
{
    bsp_RS232_send_char(0x02);
    gtool_hex_to_string_array_to_terminal(buf, 4 * leng, &bsp_RS232_send_char); // strlen(buf)
    bsp_RS232_send_char(0x03);
}

//=======================================================================
/*
 * Function: RFID_reader_QCVN31_RS232_sending_data
 * Description: Hàm chính xử lý truyền dữ liệu sang Host (TX UART0).
 * Input:
 * Output:
 */
void RFID_reader_QCVN31_RS232_sending_data(void)
{
    static uint8_t data_hex_to_string[123] = {0};
    rfid_reader_def *readerData;

    switch (send_data_status_flag)
    {
    case 0:

        break;
    case 1:

        // lấy dữ liệu
        readerData = Rfid_Reader_MsgData_get();

        if (strlen((char *)readerData->qcvn31->DriverLicense) == 0 && strlen((char *)readerData->qcvn31->DriverName) == 0)
        {
            data_hex_to_string[0] = 0x01;
            memcpy(&data_hex_to_string[1], readerData->qcvn31->DriverTag, 8);
            data_hex_to_string[9] = 0x04;
            bsp_RS232_send_data(data_hex_to_string, 10);
        }
        else
        {
            // Thêm 0x02 vào đầu mảng
            data_hex_to_string[0] = 0x02;

            // chuyển đổi để truyền sang Host
            gtool_hex_to_string_array(readerData->qcvn31->DriverLicense, 15, &data_hex_to_string[1]);
            gtool_hex_to_string_array(&readerData->qcvn31->crc_0, 1, &data_hex_to_string[31]);
            gtool_hex_to_string_array(readerData->qcvn31->DriverName, 43, &data_hex_to_string[33]);
            gtool_hex_to_string_array(&readerData->qcvn31->crc_1, 1, &data_hex_to_string[119]);

            // Thêm 0x03 vào cuối mảng
            data_hex_to_string[121] = 0x03;
            data_hex_to_string[122] = '\0';

            bsp_RS232_send_data(data_hex_to_string, 122);
        }
        send_data_status_flag = 0;

        break;
    default:
        send_data_status_flag = 0;
        break;
    }
}
//=======================================================================
/*
 * Function: RFID_reader_QCVN31_DB9_receiving_data
 * Description: Hàm chính xử lý truyền dữ liệu nhận từ UART1 (RX UART1).
 * Input:
 * Output:
 */
//void RFID_reader_QCVN31_DB9_receiving_data(void)
//{
//    if (DB9_rx_wait == 0 && DB9_rx_cnt > 0)
//    {

//        send_data_status_flag = 2;
//    }
//}
//=======================================================================

void RFID_reader_db9_communication_idd(void){
  static uint8_t uidd[12] = {0}, i = 0;
  static uint8_t uidd_msg[36] = {0};
  bsp_cpu_uid(uidd);
  sprintf((char*)uidd_msg, "idd,%02x", (uint16_t)(uidd[0]&0x00ff));
  for (i = 1; i < 12; i++){
    sprintf((char*)&uidd_msg[strlen((char*)uidd_msg)], "%02x", (uint16_t)(uidd[i]&0x00ff));
  }
  bsp_DB9_send_data(uidd_msg, strlen((char*)uidd_msg));
}

