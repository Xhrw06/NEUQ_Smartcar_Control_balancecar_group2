#ifndef __PID_H__
#define __PID_H__
typedef struct {
    float Target;
    float Actual;
    float Out;

    float LastActual; //用于微分先行
    float LastLastActual;

    float Kp;
    float Ki;
    float Kd;

    float Error0;
    float Error1;
    float Error2;
    float ErrorInt;

    float OutMax;
    float OutMin;
} PID_t;
extern PID_t L_SPEED;//左轮速度PID
extern PID_t R_SPEED;//右轮速度PID
extern PID_t StandAnglePID;
extern PID_t StandSpeedPID;
extern PID_t StandPlacePID;
void PID_Init(PID_t *pid);
float PID_Increment_Calculate(PID_t *pid);
void PID_Reset(PID_t *pid);
void PID_SetParameters(PID_t *pid, float kp, float ki, float kd);
#endif
