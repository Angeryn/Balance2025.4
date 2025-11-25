#ifndef __JY62_H
#define __JY62_H

#include <stdio.h>
#include "stm32f10x.h"                  // Device header

extern float Pitch,Roll,Yaw;//角度
extern float Wx,Wy,Wz;//角速度
//extern float middle;//中点设置，正值前进，负值后退

void jy62_Receive_Data(uint8_t com_data);

//void Speed_Control(int16_t Speed);



#endif
