/*非阻塞式按键设计，使用状态机方式
    通过主机轮询加均值滤波，实现按键的检测
    提交人：成型2401张胡杨*/
#include "NEUQ_lib_include.h"
// static uint8_t Key_Count;//中断计数
Key_State_Define Key_state = {0,0,0,0};
Key_Measure Key1 = {GPIO_High,GPIO_High,GPIO_High};
Key_Measure Key2 = {GPIO_High,GPIO_High,GPIO_High};
Key_Measure Key3 = {GPIO_High,GPIO_High,GPIO_High};
Key_Measure Key4 = {GPIO_High,GPIO_High,GPIO_High};
//按键初始化
void Key_Init(void)
{
    NEUQ_GPIO_init(PE9,GPIO_Mode_Input_Floating,GPIO_High);//Key1
    NEUQ_GPIO_init(PE8,GPIO_Mode_Input_Floating,GPIO_High);//Key2
    NEUQ_GPIO_init(PE7,GPIO_Mode_Input_Floating,GPIO_High);//Key3
    NEUQ_GPIO_init(PE10,GPIO_Mode_Input_Floating,GPIO_High);//Key4
}

//按键检测中断
//按键按下为低电平
static uint8_t Key_Count;
void pit1_callback2(void)
{
    Key_Count++;
    if (Key_Count >= 1)
    {
        Key_Count = 0;
        //Key读取
        Key1.Key_Test1 = Key1.Key_Test2;
        Key1.Key_Test2 = Key1.Key_Test3;
        Key1.Key_Test3 = NEUQ_GPIO_read(PA8);

        Key2.Key_Test1 = Key2.Key_Test2;
        Key2.Key_Test2 = Key2.Key_Test3;
        Key2.Key_Test3 = NEUQ_GPIO_read(PE8);

        Key3.Key_Test1 = Key3.Key_Test2;
        Key3.Key_Test2 = Key3.Key_Test3;
        Key3.Key_Test3 = NEUQ_GPIO_read(PE7);

        Key4.Key_Test1 = Key4.Key_Test2;
        Key4.Key_Test2 = Key4.Key_Test3;
        Key4.Key_Test3 = NEUQ_GPIO_read(PE10);


        // 连续2次低电平认为按下
        if (Key1.Key_Test2 == GPIO_Low && Key1.Key_Test3 == GPIO_Low)
        {
            Key_state.Key1_State = Pressing;
        }
        
        else if (Key_state.Key1_State == Pressing)
        {
            // 检测到释放（不需要连续3次）
            if (Key1.Key_Test3 == GPIO_High)
            {
                Key_state.Key1_State = Pressed;
            }
        }

        //Key2状态转移
        if (Key2.Key_Test2 == GPIO_Low && Key2.Key_Test3 == GPIO_Low)
        {
            Key_state.Key2_State = Pressing;
        }
        
        else if (Key_state.Key2_State == Pressing)
        {
            // 检测到释放（不需要连续3次）
            if (Key2.Key_Test3 == GPIO_High)
            {
                Key_state.Key2_State = Pressed;
            }
        }

        //Key3状态转移
        if (Key3.Key_Test2 == GPIO_Low && Key3.Key_Test3 == GPIO_Low)
        {
            Key_state.Key3_State = Pressing;
        }
        
        else if (Key_state.Key3_State == Pressing)
        {
            // 检测到释放（不需要连续3次）
            if (Key3.Key_Test3 == GPIO_High)
            {
                Key_state.Key3_State = Pressed;
            }
        }

        //Key4状态转移
        if (Key4.Key_Test2 == GPIO_Low && Key4.Key_Test3 == GPIO_Low)
        {
            Key_state.Key4_State = Pressing;
        }
        
        else if (Key_state.Key4_State == Pressing)
        {
            // 检测到释放（不需要连续3次）
            if (Key4.Key_Test3 == GPIO_High)
            {
                Key_state.Key4_State = Pressed;
            }
        }
    }
}