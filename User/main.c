#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "motor.h" 
#include "Encoder.h"
#include "Timer1.h"
#include "jy62.h"
#include "Serial.h"
#include "PID.h"
#include "Pidmode.h"
#include "GWKJ.h"

//定义灰度
#define H1 GW_digital_Read_Bit(1)
#define H2 GW_digital_Read_Bit(2)
#define H3 GW_digital_Read_Bit(3)
#define H4 GW_digital_Read_Bit(4)
#define H5 GW_digital_Read_Bit(5)
#define H6 GW_digital_Read_Bit(6)
#define H7 GW_digital_Read_Bit(7)
#define H8 GW_digital_Read_Bit(8)

/*OLED屏幕像素为4x16*/

int16_t angle=0;
int main(void)
{
	// NVIC中断优先级分组，放在main函数里配置防止重复配置
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
	
	OLED_Init();
	MOTOR_Init();
	Encoder_Init();
	Timer1_Init();
	Serial_Init();
	GW_digital_Init();

	OLED_ShowString(1, 1, "Pitch:");
	OLED_ShowString(2, 1, "Yaw:");
	OLED_ShowString(3, 1, "Roll:");
	
//	OLED_ShowString(1, 1, "Wx:");
//	OLED_ShowString(2, 1, "Wy:");
//	OLED_ShowString(3, 1, "Wz:");


//	Delay_ms(1000);
//	Speed_Control(1);
//	while(H2&&H3&&H4&&H5)
//	{
//		
//	}
//	while(1)
//	{
//		if(H4>H5)
//		{
//			angle+=2;
//		}
//		else if(H3>H6)
//		{
//			angle+=3;
//		}
//		else if(H2>H7)
//		{
//			angle+=4;
//		}
//		else if(H1>H8)
//		{
//			angle+=4;
//		}
//		else if(Yaw>=179)
//		{
//			break;
//		}
//		Turn(angle);
//		Delay_ms(50);
//	}
	
	
//	Delay_ms(5000);
//	Turn(20);

//	Speed_Control(2);
	while (1)
	{
		
//		OLED_ShowSignedNum(1,6,Wx,5);
//		OLED_ShowSignedNum(2,6,Wy,5);
//		OLED_ShowSignedNum(3,6,Wz,5);
		
		OLED_ShowSignedNum(1,6,Pitch,5);
		OLED_ShowSignedNum(2,6,Yaw,5);
		OLED_ShowSignedNum(3,6,Roll,5);
//		OLED_ShowSignedNum(1,4,GW_digital_Read_Bit(1),5);
//		OLED_ShowSignedNum(2,4,GW_digital_Read_Bit(2),5);
//		OLED_ShowSignedNum(3,4,GW_digital_Read_Bit(3),5);
//		OLED_ShowSignedNum(4,4,GW_digital_Read_Bit(4),5);
//		OLED_ShowSignedNum(3,4,Encoder_Count_A,5);
//		OLED_ShowSignedNum(4,4,Encoder_Count_B,5);
		
	}
}


// TIM1 更新中断处理函数
void TIM1_UP_IRQHandler(void)//根据前面的定时器配置可知，定时器刷新时间为10ms，即0.01s记一次数据
{
    if (TIM_GetITStatus(TIM1, TIM_IT_Update) == SET)
    {
        __disable_irq();
		
		//串级直立环速度环
		Cascade_Vel_Bal();
		
        __enable_irq();

        // 清除 TIM1 更新中断标志
        TIM_ClearITPendingBit(TIM1, TIM_IT_Update);
    }
}
