#include "stm32f10x.h"

void MOTOR_Init(void)
{
	
    // 使能TIM4的时钟，因为PWM使用TIM4
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4, ENABLE);
    // 使能GPIOA和GPIOB的时钟，因为用到了这两个端口的引脚
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);

    GPIO_InitTypeDef GPIO_InitStructure;

    // 配置左轮的PWM引脚PB8为复用推挽输出
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_8;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &GPIO_InitStructure);

    // 配置左轮的极性选择引脚AIN1(PA2)和AIN2(PA3)为推挽输出
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2 | GPIO_Pin_3;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    // 配置右轮的PWM引脚PB9为复用推挽输出
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9;
    GPIO_Init(GPIOB, &GPIO_InitStructure);

    // 配置右轮的极性选择引脚BIN1(PB1)和BIN2(PB2)为推挽输出
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1;
    GPIO_Init(GPIOB, &GPIO_InitStructure);
	
	// 配置TB6612使能引脚 PB12（高电平工作）
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_12 ;
    GPIO_Init(GPIOB, &GPIO_InitStructure);
	
    // 配置定时器TIM4内部时钟
    TIM_InternalClockConfig(TIM4);

    TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
    TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseInitStructure.TIM_Period = 3600 - 1;      // ARR，分辨率7200
    TIM_TimeBaseInitStructure.TIM_Prescaler = 72 - 1;     // PSC
    TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0;

    // 初始化TIM4的时基
    TIM_TimeBaseInit(TIM4, &TIM_TimeBaseInitStructure);

    TIM_OCInitTypeDef TIM_OCInitStructure;
    TIM_OCStructInit(&TIM_OCInitStructure);
    TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;
    TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;
    TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
    TIM_OCInitStructure.TIM_Pulse = 0;            // CCR

    // 初始化左轮的PWM通道（TIM4 CH3）
    TIM_OC3Init(TIM4, &TIM_OCInitStructure);
    // 初始化右轮的PWM通道（TIM4 CH4）
    TIM_OC4Init(TIM4, &TIM_OCInitStructure);

    // 使能TIM4定时器
    TIM_Cmd(TIM4, ENABLE);
	
}

int myabs(int a)                                                //绝对值函数
{
	int temp;
	if(a < 0)  temp = -a;
	else temp = a;
	return temp;
}



/*单电机控制
 *Num:电机序号，1A，2B
 *PWM范围：0-1000
 **/
void SetMotorPWM(uint8_t MotorNum, int16_t speed)
{
	//输出PWM范围限制
	if(speed > 3500){speed = 3500;}
	if(speed < -3500){speed = -3500;}
	
	if(MotorNum == 1)
	{
		if (speed >= 0)
		{
			GPIO_SetBits(GPIOA, GPIO_Pin_2);
			GPIO_ResetBits(GPIOA, GPIO_Pin_3);
			TIM_SetCompare3(TIM4, speed);
		}
		else
		{
			GPIO_ResetBits(GPIOA, GPIO_Pin_2);
			GPIO_SetBits(GPIOA, GPIO_Pin_3);
			TIM_SetCompare3(TIM4, -speed);
		}
	}
	else if(MotorNum == 2)
	{
		if (speed >= 0)
		{
			GPIO_ResetBits(GPIOB, GPIO_Pin_0);
			GPIO_SetBits(GPIOB, GPIO_Pin_1);
			TIM_SetCompare4(TIM4, speed);
		}
		else
		{
			GPIO_SetBits(GPIOB, GPIO_Pin_0);
			GPIO_ResetBits(GPIOB, GPIO_Pin_1);
			TIM_SetCompare4(TIM4, -speed);
		}
	} 
}





