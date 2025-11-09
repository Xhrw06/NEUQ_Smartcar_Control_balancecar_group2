#ifndef __MOTOR_H
#define __MOTOR_H
extern uint8_t Motor_Flag;
void Motor_start(void);
void Motor_stop(void);
void Motor_Init(void);
void Motor_Set_L(float OutNum);
void Motor_Set_R(float OutNum);
uint32_t Motor_Data_Process(float Target,uint8_t Motor_Select);
#endif