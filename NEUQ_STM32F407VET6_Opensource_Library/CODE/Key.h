#ifndef __KEY_H
#define __KEY_H
enum Key_State_Classify{
    Not_Press = 0,//未按下
    Pressing = 1,//正在按
    Pressed = 2//按完释放
};
typedef struct { 
    uint8_t Key1_State;  //Menu_Up
    uint8_t Key2_State;  //Menu_Down
    uint8_t Key3_State;  //Meun_Go
    uint8_t Key4_State;  //待定
} Key_State_Define;
typedef struct {
    uint8_t Key_Test1;
    uint8_t Key_Test2;
    uint8_t Key_Test3;
} Key_Measure;//连续检测3次
extern Key_State_Define Key_state;
extern Key_Measure Key1;
extern Key_Measure Key2;
extern Key_Measure Key3;
extern Key_Measure Key4;
void Key_Init(void);
void pit1_callback2(void);
#endif