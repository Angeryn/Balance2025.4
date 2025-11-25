#ifndef __PIDMODE_H
#define __PIDMODE_H

#include "PID.h"
#include "stm32f10x.h"                  // Device header


//直立环输出计算
float Circle_Balance(void);

//速度环输出计算
float Circle_Velocity(void);

//封装转向环
float Circle_Turn(void);

//串级速度环直立环调控函数
void Cascade_Vel_Bal(void);

//封装转向环调控函数
void Turn(float Angle);

////结构体变量——位置控制
//extern PID_t LocationPID_A;
//extern PID_t LocationPID_B;
//extern PID_t LocationPID_C;
//extern PID_t LocationPID_D;

////结构体变量——速度控制
//extern PID_t SpeedPID_A;
//extern PID_t SpeedPID_B;
//extern PID_t SpeedPID_C;
//extern PID_t SpeedPID_D;

////结构体变量——串级控制位置环参数
//extern PID_t CascadePID_Location_A;
//extern PID_t CascadePID_Location_B;
//extern PID_t CascadePID_Location_C;
//extern PID_t CascadePID_Location_D;

////PID调控函数——位置调控
//void Motor_PIDLocation(void);

////PID调控函数——速度调控
//void Motor_PIDSpeed(void);

////PID调控函数——串级PID定位置定速度
//void Cascade_PIDPosition(float speed_target);

////PID输入位置行驶固定距离函数
//void PID_PositionMode(uint8_t *Mode,float TargetA,float TargetB,float TargetC,float TargetD);

////PID固定速度行驶函数
//void PID_SpeedMode(uint8_t *Mode,float TargetA,float TargetB,float TargetC,float TargetD);

////PID串级定速度定位置
//void PID_CascadePosition(uint8_t *Mode,float TargetA,float TargetB,float TargetC,float TargetD);

////PID模式停止函数
//void PID_Stop(uint8_t *Mode);
#endif
