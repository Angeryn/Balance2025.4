#include "stm32f10x.h"
#include "JY62.h"
#include "Serial.h"

uint16_t buffer[16];
uint8_t counter = 0;
static volatile uint8_t flags = 0;
float Pitch,Roll,Yaw;
float Wx,Wy,Wz;
float middle=0;
	
void USART1_IRQHandler(void)
{
	if (USART_GetITStatus(USART1, USART_IT_RXNE) == SET)
	{
		uint8_t ch = USART_ReceiveData(USART1);
		jy62_Receive_Data(ch);
		
		
		USART_ClearITPendingBit(USART1, USART_IT_RXNE);
		
	}
	
}




void jy62_Receive_Data(uint8_t com_data)
{
	buffer[counter] =   com_data;
	 
	if( buffer[0] != 0x52 ) 
	{
		counter = 0;
	}
    else
    {
        counter++;
        flags = 0x00;
    }
    if(counter == 18 )
    {
        counter = 0;
        buffer[0] = 0x00;
		
		//读角速度
        Wx = ((float) ((uint16_t) buffer[2] << 8 | (uint16_t) buffer[1])) / 32768.0f * 2000.0f;
        Wy = ((float) ((uint16_t) buffer[4] << 8 | (uint16_t) buffer[3])) / 32768.0f * 2000.0f;
        Wz = ((float) ((uint16_t) buffer[6] << 8 | (uint16_t) buffer[5])) / 32768.0f * 2000.0f;
		
		//角速度纠正
		Wx=Wx>2000?(Wx-4000):Wx;
		Wy=Wy>2000?(Wy-4000):Wy;
		Wz=Wz>2000?(Wz-4000):Wz;
		
		//读角度
        Roll = ((float) ((uint16_t) buffer[13] << 8 | (uint16_t) buffer[12])) / 32768.0f * 180.0f;
        Pitch = ((float) ((uint16_t) buffer[15] << 8 | (uint16_t) buffer[14])) / 32768.0f * 180.0f;
        Yaw = ((float) ((uint16_t) buffer[17] << 8 | (uint16_t) buffer[16])) / 32768.0f * 180.0f;

        //俯仰角单位转换，范围-180~+180
		if(Pitch>=0&&Pitch<180.0f)Pitch=-Pitch;
		else if(Pitch>=180.0f&&Pitch<360.0f)Pitch=360.0f-Pitch;
		
		//俯仰角纠偏（机械平衡中心）
		Pitch += (0+middle);//中点1~1.2
		if(Pitch<=-171&&Pitch>=-179)Pitch=Pitch+180+170;
		
		//俯仰角限幅
		
		//偏航角单位转换，范围-180~+180，左负右正
		if(Yaw>=0&&Yaw<180)Yaw=-Yaw;
		else if(Yaw>=180&&Yaw<360)Yaw=360-Yaw;
		
//		//横滚角单位转换，范围-180~+180，左负右正
//		if(Roll>=0&&Roll<180)Roll=-Roll;
//		else if(Roll>=180&&Roll<360)Roll=360-Roll;
		
		flags = 0x01;
	}
}

///*定速函数
//*速度范围暂定0——5
//**/
//void Speed_Control(int16_t Speed)
//{
//	middle = Speed;
//}
