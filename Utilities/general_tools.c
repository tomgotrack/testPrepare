#include "general_tools.h"
#include "stdint.h"
#include "string.h"
#include <stdlib.h>

uint16_t utl_findlastkey(char *buff, char c, uint16_t leng){
  uint16_t i = 0, cap = 0xffff;
  for (i = 0; i < leng; i++){
    if (buff[i] == c) cap = i;
  }
  return cap;
}
uint16_t utl_findfirstkey(char *buff, char c, uint16_t leng){
  uint16_t i = 0, cap = 0xffff;
  for (i = 0; i < leng; i++){
    if (buff[i] == c) return i;
  }
  return cap;
}
uint16_t utl_findtotaltkey(char *buff, uint16_t leng, char c){
  uint16_t i = 0, j = 0;
  for (i = 0; i < leng; i++){
    if (buff[i] == c) j++;
  }
  return j;
}
////=======================================================================
///*
// * Function: gtool_separate_data_packets
// * Description: Hàm trả về số lượng ký tự đặc biệt.
// * Input:
// * Output:
// */
uint8_t gtool_separate_data_packets(uint8_t data_str[], char *data_indx[], uint8_t cnt_lim)
{
	uint8_t capture_cnt = 0;
	uint8_t start = 0;
	uint8_t i = 0;
	for (i = 0; data_str[i] != '\0' && capture_cnt < cnt_lim; i++)
	{
		if (data_str[i] == ',' || data_str[i] == '#')
		{
			data_str[i] = '\0';							 // Tách phần tử bằng cách đặt ký tự kết thúc chuỗi
			data_indx[capture_cnt++] = (char *)&data_str[start]; // Lưu vị trí bắt đầu của phần tử
			start = i + 1;								 // Bắt đầu của phần tử tiếp theo là vị trí sau dấu phẩy hoặc dấu thăng
		}
	}
	return capture_cnt;
}
////=======================================================================

void Replace_HumanUnReadable(uint8_t *buff, uint8_t leng, char c)
{
	uint8_t ii = 0;
	for (ii = 0; ii < leng; ii++)
	{
		if ((buff[ii] > 0x7E) || (buff[ii] < 0x20))
		{
			buff[ii] = c;
		}
	}
}

////=======================================================================
///*
// * Function: gtool_Plus_CheckSum
// * Description: Tính tổng các phần tử trong mảng và lấy byte thấp nhất.
// * Input:
// * Output:
// */
unsigned char gtool_Plus_CheckSum(unsigned char *array, uint8_t length)
{
  uint16_t sum = 0;
  uint8_t i = 0;
  for (i = 0; i <= length; i++)
  {
    sum += array[i];
  }
  return sum & 0xFF;
}
//=======================================================================
/*
 * Function: gtool_hex_to_string_array
 * Description: Hàm chuyển đổi giá trị hexa sang string .
 * Input:
 * Output:
 */
void gtool_hex_to_string_array(uint8_t *hex_array, uint8_t arr_length, uint8_t *str_array)
{
	uint8_t i = 0;
	for (i = 0; i < arr_length; i++)
	{
		if (((hex_array[i] & 0xf0) >> 4) < 0x0a)
			str_array[i * 2] = (hex_array[i] >> 4) + 48;
		else
			str_array[i * 2] = (hex_array[i] >> 4) + 55;

		if (((hex_array[i]) & 0x0f) < 0x0a)
			str_array[i * 2 + 1] = ((hex_array[i]) & 0x0f) + 48;
		else
			str_array[i * 2 + 1] = ((hex_array[i]) & 0x0f) + 55;
	}
	str_array[arr_length * 2] = '\0'; // Null-terminate the string
}


void gtool_hex_to_string_array_to_terminal(uint8_t *hex_array, uint8_t arr_length, terminal_putchar_def tputchar)
{
	uint8_t i = 0;
	if(tputchar == NULL){
    return;
	}
	for (i = 0; i < arr_length; i++)
	{
    if (((hex_array[i] & 0xf0) >> 4) < 0x0a)
      tputchar((hex_array[i] >> 4) + 48);
    else 
      tputchar((hex_array[i] >> 4) + 55);
    if (((hex_array[i]) & 0x0f) < 0x0a)
      tputchar(((hex_array[i]) & 0x0f) + 48); //str_array[i * 2 + 1] = ((hex_array[i]) & 0x0f) + 48;
    
    else
      tputchar(((hex_array[i]) & 0x0f) + 55); //str_array[i * 2 + 1] = ((hex_array[i]) & 0x0f) + 55;
	}
	//str_array[arr_length * 2] = '\0'; // Null-terminate the string
}

////=======================================================================

//=======================================================================
/*
 * Function: gtool_string_to_hex_array
 * Description: Hàm chuyển đổi dạng string sang hexa.
 * Input:
 * Output:
 */
uint8_t gtool_string_to_hex_array(const char *hex_array, char *str_array)
{
	uint8_t hex_length = strlen(hex_array);
	uint8_t text_length = 0; // Độ dài ban đầu của mảng str_array
	uint8_t decimal_value = 0;
	uint8_t i = 0;
	// Lặp qua từng cặp ký tự hexa và chuyển đổi thành số nguyên
	for (i = 0; i < hex_length; i += 2)
	{
		char hex_pair[3];
		hex_pair[0] = hex_array[i];
		hex_pair[1] = hex_array[i + 1];
		hex_pair[2] = '\0';
		decimal_value = strtol(hex_pair, NULL, 16); // Chuyển đổi từ hex sang decimal
		str_array[i >> 1] = (char)decimal_value;	// Dịch bit để chia i cho 2 và lấy chỉ số của mảng text
		text_length++;								// Tăng độ dài của mảng str_array sau mỗi lần thêm một ký tự
	}

	str_array[hex_length >> 1] = '\0'; // Kết thúc chuỗi

	return text_length; // Trả về độ dài của mảng str_array
}

////=======================================================================
/* Funtion: ring_buffer_push_frame
 * Description: hàm tạo ring buffer
 * Input:
 * output:
 */

 frame_ring_buffer_t *ring_buffer_create(uint8_t ring_size, uint32_t frame_size, uint8_t *pool, uint32_t pool_size)
 {
	 uint32_t offset = 0;
 
	 if (pool_size < sizeof(frame_ring_buffer_t) + ring_size * (sizeof(uint8_t *) + sizeof(uint32_t)) + ring_size * frame_size)
		 return NULL;
 
	 frame_ring_buffer_t *buf = (frame_ring_buffer_t *)(pool + offset);
	 offset += sizeof(frame_ring_buffer_t);
 
	 buf->frame_ring = (uint8_t **)(pool + offset);
	 offset += ring_size * sizeof(uint8_t *);
 
	 buf->frame_lengths = (uint32_t *)(pool + offset);
	 offset += ring_size * sizeof(uint32_t);
 
	 for (uint8_t i = 0; i < ring_size; i++) {
		 buf->frame_ring[i] = (uint8_t *)(pool + offset);
		 offset += frame_size;
	 }
 
	 buf->frame_head = 0;
	 buf->frame_count = 0;
	 buf->ring_size = ring_size;
	 buf->frame_size = frame_size;
 
	 return buf;
 }
 
 void ring_buffer_push_frame(frame_ring_buffer_t *buf, uint8_t *data, uint32_t length)
 {
	 if (length > 0 && length <= buf->frame_size && buf->frame_count < buf->ring_size)
	 {
		 memcpy(buf->frame_ring[buf->frame_head], data, length);
		 buf->frame_lengths[buf->frame_head] = length;
 
		 buf->frame_head = (buf->frame_head + 1) % buf->ring_size;
		 buf->frame_count++;
	 }
 }