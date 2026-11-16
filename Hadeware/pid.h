#ifndef __PID_H
#define __PID_H	
#include "bsp_sys.h"

/******************************NOTICE*****************************
*代码源自第伍杨心愉
*****************************************************************/

/*！！！limit限幅需要放在压入pid闭环计算“之前”！！！*/
typedef struct pid_//pid结构体
{
    float kp;
    float ki;
    float kd;
    float error;        //误差
    float last_error;   //上一次误差
    float last2_error;  //上两次误差
    float integral;     //误差累计
    float target;       //目标值
    float current;      //当前值
    float out;          //输出
	int   limit;        //限幅
}pid_;

extern float aim_value;
extern float aim_speed;               							    //目标速度

extern float L_pid_v,R_pid_v,T_pid_v;  								//左后轮速度闭环输出数值，右后轮速度闭环输出数值
extern float L_pid_v_2,R_pid_v_2;					    			//左后轮速度闭环输出数值，右后轮速度闭环输出数值

void p_pid(pid_* pid,float actual_val);								//位置式pid;//位置式pid
void i_pid(pid_* pid,float actual_val);								//增量式pid

void set_pid(pid_ *pid, float p, float i, float d);					//设置PID值
void set_pid_target(pid_ *pid, float temp_val);					    //设置目标值

/*************************************************************************************************************************/
extern pid_ F_Left_wheel,F_Right_wheel,B_Left_wheel,B_Right_wheel;		//轮子pid
extern pid_ turn_;

extern float F_L_pid_out,F_R_pid_out,B_L_pid_out,B_R_pid_out;								//速度闭环输出值

void turn_closeloop(void);
void Speed_closeloop(void);
void zoulu(void);

#endif

