#include "stm32f10x.h"                  // Device header
#include "PID.h"
#include "Timer1.h"
#include "Encoder.h"
#include "motor.h"
#include "Math.h"
#include "jy62.h"

/*直立环PID参数
 *还需在主函数中补充的参数：Target,Actual,Threshold(可暂时不补充)
 */
PID_t Balance_PD={
	.Kp = -70 ,
	.Ki = 0,
	.Kd = 9.3,
	.OutMax = 3500,
	.OutMin = -3500,
};

/*速度环PID参数
 *此处Kp,Ki的极性值得注意
 */
PID_t Velocity_PI={
	.Kp = -0.76,
	.Ki = -0.00,
	.Kd = 0,
	.OutMax = 3500,
	.OutMin = -3500,
};

PID_t Turn_PI={
	.Kp = 16,
	.Ki = 0,
	.Kd = 0,
	.OutMax = 3500,
	.OutMin = -3500,
};

//封装电机单直立环调控函数
float Circle_Balance(void)
{
	
	//写入当前俯仰角
	Balance_PD.Err0 = Pitch;
	Balance_PD.Err1 = Wy;
	
	//目标俯仰角为默认值0
	
	//PID计算
	PID_Balance(&Balance_PD);
	
	return Balance_PD.Out;
}


//封装电机速度环调控函数
float Circle_Velocity(void)
{

	//写入当前速度
	Velocity_PI.Actual = LeftEncoder_Get()+ RightEncoder_Get();
	
	Velocity_PI.Target = 0;
	
	//PID计算
	PID_Calculate(&Velocity_PI);
	
	
	return Velocity_PI.Out;
	
}

//封装转向环
float Circle_Turn(void)
{
	//写入当前偏航角
	Turn_PI.Actual = Yaw;
	
	//PID计算
	PID_Calculate(&Turn_PI);
	
	return Turn_PI.Out;
}

//封装串级速度环直立环调控函数
void Cascade_Vel_Bal(void)
{
	static int16_t TarPWM = 0;
	int16_t TarPWM_Left = 0;
	int16_t TarPWM_Right = 0;
	
	//计算最终PWM值
	TarPWM = Circle_Balance()+ Circle_Velocity();
	
	//转向环
	TarPWM_Left = TarPWM + Circle_Turn();
	TarPWM_Right = TarPWM - Circle_Turn();
	
	//电机调速
	SetMotorPWM(1,TarPWM_Left);
	SetMotorPWM(2,TarPWM_Right);
	
}

//封装转向环调控函数
void Turn(float Angle)
{
	Turn_PI.Target = Angle;
	
}

///*定位置模式PID参数
// *还需在主函数中补充的参数：Target,Actual,Threshold(可暂时不补充)
// */
//PID_t LocationPID_A={
//	.Kp = 3.13,
//	.Ki = 0.001,
//	.Kd = 2,
//	.OutMax = 1000,
//	.OutMin = -1000,
//};

//PID_t LocationPID_B={
//	.Kp = 3.13,
//	.Ki = 0.001,
//	.Kd = 2,
//	.OutMax = 1000,
//	.OutMin = -1000,
//};

//PID_t LocationPID_C={
//	.Kp = 3.13,
//	.Ki = 0.001,
//	.Kd = 2,
//	.OutMax = 1000,
//	.OutMin = -1000,
//};

//PID_t LocationPID_D={
//	.Kp = 3.13,
//	.Ki = 0.001,
//	.Kd = 2,
//	.OutMax = 1000,
//	.OutMin = -1000,
//};

///*定速度模式PID参数
// *还需在主函数中补充的参数：Target,Actual,Threshold(可暂时不补充)
// *注：积分分离阈值Threshold可以
// */
//PID_t SpeedPID_A = {
//	.Kp = 7.3,
//	.Ki = 2.9,
//	.Kd = 0,
//	.OutMax = 1000,
//	.OutMin = -1000,
//	.ErrIntThreshold = 20
//};

//PID_t SpeedPID_B = {
//	.Kp = 7.3,
//	.Ki = 2.9,
//	.Kd = 0,
//	.OutMax = 1000,
//	.OutMin = -1000,
//	.ErrIntThreshold = 20
//};

//PID_t SpeedPID_C = {
//	.Kp = 7.3,
//	.Ki = 2.9,
//	.Kd = 0,
//	.OutMax = 1000,
//	.OutMin = -1000,
//	.ErrIntThreshold = 20
//};

//PID_t SpeedPID_D = {
//	.Kp = 7.3,
//	.Ki = 2.9,
//	.Kd = 0,
//	.OutMax = 1000,
//	.OutMin = -1000,
//	.ErrIntThreshold = 20
//};

///*串级PID位置速度模式参数
// *串级PID最好用单独一套位置速度参数，不过速度参数可以暂时凑合用
// */
//PID_t CascadePID_Location_A={
//	.Kp = 0.5,
//	.Ki = 0.001,
//	.Kd = 2,
//	.OutMax = 1000,
//	.OutMin = -1000,
//};

//PID_t CascadePID_Location_B={
//	.Kp = 0.5,
//	.Ki = 0.001,
//	.Kd = 2,
//	.OutMax = 1000,
//	.OutMin = -1000,
//};

//PID_t CascadePID_Location_C={
//	.Kp = 0.5,
//	.Ki = 0.001,
//	.Kd = 2,
//	.OutMax = 1000,
//	.OutMin = -1000,
//};

//PID_t CascadePID_Location_D={
//	.Kp = 0.5,
//	.Ki = 0.001,
//	.Kd = 2,
//	.OutMax = 1000,
//	.OutMin = -1000,
//};

////速度限制函数——与串级PID联用
//void Limit_Speed(PID_t *position_pid,PID_t *speed_pid,float speed_target)
//{
//	//限制速度，即当位置环计算出的PWM值大于目标速度值时，以限制速度为目标(串级PID控制速度核心)
//	if(position_pid->Out > speed_target)	speed_pid->Target = speed_target;
//	if(position_pid->Out <-speed_target)	speed_pid->Target =-speed_target;
//	
//}


////封装电机位置调控函数
//void Motor_PIDLocation(void)
//{
//	//写入当前位置
//	LocationPID_A.Actual = Encoder_A_Location();
//	LocationPID_B.Actual = Encoder_B_Location();
//	LocationPID_C.Actual = Encoder_C_Location();
//	LocationPID_D.Actual = Encoder_D_Location();
//	//PID计算
//	PID_Calculate(&LocationPID_A);
//	PID_Calculate(&LocationPID_B);
//	PID_Calculate(&LocationPID_C);
//	PID_Calculate(&LocationPID_D);
//	//电机调速
////	AX_MOTOR_SetPWM(1,LocationPID_A.Out);
////	AX_MOTOR_SetPWM(2,LocationPID_B.Out);
////	AX_MOTOR_SetPWM(3,LocationPID_C.Out);
////	AX_MOTOR_SetPWM(4,LocationPID_D.Out);
//	
//}

////封装电机速度调控函数
//void Motor_PIDSpeed(void)
//{
//	//写入当前速度
//	SpeedPID_A.Actual = Encoder_A_Val();
//	SpeedPID_B.Actual = Encoder_B_Val();
//	SpeedPID_C.Actual = Encoder_C_Val();
//	SpeedPID_D.Actual = Encoder_D_Val();
//	//PID计算
//	PID_Calculate(&SpeedPID_A);
//	PID_Calculate(&SpeedPID_B);
//	PID_Calculate(&SpeedPID_C);
//	PID_Calculate(&SpeedPID_D);
//	//电机调速
////	AX_MOTOR_SetPWM(1,SpeedPID_A.Out);
////	AX_MOTOR_SetPWM(2,SpeedPID_B.Out);
////	AX_MOTOR_SetPWM(3,SpeedPID_C.Out);
////	AX_MOTOR_SetPWM(4,SpeedPID_D.Out);
//	
//}

//// 位置速度串级 PID ,注意速度环目标值是在此函数中输入的
//void Cascade_PIDPosition(float speed_target)
//{
//	//写入当前位置
//	CascadePID_Location_A.Actual = Encoder_A_Location();
//	CascadePID_Location_B.Actual = Encoder_B_Location();
//	CascadePID_Location_C.Actual = Encoder_C_Location();
//	CascadePID_Location_D.Actual = Encoder_D_Location();
//	
//	//写入当前速度
//	SpeedPID_A.Actual = Encoder_A_Val();
//	SpeedPID_B.Actual = Encoder_B_Val();
//	SpeedPID_C.Actual = Encoder_C_Val();
//	SpeedPID_D.Actual = Encoder_D_Val();
//	
//    // 先计算位置环（外环）
//    PID_Calculate(&CascadePID_Location_A);
//	PID_Calculate(&CascadePID_Location_B);
//	PID_Calculate(&CascadePID_Location_C);
//	PID_Calculate(&CascadePID_Location_D);
//	
//	//将位置环输出值作为速度环输入
//	SpeedPID_A.Target = CascadePID_Location_A.Out;
//	SpeedPID_B.Target = CascadePID_Location_B.Out;
//	SpeedPID_C.Target = CascadePID_Location_C.Out;
//	SpeedPID_D.Target = CascadePID_Location_D.Out;
//	
//	//限制速度，即当位置环计算出的PWM值大于目标速度值时，以限制速度为目标(串级PID控制速度核心)
//	Limit_Speed(&CascadePID_Location_A,&SpeedPID_A,speed_target);
//	Limit_Speed(&CascadePID_Location_B,&SpeedPID_B,speed_target);
//	Limit_Speed(&CascadePID_Location_C,&SpeedPID_C,speed_target);
//	Limit_Speed(&CascadePID_Location_D,&SpeedPID_D,speed_target);
//	
//    // 计算速度环（内环）
//    PID_Calculate(&SpeedPID_A);
//	PID_Calculate(&SpeedPID_B);
//	PID_Calculate(&SpeedPID_C);
//	PID_Calculate(&SpeedPID_D);
//	

//	//电机调速,返回速度环的输出作为最终控制量
////	AX_MOTOR_SetPWM(1,SpeedPID_A.Out);
////	AX_MOTOR_SetPWM(2,SpeedPID_B.Out);
////	AX_MOTOR_SetPWM(3,SpeedPID_C.Out);
////	AX_MOTOR_SetPWM(4,SpeedPID_D.Out);
//    
//}

///*电机走固定距离(四轮联动)
// *Mode:传入PID模式控制变量地址，以改变PID模式
// *Target:写入四个轮各自的目标位置
// **/
//void PID_PositionMode(uint8_t *Mode,float TargetA,float TargetB,float TargetC,float TargetD)
//{
//	//模式选择变量第一位置1，意味着进入单位置控制模式
//	Mode[0]=1;
//	
//	//写入目标位置
//	LocationPID_A.Target = TargetA;
//	LocationPID_B.Target = TargetB;
//	LocationPID_C.Target = TargetC;
//	LocationPID_D.Target = TargetD;
//	
//}

///*电机走固定速度(四轮联动)
// *Mode:传入PID模式控制变量地址，以改变PID模式
// *Target:写入四个轮各自的目标速度
// **/
//void PID_SpeedMode(uint8_t *Mode,float TargetA,float TargetB,float TargetC,float TargetD)
//{
//	//模式选择变量第二位置1，意味着进入单速度控制模式
//	Mode[1]=1;
//	
//	//写入目标速度
//	SpeedPID_A.Target = TargetA;
//	SpeedPID_B.Target = TargetB;
//	SpeedPID_C.Target = TargetC;
//	SpeedPID_D.Target = TargetD;
//	
//	//因为速度控制模式往往是与传感器检测停止条件配合使用，故在此函数中不设置自动检测停止条件
//}

///*串级PID定速度定位置控制
// *Mode:传入PID模式控制变量地址，以改变PID模式
// *TargetX:写入各轮目标位置，速度在更新函数里写一个固定的值就行
// */
// void PID_CascadePosition(uint8_t *Mode,float TargetA,float TargetB,float TargetC,float TargetD)
//{
//	//模式选择变量第三位置1，意味着进入速度位置串级控制模式
//	Mode[2]=1;
//	
//	//写入目标速度
//	CascadePID_Location_A.Target = TargetA;
//	CascadePID_Location_B.Target = TargetB;
//	CascadePID_Location_C.Target = TargetC;
//	CascadePID_Location_D.Target = TargetD;
//		
//}

///*PID控制模式停止函数
// *Mode:传入PID模式控制变量地址，以改变PID模式
// *此函数可令任一种PID模式停止
// */
//void PID_Stop(uint8_t *Mode)
//{
//	//退出速度PID模式
//	Mode[0]=0;
//	Mode[1]=0;
//	Mode[2]=0;
//	
//	//目标速度置0
//	SpeedPID_A.Target = 0;
//	SpeedPID_B.Target = 0;
//	SpeedPID_C.Target = 0;
//	SpeedPID_D.Target = 0;
//	
//	//目标位置置0
//	LocationPID_A.Target = 0;
//	LocationPID_B.Target = 0;
//	LocationPID_C.Target = 0;
//	LocationPID_D.Target = 0;
//	
//	//串级目标位置置0
//	CascadePID_Location_A.Target = 0;
//	CascadePID_Location_A.Target = 0;
//	CascadePID_Location_A.Target = 0;
//	CascadePID_Location_A.Target = 0;
//	
//	//速度存储变量和位置存储变量清零,以防影响下一次速度控制
//	Encoder_Count_A=0;
//	Encoder_Count_B=0;
//	Encoder_Count_C=0;
//	Encoder_Count_D=0;
//	
//	Encoder_Count_A0=0;
//	Encoder_Count_B0=0;
//	Encoder_Count_C0=0;
//	Encoder_Count_D0=0;
//	
//	Val_A=0;
//	Val_B=0;
//	Val_C=0;
//	Val_D=0;

//	
//	//一定记得停止时也要把电机强行关机，否则在退出循环时可能还保留了一个微小的PWM值
////	AX_MOTOR_SetPWM(1,0);
////	AX_MOTOR_SetPWM(2,0);
////	AX_MOTOR_SetPWM(3,0);
////	AX_MOTOR_SetPWM(4,0);	
//	
//}
