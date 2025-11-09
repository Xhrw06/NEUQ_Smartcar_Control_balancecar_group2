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
    Differential_PID.Actual = ImgData.steer_angle;//还没有经过数据处理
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
    //数据处理
    // SpeedProcess(&ImgData);

    //平均速度控制器
    //取速度平均值
    float l_speed_temp,r_speed_temp,average_speed;
    l_speed_temp = 100 * (-NEUQ_Encoder_Read(L_motor_encoder_TIM));
    r_speed_temp = 100 * (NEUQ_Encoder_Read(R_motor_encoder_TIM));
    NEUQ_Encoder_Clear(L_motor_encoder_TIM);
    NEUQ_Encoder_Clear(R_motor_encoder_TIM);
    average_speed = (l_speed_temp + r_speed_temp) / 2;
    L_SpeedControl(ProcessedData.AvangeSpeed,average_speed);//对左右平均速度PID
    R_SpeedControl(ProcessedData.AvangeSpeed,average_speed);//对左右平均速度PID

    //差速PD控制器
    // DifferentialControl(ImgData.steer_angle);
    DifferentialControl(0.f);
    //角速度控制器PI
    AngleRate_Control(Differential_PID.Out);
    // AngleRate_Control(0);
    
    //最终输出
    Motor_Set_L(/*L_SPEED.Out*/ - AngleRate_PID.Out);
    Motor_Set_R(/*R_SPEED.Out*/ + AngleRate_PID.Out);
}

ProcessedData_t ProcessedData;
//回传数据处理,实际应传入ImgData
void SpeedProcess(Car_Data *cdata)
{
    
    //速度控制计算
    //直线加速,目标最大速度为300,设定最大探测距离为4000mm
    if (cdata->flag_state == On_Straightroad)
    {
        ProcessedData.AvangeSpeed = 300.f - (4000 - cdata->L_Length) * 0.05;
    }

}