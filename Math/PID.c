#include "stm32f10x.h"                  // Device header
#include "Timer1.h"
#include "Encoder.h"
#include "motor.h" 
#include "math.h"
#include "PID.h"

#define EPSILON 0.0001


// PID 计算函数
void PID_Calculate(PID_t *pid) 
{
	// 更新上一次误差
    pid->Err1 = pid->Err0;
    // 计算当前误差
    pid->Err0 = pid->Target - pid->Actual;

	//积分项
	pid->ErrInt += pid->Err0;

	
//	//抗积分饱和
//	if(pid->ErrInt>340){pid->ErrInt=340;}//积分饱和上限=PWM分辨率（1000）/ 当前Ki值
//	if(pid->ErrInt<-340){pid->ErrInt=-340;}
	
    // 计算 PID 输出
    pid->Out = pid->Kp * pid->Err0                 //比例项
	           + pid->Ki * pid->ErrInt             //积分项
	           + pid->Kd * (pid->Err0 - pid->Err1);//微分项

    // 输出限幅
    if (pid->Out > pid->OutMax) {pid->Out = pid->OutMax;} 
	if (pid->Out < pid->OutMin) {pid->Out = pid->OutMin;}

}

/*此函数为专门为平衡小车编写的仅有PD的PID
*其中pid->Err0写角度，pid->Err1写角速度
**/
void PID_Balance(PID_t *pid)
{
	pid->Out = pid->Kp * pid->Err0                 //比例项
	         + pid->Kd * pid->Err1;//微分项
}

///*增量式PID模板*/
//void PID_A_positon(int16_t TargetPositon_A)
//{
//	/*获取实际值*/
//	Actual = 读取传感器;//
//	
//	/*获取本次误差，上次误差和上上次误差*/
//	Error2=Error1;
//	Error1=Error0;
//	Error0=Target-Actual;
//	
//	/*PID计算*/
//	Out += Kp*(Error0-Error1)+Ki*Error0+Kd*(Error0-2*Error1+Error2);
//	
//	/*输出限幅*/
//	if(Out > MAX){Out=MAX;}
//	if(Out < MIN){Out=MIN;}
//	/*执行控制*/
//	输出至被控对象（Out）;
//}
