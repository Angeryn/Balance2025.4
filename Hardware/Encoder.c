#include "stm32f10x.h"                  // Device header

// 定义两轮编码器的路程（累计脉冲数）
int32_t Encoder_Count_A;
int32_t Encoder_Count_B;


//上一次编码器传入的脉冲值
int32_t Encoder_Count_A0;
int32_t Encoder_Count_B0;

//本次速度（单位时间脉冲数）
int16_t Val_A;
int16_t Val_B;

//上次速度
int16_t Val_A0;
int16_t Val_B0;


// 编码器初始化函数，包含左右编码器
void Encoder_Init(void)
{
    // 使能TIM2和TIM3的时钟
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2 | RCC_APB1Periph_TIM3, ENABLE);
    // 使能GPIOA的时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);

    GPIO_InitTypeDef GPIO_InitStructure;
    TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
    TIM_ICInitTypeDef TIM_ICInitStructure;

    // 左轮编码器GPIO配置
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0 | GPIO_Pin_1;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    // 右轮编码器GPIO配置
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6 | GPIO_Pin_7;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    // 左轮编码器TIM2时基配置
    TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseInitStructure.TIM_Period = 65536 - 1;        //ARR
    TIM_TimeBaseInitStructure.TIM_Prescaler = 1 - 1;        //PSC
    TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0;
    TIM_TimeBaseInit(TIM2, &TIM_TimeBaseInitStructure);

    // 右轮编码器TIM3时基配置
    TIM_TimeBaseInit(TIM3, &TIM_TimeBaseInitStructure);

    // 初始化输入捕获结构体为默认值
    TIM_ICStructInit(&TIM_ICInitStructure);
    TIM_ICInitStructure.TIM_ICFilter = 0xF;

    // 左轮编码器TIM2输入捕获配置
    TIM_ICInitStructure.TIM_Channel = TIM_Channel_1;
    TIM_ICInit(TIM2, &TIM_ICInitStructure);
    TIM_ICInitStructure.TIM_Channel = TIM_Channel_2;
    TIM_ICInit(TIM2, &TIM_ICInitStructure);

    // 右轮编码器TIM3输入捕获配置
    TIM_ICInitStructure.TIM_Channel = TIM_Channel_1;
    TIM_ICInit(TIM3, &TIM_ICInitStructure);
    TIM_ICInitStructure.TIM_Channel = TIM_Channel_2;
    TIM_ICInit(TIM3, &TIM_ICInitStructure);

    // 左轮编码器TIM2编码器接口配置
    TIM_EncoderInterfaceConfig(TIM2, TIM_EncoderMode_TI12, TIM_ICPolarity_Rising, TIM_ICPolarity_Falling);

    // 右轮编码器TIM3编码器接口配置//注意为让左右轮编码器计数方向一致，此处将右轮编码器TI1极性调换
    TIM_EncoderInterfaceConfig(TIM3, TIM_EncoderMode_TI12, TIM_ICPolarity_Falling, TIM_ICPolarity_Falling);

    // 使能TIM2和TIM3
    TIM_Cmd(TIM2, ENABLE);
    TIM_Cmd(TIM3, ENABLE);
	
}

// 获取左轮编码器计数值
int16_t LeftEncoder_Get(void)
{
    // 读取TIM2的计数器值
    Val_A = TIM_GetCounter(TIM2);

    // 将TIM2的计数器值清零
    TIM_SetCounter(TIM2, 0);
	
	return Val_A;
}

// 获取右轮编码器计数值
int16_t RightEncoder_Get(void)
{
    // 读取TIM3的计数器值
    Val_B = TIM_GetCounter(TIM3);

    // 将TIM3的计数器值清零
    TIM_SetCounter(TIM3, 0);
	
	return Val_B;
}

