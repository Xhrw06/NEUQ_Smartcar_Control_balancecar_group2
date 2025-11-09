#include "NEUQ_lib_include.h"
#include "stm32f4xx_hal.h"
#include "stdint.h"
#include <string.h>
#include "stm32f4xx_hal_crc.h"
//上位机串口数据解析函数
//串口标号：PC10 PC11，UART3
#define FRAME_HEAD1 0xAA    // 帧头1
#define FRAME_HEAD2 0x55    // 帧头2
#define FRAME_TAIL1 0xCC    // 帧尾1
#define FRAME_TAIL2 0x33    // 帧尾2

void ReceiveData_Init(void)
{
    NEUQ_Uart_init(UART_3,UART_BAUD_2000000);
    NEUQ_Uart_Enable_RX_Interrupt(UART_3,0);
}

// 全局数据包结构体
UART_Frame_T uart3_frame = {0};
//缓冲区与解析状态变量
uint8_t uart3_rx_buf[sizeof(UART_Frame_T)] = {0}; // 存储完整帧数据
uint8_t uart3_rx_idx = 0;                         // 当前接收字节索引
uint8_t uart3_parse_state = 0;                    // 解析状态：0-未找到头，1-找到head1，2-找到head2，3-接收数据中
uint16_t CRC16_Calculate(uint8_t *data, uint32_t len) {
    uint16_t crc = 0xFFFF;
    for (uint32_t i = 0; i < len; i++) {
        crc ^= (uint16_t)data[i];
        for (uint8_t j = 0; j < 8; j++) {
            if (crc & 0x0001) {
                crc = (crc >> 1) ^ 0xA001;
            } else {
                crc >>= 1;
            }
        }
    }
    return crc;
}

Car_Data ImgData;
void CarData_Process(Car_Data *ImgDataIn)//数据转移到ImgData中
{
    ImgData.confidence = ImgDataIn->confidence;
    ImgData.distance_to_Roundabout = ImgDataIn->distance_to_Roundabout;
    ImgData.flag_state = ImgDataIn->flag_state;
    ImgData.L_Length = ImgDataIn->L_Length;
    ImgData.L_Length_Next = ImgDataIn->L_Length_Next;
    ImgData.R_Roundabout_Next = ImgDataIn->R_Roundabout_Next;
    ImgData.R_Roundabout_Now = ImgDataIn->R_Roundabout_Now;
    ImgData.steer_angle = ImgDataIn->steer_angle;
}
