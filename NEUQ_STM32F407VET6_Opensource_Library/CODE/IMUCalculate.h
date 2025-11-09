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

extern IMUTransferedData IMUTransData;

void GetIMUdata(void);
void IMUCalculateData(void);
#endif