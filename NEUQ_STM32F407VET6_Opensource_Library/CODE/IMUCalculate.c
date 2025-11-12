#include "NEUQ_lib_include.h"
#include <math.h>
#define M_PI 3.1415926
#define ALPHA 0.98f    // 陀螺仪权重
#define BETA  (1.0f - ALPHA)  // 加速度计权重

IMUTransferedData IMUTransData;
//获取传感器的原始转换数据
void GetIMUdata(void)//在kalmanftter_updata中调用
{
    NEUQ_MPU6050_read_data();
    IMUTransData.ax_translationG = MPU6050_acc_transition(mpu6050_acc_x);
    IMUTransData.ay_translationG = MPU6050_acc_transition(mpu6050_acc_y);
    IMUTransData.az_translationG = MPU6050_acc_transition(mpu6050_acc_z);
    IMUTransData.gx_translationDeg = MPU6050_gyro_transition(mpu6050_gyro_x);
    IMUTransData.gy_translationDeg = MPU6050_gyro_transition(mpu6050_gyro_y);
    IMUTransData.gz_translationDeg = MPU6050_gyro_transition(mpu6050_gyro_z - yaw_anglespeed_offset)
                                        + 0.113;//微小补偿
}

// typedef struct {
//     float roll;
//     float pitch;
//     float yaw;
// } Attitude_t;
Attitude_t Attitude;
//采样时间
float dt = 0.01f;

//初始姿态角
void Attitude_Init(void)
{
    Attitude.roll = 0.0f;
    Attitude.pitch = 0.0f;
    Attitude.yaw = 0.0f;
}

void Calculate_Attitude_FromAcc_Deg(float ax,float ay,float az,
    float *roll_acc,float *pitch_acc)
{
    //计算滚转角
    *roll_acc = atan2f(ay,az) * 180.f / M_PI;

    //计算俯仰角
   float denominator = sqrtf(ay * ay + az * az);
    if (fabsf(denominator) > 0.001f) {
        *pitch_acc = atan2f(-ax, denominator) * 180.0f / M_PI;
    } 
    else {
        *pitch_acc = Attitude.pitch;
    }
}

//角度限制
float Constrain_Angle_Deg(float angle)
{
    while (angle > 180.0f) angle -= 360.0f;
    while (angle < -180.0f) angle += 360.0f;
    return angle;
}

//角度差值计算（处理360°跳变）
float Angle_Difference_Deg(float angle1, float angle2)
{
    float diff = angle1 - angle2;
    return Constrain_Angle_Deg(diff);
}

//互补滤波
void Complementary_Filter_Update_Improved(void)
{
    // static uint32_t last_time = 0;
    // uint32_t current_time = HAL_GetTick();
    
    // // 计算时间间隔
    // if (last_time == 0) {
    //     last_time = current_time;
    //     return;
    // }
    
    // dt = (current_time - last_time) / 1000.0f;
    // if (dt > 0.1f) dt = 0.01f;
    // last_time = current_time;
    
    // 从加速度计计算姿态角（度）
    float roll_acc, pitch_acc;
    Calculate_Attitude_FromAcc_Deg(
        IMUTransData.ax_translationG,
        IMUTransData.ay_translationG,
        IMUTransData.az_translationG,
        &roll_acc, &pitch_acc
    );
    
    // 计算加速度计和陀螺仪预测的角度差值
    float roll_diff = Angle_Difference_Deg(roll_acc, Attitude.roll);
    float pitch_diff = Angle_Difference_Deg(pitch_acc, Attitude.pitch);
    
    // 使用互补滤波修正陀螺仪的漂移
    Attitude.roll += IMUTransData.gx_translationDeg * dt + BETA * roll_diff;
    Attitude.pitch += IMUTransData.gy_translationDeg * dt + BETA * pitch_diff;
    Attitude.yaw += IMUTransData.gz_translationDeg * dt;
    
    // 限制角度范围
    Attitude.roll = Constrain_Angle_Deg(Attitude.roll);
    Attitude.pitch = Constrain_Angle_Deg(Attitude.pitch);
    Attitude.yaw = Constrain_Angle_Deg(Attitude.yaw);
}

//对姿态进行解算
void IMUCalculateData(void)
{
    GetIMUdata();
    Complementary_Filter_Update_Improved();
}

// 获取当前姿态角
void Get_Attitude(float *roll, float *pitch, float *yaw)
{
    *roll = Attitude.roll;
    *pitch = Attitude.pitch;
    *yaw = Attitude.yaw;
}

//设置采样时间
void Set_Sample_Time(float sample_time)
{
    dt = sample_time;
}

// 打印姿态信息
void Print_Attitude(void)
{
    static uint8_t print_count;
    print_count++;
    printf("Roll: %7.2f°, Pitch: %7.2f°, Yaw: %7.2f°,count:%d\r\n", 
           Attitude.roll, Attitude.pitch, Attitude.yaw,print_count);
}