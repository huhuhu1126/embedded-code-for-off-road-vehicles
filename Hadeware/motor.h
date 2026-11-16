#ifndef __MOTOR_H
#define __MOTOR_H
#include "main.h"
#include "bsp_sys.h"
/*硬件连接说明

*/
#define PWM_MAX 999
#define PWM_MIN 999

void Set_PWM(int PWM_L,int PWM_R,int PWM_L_2,int PWM_R_2);
int Abs(int Data);
void Limit(int* PWMA,int* PWMB);	
int Read_Encoder_Cnt(int TIMx);	
void Read_Encoder_control(void);

void set_motor_enable(void);
void set_motor_disable(void);

					
#endif
