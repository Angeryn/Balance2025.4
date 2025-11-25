#ifndef __MOTOR_H
#define __MOTOR_H


#include "stm32f10x.h"


void MOTOR_Init(void); //电机PWM控制初始化

void SetMotorPWM(uint8_t MotorNum, int16_t speed);//单电机PWM控制

int myabs(int a);

#endif


