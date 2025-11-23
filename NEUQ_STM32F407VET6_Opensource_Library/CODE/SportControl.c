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
//0环，直接控制速度和角度
void L_SpeedControl(float Target,float average)//安全Target为0~1000
{
    L_SPEED.Kp = 0;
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
    R_SPEED.Kp = 0;
    R_SPEED.Ki = 0.2;
    R_SPEED.Kd = 0;
    R_SPEED.OutMax = 10000;
    R_SPEED.OutMin = -10000;
    R_SPEED.Target = Target;
    R_SPEED.Actual = average;
    PID_Increment_Calculate(&R_SPEED);
}

//0环，控制角度直立
void StandAngleControl(float Target,float Actual)
{  
    StandAnglePID.Kp = 250;
    StandAnglePID.Ki = 4;
    StandAnglePID.Kd = 1;
    StandAnglePID.OutMax = 10000;
    StandAnglePID.OutMin = -10000;
    StandAnglePID.Target = Target;
    StandAnglePID.Actual = Actual;  
    PID_Increment_Calculate(&StandAnglePID);
}
//速度环PID
void StandSpeedControl(float Target,float Actual)
{    
    StandSpeedPID.Kp = 0.02;
    StandSpeedPID.Ki = 0.00;
    StandSpeedPID.Kd = 0.02;
    StandSpeedPID.OutMax = 15;
    StandSpeedPID.OutMin = -15;
    StandSpeedPID.Target = Target;
    StandSpeedPID.Actual = Actual;
    PID_Increment_Calculate(&StandSpeedPID);
}
//位置环PID
void StandPlaceControl(float Target,float Actual)
{
    StandPlacePID.Kp = 0.03;
    StandPlacePID.Ki = 0.01;
    StandPlacePID.Kd = 0;
    StandPlacePID.OutMax = 0;
    StandPlacePID.OutMin = 0;
    StandPlacePID.Target = Target;
    StandPlacePID.Actual = Actual;
    PID_Increment_Calculate(&StandPlacePID);
}

//每转一圈计数器计数936.2个
//将L_SPEED的每次测量值和R_SPEED的每次测量值引出到外部，独立计算速度/速度偏差
float L_SPEEDCount_Pertick,R_SPEEDCount_Pertick;

void PIT_PIDService(void)
{
    //平均速度控制器
    //取速度平均值
    static float Targetspeed = 0;
    float l_speed_temp,r_speed_temp,average_speed,average_place;
    l_speed_temp = 100 * (-NEUQ_Encoder_Read(L_motor_encoder_TIM));
    r_speed_temp = 100 * (NEUQ_Encoder_Read(R_motor_encoder_TIM));
    NEUQ_Encoder_Clear(L_motor_encoder_TIM);
    NEUQ_Encoder_Clear(R_motor_encoder_TIM);
    average_speed = (l_speed_temp + r_speed_temp) / 2;
    average_place += average_speed;
    StandPlaceControl(0,average_place); 

    // StandSpeedControl(0,average_speed);
    StandSpeedControl(StandPlacePID.Out,average_speed);

    StandAngleControl(StandSpeedPID.Out,Attitude.pitch);
    // StandAngleControl(0,Attitude.pitch);

    // L_SpeedControl(StandAnglePID.Out,average_speed);//对左右平均速度PID
    // R_SpeedControl(StandAnglePID.Out,average_speed);//对左右平均速度PID
    // Motor_Set_L(-L_SPEED.Out);
    // Motor_Set_R(-R_SPEED.Out);
    Motor_Set_L(-StandAnglePID.Out);
    Motor_Set_R(-StandAnglePID.Out);
}


