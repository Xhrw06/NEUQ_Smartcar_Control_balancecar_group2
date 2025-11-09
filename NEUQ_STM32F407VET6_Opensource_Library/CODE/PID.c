#include "NEUQ_lib_include.h"

#include <math.h>
#define DeadBand_1 (float)5.0 //速度死区宽度
PID_t L_SPEED;//第三环左轮速度PID
PID_t R_SPEED;//第三环右轮速度PID
PID_t Differential_PID;//差速PID
PID_t AngleRate_PID;//角速度PID
/**
  * @brief  初始化PID控制器
  * @param  pid: PID结构体指针
  * @param  kp: 比例系数
  * @param  ki: 积分系数
  * @param  kd: 微分系数 
  * @param  out_max: 输出上限
  * @param  out_min: 输出下限
  * @retval 无
  */
void PID_Init(PID_t *pid)
{
    // 初始化变量
    pid->Target = 0.0f;
    pid->Actual = 0.0f;
    pid->Out = 0.0f;
    
    pid->LastActual = 0.0f;
    pid->LastLastActual = 0.0f;
    
    pid->Error0 = 0.0f;
    pid->Error1 = 0.0f;
    pid->Error2 = 0.0f;
    pid->ErrorInt = 0.0f;
}

/**
  * @brief  增量式PID计算（微分先行）
  * @param  pid: PID结构体指针
  * @param  target: 目标值
  * @param  actual: 实际值
  * @retval PID输出值
  */
float PID_Increment_Calculate(PID_t *pid)
{
    float increment = 0.0f;
    
    // 更新误差历史
    pid->Error2 = pid->Error1;
    pid->Error1 = pid->Error0;
    pid->Error0 = pid->Target - pid->Actual;
    
    // 更新实际值历史（用于微分先行）
    pid->LastLastActual = pid->LastActual;
    pid->LastActual = pid->Actual;
    
    // 增量式PID公式：
    // Δu(k) = Kp*[e(k)-e(k-1)] + Ki*e(k) + Kd*[e(k)-2e(k-1)+e(k-2)]
    // 微分先行版本：使用实际值的变化率代替误差的变化率
    increment = pid->Kp * (pid->Error0 - pid->Error1) + 
                pid->Ki * pid->Error0 + 
                pid->Kd * (pid->Actual - 2.0f * pid->LastActual + pid->LastLastActual);
    
    // 计算输出
    pid->Out += increment;
    
    // 输出限幅
    if (pid->Out > pid->OutMax) {
        pid->Out = pid->OutMax;
    } else if (pid->Out < pid->OutMin) {
        pid->Out = pid->OutMin;
    }
    
    return pid->Out;
}

/**
  * @brief  重置PID控制器
  * @param  pid: PID结构体指针
  * @retval 无
  */
void PID_Reset(PID_t *pid)
{
    pid->Out = 0.0f;
    pid->LastActual = 0.0f;
    pid->LastLastActual = 0.0f;
    pid->Error0 = 0.0f;
    pid->Error1 = 0.0f;
    pid->Error2 = 0.0f;
    pid->ErrorInt = 0.0f;
}

/**
  * @brief  设置PID参数
  * @param  pid: PID结构体指针
  * @param  kp: 比例系数
  * @param  ki: 积分系数
  * @param  kd: 微分系数
  * @retval 无
  */
void PID_SetParameters(PID_t *pid, float kp, float ki, float kd)
{
    pid->Kp = kp;
    pid->Ki = ki;
    pid->Kd = kd;
}