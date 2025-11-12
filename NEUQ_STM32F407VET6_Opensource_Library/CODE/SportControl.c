#include "NEUQ_lib_include.h"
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

//Outmax Outmin要根据实际稳定的最大加速度调试
//最内环，直接控制速度
void L_SpeedControl(float Target,float average)//安全Target为0~1000
{
    L_SPEED.Kp = 6;
    L_SPEED.Ki = 0.2;
    L_SPEED.Kd = 0;
    L_SPEED.OutMax = 10000;
    L_SPEED.OutMin = -10000;
    L_SPEED.Target = Target;
    L_SPEED.Actual = average;
    PID_Increment_Calculate(&L_SPEED);
}
void R_SpeedControl(float Target,float average)//安全Target为0~1000
{
    
    R_SPEED.Kp = 6;
    R_SPEED.Ki = 0.2;
    R_SPEED.Kd = 0;
    R_SPEED.OutMax = 10000;
    R_SPEED.OutMin = -10000;
    R_SPEED.Target = Target;
    R_SPEED.Actual = average;
    PID_Increment_Calculate(&R_SPEED);
}

//转向控制
void DifferentialControl(float Target)//外环差速控制
{
    Differential_PID.Kp = 10;
    Differential_PID.Ki = 0;
    Differential_PID.Kd = 0;
    Differential_PID.OutMax = 127;
    Differential_PID.OutMin = -127;
    Differential_PID.Actual = 0;//还没有经过数据处理
    Differential_PID.Target = Target;
    PID_Increment_Calculate(&Differential_PID);                                                        
}

void AngleRate_Control(float Target)//角速度控制
{
    AngleRate_PID.Kp = 50;
    AngleRate_PID.Ki = 1;
    AngleRate_PID.Kd = 0;
    AngleRate_PID.OutMax = 1000;
    AngleRate_PID.OutMin = -1000;
    float z;
    z = LowPass(0.8,IMUTransData.gz_translationDeg) - 0.673;//实际调整的稳态偏差
    AngleRate_PID.Actual = z;//由陀螺仪输出
    AngleRate_PID.Target = Differential_PID.Out;
    PID_Increment_Calculate(&AngleRate_PID);
}

void PIT_PIDService(void)
{
    Motor_Set_L(/*L_SPEED.Out*/ - AngleRate_PID.Out + 100);
    Motor_Set_R(/*R_SPEED.Out*/ + AngleRate_PID.Out + 100);
}


