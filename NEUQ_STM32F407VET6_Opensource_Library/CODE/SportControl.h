#ifndef __SPORTCONTROL_H
#define __SPORTCONTROL_H
static float Targetspeed;//前进目标速度
void L_SpeedControl(float Target,float average);
void R_SpeedControl(float Target,float average);
void PIT_PIDService(void);
#endif 