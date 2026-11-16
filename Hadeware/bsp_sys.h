#ifndef __BSP_SYS_H
#define __BSP_SYS_H	

/******************************NOTICE*****************************
*代码源自伍、六届创客中心杨心愉,俞林峰
*****************************************************************/

#include "main.h"
#include "bsp_sys.h"
#include "oled.h"
#include "pid.h"
#include "control.h"
#include "motor.h"
#include "Xunji.h"
#include "operation.h"
#include "Fire_protocol.h"
#include "tim.h"
#include "usart.h"

/* Standard Includes */
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

///////////////////////////////////////////////////////////////////////////////////

void Stm32_Clock_Init(uint32_t PLL);					//时钟系统配置


/*Variable declaration table*/  //变量申明表
extern uint8_t OLED_buf[20];				//存储OLED

extern int Theta_Err;

extern bool Ei_Key1,Ei_Key2,Ei_Key3;

extern uint8_t USART1_Res[];
extern uint8_t USART2_RXbuff;
extern uint8_t USART2_Tx[2];
extern uint16_t Xun_Get[];

extern bool Wan_En;
extern int Wan_Time;

/*编码器物理参数*/
/*M法测转速：
转speed = M0/(C*T0)
M0是在设定时间内的脉冲数=读取的编码值
C是单圈总脉冲数。=编码器线数*减速比*倍频数(直流电机轴旋转一圈在霍尔传感器每个引脚有 13个脉冲信号输出，光电传感器每个引脚有 500个脉冲信号输出)
T0是自行设定的时间，一般用定时器处理数据。
外部中断T0=0.01S
一圈脉冲数=编码器线数*减速比*倍频数
速度V=转速*周长m

小红电机：1490
黑色电机：1560
*/
#define YiQuan_Encoder 1560;		//一圈的脉冲数
//#define JianSuBi 30;						//减速比
//#define XianShu  13;						//一般霍尔编码器线速为13线

/*轮子物理参数*/
//轮子周长=LunZi_Diameter*Pai=直径*Pai
#define LunZi_Diameter  13 						//单位cm，轮子直径
#define Pai     3.1415
//#define MAX_speed 50   									//单位:cm/s 最大速度
extern int F_Left_Encoder,F_Right_Encoder,B_Left_Encoder,B_Right_Encoder;   							//编码值
extern float F_Left_Speed_cm_s,F_Right_Speed_cm_s,B_Left_Speed_cm_s,B_Right_Speed_cm_s;		//速度
extern float F_Left_Speed_RPM,F_Right_Speed_RPM,B_Left_Speed_RPM,B_Right_Speed_RPM;				//转速

extern int Encoder_F_Left,Encoder_F_Right,Encoder_B_Left,Encoder_B_Right;


#endif
