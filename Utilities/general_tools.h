#ifndef _GENERAL_TOOLS_
#define _GENERAL_TOOLS_
//#include "bsp_specific_cpu.h"
#include "stdint.h"
#define ALIGN_LEFT 0
#define ALIGN_RIGHT 1


typedef struct {
    uint8_t **frame_ring;
    uint32_t *frame_lengths;
    uint8_t frame_head;
    uint8_t frame_count;
    uint8_t ring_size;
    uint32_t frame_size;
} frame_ring_buffer_t;

void ring_buffer_push_frame(frame_ring_buffer_t *buf, uint8_t *data, uint32_t length);
frame_ring_buffer_t *ring_buffer_create(uint8_t ring_size, uint32_t frame_size, uint8_t *pool, uint32_t pool_size);


typedef void (*terminal_putchar_def)(uint8_t);
unsigned char gtool_Plus_CheckSum(unsigned char *array, uint8_t length);

void Replace_HumanUnReadable(uint8_t *buff, uint8_t leng, char c);
void viewpackage_hex(char *prefix_msg, uint8_t *inpbuf, uint32_t length, uint8_t bytenmb_in_Line);

uint8_t gtool_separate_data_packets(uint8_t  data_str[], char *data_indx[], uint8_t cnt_lim);
void gtool_hex_to_string_array(uint8_t *hex_array, uint8_t arr_length, uint8_t *str_array);    //
uint8_t gtool_string_to_hex_array(const char *hex_array, char *str_array);
void gtool_hex_to_string_array_to_terminal(uint8_t *hex_array, uint8_t arr_length,  terminal_putchar_def tputchar);

// void gt_cnv_integer_to_string(int32_t x, char *x_str, uint8_t x_str_len, uint8_t alignment);
// void gt_cnv_float_to_string(float x, char *x_str, uint8_t x_str_len, uint8_t alignment);
// uint8_t gt_tool_maxim8Bit_cs(uint8_t * dat, uint16_t siz);
// uint8_t gt_or_cs(uint8_t *buff, uint16_t leng);
uint16_t utl_findlastkey(char *buff, char c, uint16_t leng);
uint16_t utl_findtotaltkey(char *buff, uint16_t leng, char c);
uint16_t utl_findfirstkey(char *buff, char c, uint16_t leng);
#endif
