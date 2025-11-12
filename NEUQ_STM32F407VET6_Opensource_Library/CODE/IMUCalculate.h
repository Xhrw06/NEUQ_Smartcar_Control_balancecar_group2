#ifndef __IMUCALCULATE_H
#define __IMUCALCULATE_H
typedef struct {
    float ax_translationG;//加速度单位为G
    float ay_translationG;
    float az_translationG;
    float gx_translationDeg;//陀螺仪数据Degree per Second
    float gy_translationDeg;
    float gz_translationDeg;
} IMUTransferedData;
typedef struct {
    float roll;
    float pitch;
    float yaw;
} Attitude_t;
extern IMUTransferedData IMUTransData;
extern Attitude_t Attitude;
void GetIMUdata(void);
void IMUCalculateData(void);
void Attitude_Init(void);
void Print_Attitude(void);
void Set_Sample_Time(float sample_time);
void Get_Attitude(float *roll, float *pitch, float *yaw);
#endif