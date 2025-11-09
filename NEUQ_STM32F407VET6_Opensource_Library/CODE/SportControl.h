#ifndef __SPORTCONTROL_H
#define __SPORTCONTROL_H
void L_SpeedControl(float Target,float average);
void R_SpeedControl(float Target,float average);
void DifferentialControl(float Target);
void AngleRate_Control(float Target);
void PIT_PIDService(void);
void SpeedProcess(Car_Data *cdata);
typedef struct {
    float AngleSet;//角度差速控制
    float AvangeSpeed;//双轮差速前速度控制
    uint8_t Safe_Flag;//运行安全标志位，防止出现安全事故
} ProcessedData_t;//处理完成的数据
extern ProcessedData_t ProcessedData;
#endif 