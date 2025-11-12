/*********************************************************************************************************************
* NEUQ Library 即（东北大学秦皇岛分校 开源库）是一个基于官方 HAL 库的第三方开源库
* Copyright (c) 2025 NEUQ SmartCar Lab
*
* 本文件是 NEUQ Library 的一部分
*
* NEUQ Library 是免费软件
* 您可以根据自由软件基金会发布的 GPL（GNU General Public License，即 GNU通用公共许可证）的条款
* 即 GPL 的第3版（即 GPL3.0）或（您选择的）任何后来的版本，重新发布和/或修改它
*
* 本开源库的发布是希望它能发挥作用，但并未对其作任何的保证
* 甚至没有隐含的适销性或适合特定用途的保证
* 更多细节请参见 GPL
*
* 您应该在收到本开源库的同时收到一份 GPL 的副本
* 如果没有，请参阅<https://www.gnu.org/licenses/>
*
* 额外注明：
* 本开源库使用 GPL3.0 开源许可证协议 
* 欢迎各位使用并传播本程序 但修改内容时必须保留作者的版权声明（即本声明）
*
* 文件名称          NEUQ_Main
* 组织名称          东北大学秦皇岛分校 智能车实验室
* 版本信息          查看 libraries/doc 文件夹内 version 文件 版本说明
* 开发环境          MDK-ARM v5.38
* 适用平台          STM32F407VE
*
* 修改记录
* 日期              作者                备注
* 2025-09-05        张瑞        first version
********************************************************************************************************************/
#include "../Library/NEUQ_lib/NEUQ_lib_include.h"

// **************************** 代码区域 ****************************
void User_Main(void){
    NEUQ_Debug_init();// 初始化默认调试串口
    NEUQ_Delay_init();//延迟初始化函数
    // 此处编写用户代码 例如外设初始化代码等
    uint8_t mpu_init_state = NEUQ_MPU6050_init();
    if (mpu_init_state == 0) {
        printf("MPU6050InitFail!\r\n");
        while(1); // 初始化失败则停机
    }
    printf("MPU6050InitSuccess!\r\n");
    Attitude_Init();
    Set_Sample_Time(0.01);
    printf("IMU Attitude Solution Start...\r\n");
    // printf("正在进行陀螺仪零偏校准，请保持传感器静止...\r\n");
    // mpu_solve_zero();
    // printf("校准完成!偏差：%f\r\n",yaw_anglespeed_offset);
    Motor_Init();
    printf("屏幕按键初始化/...\r\n");
    NEUQ_LCD200_init();
    Key_Init();
    Create_Menu();
    printf("按键屏幕初始化完成！\r\n");
    
    PID_Init(&L_SPEED);
    PID_Init(&R_SPEED);
    PID_Init(&StandAnglePID);
    
    NEUQ_PIT_init_ms(PIT_CH1,5);
    NEUQ_PIT_init_ms(PIT_CH2,10);
    printf("Init Finish.\r\n");//初始化成功输出
    Motor_start();
    printf("Motor Start.\r\n");
    // 此处编写用户代码 例如外设初始化代码等
    while(1){
        // 此处编写需要循环执行的代码
        Display_Menu();
        // 此处编写需要循环执行的代码
    }
}