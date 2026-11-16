#include "pid.h"

/*******************************************************************
 * 函数名称:void set_pid(pid_ *pid, float p, float i, float d) 
 * 函数功能:发送设置pid值
 * 使用说明:直接在函数内调用，修改参数即可
 * 使用例子:set_pid(&left_wheel,8.3,0.0001,0.1);//修改左轮闭环pid
*******************************************************************/
void set_pid(pid_ *pid, float p, float i, float d)    //设置PID值
{
	pid->kp = p;   
	pid->ki = i;   
	pid->kd = d; 
//		OLED_Float(0,0,p,12);
//		OLED_Float(2,0,i,12);
//		OLED_Float(4,0,d,12);
}

/*******************************************************************
 * 函数名称:void set_pid_target(pid_ *pid, float temp_val)
 * 函数功能:发送设置目标值
 * 使用说明:直接在函数内调用，修改参数即可
 * 使用例子:set_pid_target(&left_wheel_P,3213); //发送设置左位置目标编码值
*******************************************************************/
void set_pid_target(pid_ *pid, float temp_val)	 //设置目标值
{
  pid->target = temp_val;    
//		OLED_Float(6,0,temp_val,12);
}

/**************************************************************************
函数功能：位置式PID控制器
入口参数：实际位置，目标位置
返回  值：电机PWM
根据位置式离散PID公式 
pwm=Kp*e(k)+Ki*∑e(k)+Kd[e（k）-e(k-1)]
e(k)代表本次偏差  
e(k-1)代表上一次的偏差  
∑e(k)代表e(k)以及之前的偏差的累积和;其中k为1,2,...,k;
pwm代表输出
位置式的输出直接对应对象的输出，因此对系统影响较大
	方向控制的时候,不需要无稳态误差,
	D的作用是消除P环节所带来震荡
	使用PD控制
**************************************************************************/
void p_pid(pid_* pid,float actual_val)					//位置式pid
{
	pid->current= actual_val;
	/*目标值-实际值=误差*/
    pid->error=pid->target - pid->current;
	
	/* 偏差累积 */
	pid->integral+=pid->error;
	
	/*pid计算*/
    pid->out=pid->kp * pid->error 
	        +pid->ki * pid->integral
	        +pid->kd * (pid->error-pid->last_error);
	
	/*误差传递*/
    pid->last_error=pid->error;
	
	/*限幅*/
	if     (pid->out > pid->limit)  {pid->out = pid->limit;}
	else if(pid->out < -pid->limit) {pid->out = -pid->limit;}
}




/**************************************************************************
函数功能：增量PID控制器
入口参数：实际值，目标值
返回  值：电机PWM
根据增量式离散PID公式 
pwm+=Kp[e（k）-e(k-1)]+Ki*e(k)+Kd[e(k)-2e(k-1)+e(k-2)]
e(k)代表本次偏差 
e(k-1)代表上一次的偏差  以此类推 
pwm代表增量输出
增量式PID输出的是控制量增量,有记忆功能，可仍保持原位，不会严重影响系统的工作
	速度控制要求稳态无误差,
	需要积分环节，所以使用PI控制
**************************************************************************/
void i_pid(pid_* pid,float actual_val)					//增量式pid
{
	pid->current= actual_val;
	/*目标值-实际值=误差*/
    pid->error=pid->target - pid->current;
	
	/*偏差的积分*/
	pid->integral += pid->error;
	if (pid->integral >1) pid->integral =1;
    else if (pid->integral < -1)  pid->integral = -1;
	
	/*pid计算*/
    pid->out+=pid->kp * (pid->error-pid->last_error)
	         +pid->ki * pid->error
	         +pid->kd * (pid->error-2*pid->last_error+pid->last2_error);
		
	/*误差传递*/
    pid->last_error=pid->error;
	pid->last2_error=pid->last_error;
	
	/*限幅*/ 	
	if(pid->out > pid->limit)  {pid->out = pid->limit;}
	else if(pid->out < -pid->limit) {pid->out = -pid->limit;}
}

void turn_closeloop(void)                           //转向闭环
{
	turn_.limit=2000;                          //差速转向限幅
	turn_.target=85;
	turn_.current=(Theta_Err-100);					
	p_pid(&turn_,(Theta_Err-100));		
	T_pid_v=turn_.out*5;					             //获得转向环输出值
}


//////////////////////////////////////////////上层闭环控制///////////////////////////////////////////////////////////////////
float aim_value=0.0;

pid_ F_Left_wheel={0,0,0,0,0,0,0,0,0,0,0};
pid_ F_Right_wheel={0,0,0,0,0,0,0,0,0,0,0};
pid_ B_Left_wheel={0,0,0,0,0,0,0,0,0,0,0};
pid_ B_Right_wheel={0,0,0,0,0,0,0,0,0,0,0};
pid_ turn_={0,0,0,0,0,0,0,0,0,0,0};		       	   //转向pid   
//目标速度
float aim_speed=0;

float T_pid_v=0;					                    //转向闭环输出
float F_L_pid_out,F_R_pid_out,B_L_pid_out,B_R_pid_out;	//速度闭环输出值

void zoulu(void)
{
	if(Theta_Err==185 || Theta_Err==184  || Theta_Err==186 )
	{
//		if(Wan_En==1)
//		{
//			if(Wan_Time<100) Wan_En=1;
//			else{Wan_En=0; Wan_Time=0;}
//		}
		aim_speed=85;
		set_pid(&B_Left_wheel,7.6,0,0.15);  // 左轮闭环pid    /*7.6,0,0.15*/
		set_pid(&F_Right_wheel,7.5,0,0); // 右轮闭环pid   7*7.5,0,0.05*/
		set_pid(&F_Left_wheel, 7.7, 0, 0.02);  // 左轮闭环pid    /*7.7, 0, 0.02*/
		set_pid(&B_Right_wheel,7.5,0,0); // 右轮闭环pid /*7.5,0,0*/
		set_pid(&turn_,5,0,0);        // 转向闭环pid
		Speed_closeloop();
		turn_closeloop();
		Set_PWM(F_L_pid_out-T_pid_v+70, F_R_pid_out+T_pid_v, B_L_pid_out-T_pid_v+70, B_R_pid_out+T_pid_v);
	}
	else if(Theta_Err==182  || Theta_Err==188 || Theta_Err==183 || Theta_Err==187)
	{
//		if(Wan_En==1)
//		{
//			if(Wan_Time<100) Wan_En=1;
//			else{Wan_En=0; Wan_Time=0;}
//		}
		aim_speed = 60;
		set_pid(&turn_,10,0,0);        // 转向闭环pid
		//设置PID值
		set_pid(&B_Left_wheel,7.6,0,0.15);  // 左轮闭环pid    /*7.6,0,0.15*/
		set_pid(&F_Right_wheel,7.5,0,0); // 右轮闭环pid   7*7.5,0,0.05*/
		set_pid(&F_Left_wheel, 7.7, 0, 0.02);  // 左轮闭环pid    /*7.7, 0, 0.02*/
		set_pid(&B_Right_wheel,7.5,0,0); // 右轮闭环pid /*7.5,0,0*/
		Speed_closeloop();
		//转向环PID闭环
		turn_closeloop();
		//设置PWM输出
		Set_PWM(F_L_pid_out- T_pid_v+70, F_R_pid_out+T_pid_v, B_L_pid_out-T_pid_v+70, B_R_pid_out+T_pid_v);
	}
	else
	{
//		Wan_En=1;
//		if(Wan_Time<100)
//		{
//			set_motor_disable();
//			aim_speed = 0;
//			set_pid(&turn_,0,0,0);        // 转向闭环pid
//			//设置PID值
//			set_pid(&B_Left_wheel,0,0,0);  // 左轮闭环pid    /*7.6,0,0.15*/
//			set_pid(&F_Right_wheel,0,0,0); // 右轮闭环pid   7*7.5,0,0.05*/
//			set_pid(&F_Left_wheel, 0,0,0);  // 左轮闭环pid    /*7.7, 0, 0.02*/
//			set_pid(&B_Right_wheel,0,0,0); // 右轮闭环pid /*7.5,0,0*/
//			Speed_closeloop();
//			//转向环PID闭环
//			turn_closeloop();
//			//设置PWM输出
//			Set_PWM(0, 0, 0, 0);
//		}
//		else
//		{
			aim_speed = 40;
			set_pid(&turn_,35,0,0);        // 转向闭环pid
			//设置PID值
			set_pid(&B_Left_wheel,7.6,0,0.15);  // 左轮闭环pid    /*7.6,0,0.15*/
			set_pid(&F_Right_wheel,7.5,0,0); // 右轮闭环pid   7*7.5,0,0.05*/
			set_pid(&F_Left_wheel, 7.7, 0, 0.02);  // 左轮闭环pid    /*7.7, 0, 0.02*/
			set_pid(&B_Right_wheel,7.5,0,0); // 右轮闭环pid /*7.5,0,0*/
			Speed_closeloop();
			//转向环PID闭环
			turn_closeloop();
			//设置PWM输出
			Set_PWM(F_L_pid_out- (int)(T_pid_v*1.2)+70, F_R_pid_out+(int)(T_pid_v*1.2), B_L_pid_out-(int)(T_pid_v*1.2)+70, B_R_pid_out+(int)(T_pid_v*1.2));
//		}
	}
}

void Speed_closeloop(void)
{
	//得到编码值
	F_Left_Encoder=0;
	F_Right_Encoder=0;
	B_Left_Encoder=0;
	B_Right_Encoder=0;
	//限幅
	F_Left_wheel.limit=1000;
	F_Right_wheel.limit=1000;
	B_Left_wheel.limit=1000;
	B_Right_wheel.limit=1000;
	//转向与速度串环
	F_Left_wheel.target  = aim_speed; 
	F_Right_wheel.target = aim_speed; 
	B_Left_wheel.target  = aim_speed; 
	B_Right_wheel.target = aim_speed; 
    //增量式PID计算（速度）
	i_pid(&F_Left_wheel,F_Left_Encoder);
	i_pid(&F_Right_wheel,F_Right_Encoder);
	i_pid(&B_Left_wheel,B_Left_Encoder);
	i_pid(&B_Right_wheel,B_Right_Encoder);
	//得到输出值（速度）
	F_L_pid_out=F_Left_wheel.out;
	F_R_pid_out=F_Right_wheel.out;
	B_L_pid_out=B_Left_wheel.out;
	B_R_pid_out=B_Right_wheel.out;
}



