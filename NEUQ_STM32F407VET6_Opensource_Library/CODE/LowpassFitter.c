#include "NEUQ_lib_include.h"
//低通滤波器
//k:滤波强度，0~1
float LowPass(float k,float Data_Now)
{
    static float Data_Last; //上一次的输出
    static float Data_This; //本次输入
    float out; //本次输出
    Data_This = Data_Now;
    out = k * Data_This + (1 - k) * Data_Last;
    Data_Last = out;
    return out;
}