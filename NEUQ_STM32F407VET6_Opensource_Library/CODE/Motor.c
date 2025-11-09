#include "../NEUQ_lib_include.h"
#include <math.h>
/*对电机的控制模块*/

//电机部分相关引脚定义
#define R_motor_EN (PA5)
#define R_motor_pwm (TIM2_CH3_PA2)
#define L_motor_EN (PC7)
#define L_motor_pwm (TIM8_CH1_PC6)                      

#define R_motor_encoder_TIM (Encoder_TIM4)
#define R_motor_encoder_CHA (Encoder_TIM4_PhaseA_PB6)
#define R_motor_encoder_CHB (Encoder_TIM4_PhaseB_PB7)

#define L_motor_encoder_TIM (Encoder_TIM3)
#define L_motor_encoder_CHA (Encoder_TIM3_PhaseA_PA6)
#define L_motor_encoder_CHB (Encoder_TIM3_PhaseB_PA7)

#define L_MOTOR (uint8_t)0
#define R_MOTOR (uint8_t)1
/*  参数：无
    特殊说明：电机初始默认正转，驱车前进*/
void Motor_Init(void)
{
    NEUQ_GPIO_init(L_motor_EN,GPIO_Mode_Output_PushPull,GPIO_High);//初始化L方向引脚 
    NEUQ_GPIO_init(R_motor_EN,GPIO_Mode_Output_PushPull,GPIO_Low);//初始化R方向引脚
    NEUQ_Encoder_init(L_motor_encoder_TIM,L_motor_encoder_CHA,L_motor_encoder_CHB);//初始化编码器
    NEUQ_Encoder_init(R_motor_encoder_TIM,R_motor_encoder_CHA,R_motor_encoder_CHB);//初始化编码器
    NEUQ_Encoder_Clear(L_motor_encoder_TIM);
    NEUQ_Encoder_Clear(R_motor_encoder_TIM);                                         
    NEUQ_PWM_init(L_motor_pwm,4000,0);//初始化电机输出占空比0%
    NEUQ_PWM_init(R_motor_pwm,4000,0);//初始化电机输出
}

uint8_t Motor_Flag = 0;//电机运动状态标志，0为停止，1为启动

void Motor_start(void)//电机启动
{
    Motor_Flag = 1;
    NEUQ_Delay_ms(2000);
    
}

void Motor_stop(void)//电机刹车
{
    Motor_Flag = 0;
    Motor_Set_L(0);
    Motor_Set_R(0);
    return;
}

uint32_t Motor_Data_Process(float Target,uint8_t Motor_Select)//此处传入车的驱动值，将float转为uint32
{
    uint32_t PWM_Duty;
    if (Target > 0)//车前进
    {
        if (Motor_Select == L_MOTOR)
        {
            NEUQ_GPIO_write(L_motor_EN,GPIO_High);
        }
        else if (Motor_Select == R_MOTOR)
        {
            NEUQ_GPIO_write(R_motor_EN,GPIO_Low);
        }
        PWM_Duty = (uint32_t)Target;//截断小数部分
        return PWM_Duty;
    }
    else if (Target < 0)//车后退
    {
        Target = fabs((double)Target);
        if (Motor_Select == L_MOTOR)
        {
            NEUQ_GPIO_write(L_motor_EN,GPIO_Low);                             
        }
        else if (Motor_Select == R_MOTOR)
        {
            NEUQ_GPIO_write(R_motor_EN,GPIO_High);
        }
        PWM_Duty = (uint32_t)Target;//截断小数部分
        return PWM_Duty;
    }
}

void Motor_Set_L(float OutNum)
{
    NEUQ_PWM_set_duty(L_motor_pwm,Motor_Data_Process(OutNum,L_MOTOR));
}

void Motor_Set_R(float OutNum)
{
    NEUQ_PWM_set_duty(R_motor_pwm,Motor_Data_Process(OutNum,R_MOTOR));
}
