#include "NEUQ_lib_include.h"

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
    IMUTransData.gz_translationDeg = MPU6050_gyro_transition(mpu6050_gyro_z);
}

//对姿态进行解算
void IMUCalculateData(void)
{
    GetIMUdata();
}

