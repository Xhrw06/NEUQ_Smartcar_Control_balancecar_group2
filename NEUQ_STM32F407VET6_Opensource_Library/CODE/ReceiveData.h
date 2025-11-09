#ifndef RECEIVEDATA_H
#define RECEIVEDATA_H
//上位机解析函数
enum flag_state_choice{
    In_Roundabout = (uint8_t)0,//在环岛或曲线中，未侦测到前方变化
    Next_OutRoundabout = (uint8_t)1,//在环岛或曲线中，侦测到即将出环岛或曲线
    On_Straightroad = (uint8_t)2,//在直道上，未侦测到前方变化
    Next_In_Roundabout = (uint8_t)3//下一时刻即将进入环岛或曲线
};//flag_state
typedef struct {
    //当前车辆位置状态,从flag_state_choice选择
    uint8_t flag_state;

    //转向角，127度~-127度
    int8_t steer_angle;

    //到环岛的距离，单位：mm
    uint16_t distance_to_Roundabout;
    
    //当前环岛半径，单位：mm
    //进入环岛时，下一环岛的半径R_Roundabout_Next应清零，同时输出当前环岛半径，侦测到连续环岛再写入R_Roundabout_Next新数据
    uint16_t R_Roundabout_Now;

    //下一环岛半径，单位：mm
    uint16_t R_Roundabout_Next;

    //当前直线道路长度,单位：mm,范围：0~25535，输出注意限幅
    uint8_t L_Length;

    //预测的下一直线道路长度，单位：mm，范围：0~25535
    uint8_t L_Length_Next;

    //图像置信度
    uint8_t confidence;
} Car_Data;
typedef struct {
    uint8_t head1;
    uint8_t head2;
    uint8_t data_len;
    Car_Data data;
    uint16_t crc16;
    uint8_t tail1;
    uint8_t tail2;
} UART_Frame_T;//数据包格式
extern UART_Frame_T uart3_frame;
extern uint8_t uart3_rx_buf[sizeof(UART_Frame_T)];
extern uint8_t uart3_rx_idx;
extern uint8_t uart3_parse_state;
extern Car_Data ImgData;
uint16_t CRC16_Calculate(uint8_t *data, uint32_t len);
void ReceiveData_Init(void);
void CarData_Process(Car_Data *ImgDataIn);

#endif