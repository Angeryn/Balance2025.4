#ifndef __ENCODER_H
#define __ENCODER_H

#include "stm32f10x.h"                  // Device header

// 定义两轮编码器的路程（累计脉冲数）
extern int32_t Encoder_Count_A;
extern int32_t Encoder_Count_B;


//上一次编码器传入的脉冲值
extern int32_t Encoder_Count_A0;
extern int32_t Encoder_Count_B0;

//本次速度（单位时间脉冲数）
extern int16_t Val_A;
extern int16_t Val_B;

//上次速度
extern int16_t Val_A0;
extern int16_t Val_B0;

// 编码器初始化
void Encoder_Init(void);

// 获取左轮编码器计数值（之后用于单位时间测量，即速度）
int16_t LeftEncoder_Get(void);

// 获取右轮编码器计数值
int16_t RightEncoder_Get(void);


#endif
