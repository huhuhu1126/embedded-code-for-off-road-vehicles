#include "motor.h"

//int Encoder_F_Left,Encoder_F_Right,Encoder_B_Left,Encoder_B_Right; //编码器数据（速度）

/***********编码器的读取************/
int Read_Encoder_Cnt(int TIMx)
{
	int16_t Encoder_value;
	switch (TIMx)
	{
		case 2:{ 
				Encoder_value=(__HAL_TIM_GET_COUNTER(&htim2));					  
				 __HAL_TIM_SET_COUNTER(&htim2,0);//TIM2计数器清零
				 break;
				}
		case 3:{ 
				Encoder_value=(__HAL_TIM_GET_COUNTER(&htim3));
				__HAL_TIM_SET_COUNTER(&htim3,0);//TIM3计数器清零
			    break;
			    }
		case 4:{ 
				B_Left_Encoder=(__HAL_TIM_GET_COUNTER(&htim4));	
				Encoder_value=(__HAL_TIM_GET_COUNTER(&htim4));	
				 __HAL_TIM_SET_COUNTER(&htim4,0);//TIM4计数器清零
				 break;
				}
		case 5:{ 
				Encoder_value=(__HAL_TIM_GET_COUNTER(&htim5));
				__HAL_TIM_SET_COUNTER(&htim5,0);//TIM5计数器清零
			    break;
			    }
		default: Encoder_value =0;break;
	}
	return Encoder_value;
}
/**********************
绝对值函数
**********************/
int Abs(int Data)
{
	int value ;
	if(Data>0)
		value=Data;	
	else
		value=(-Data);
	return value ;
}
/**********************/
/*赋值函数*/
/*入口参数：PID运算完成后的最终PWM值*/
/**********************/
void Set_PWM(int PWM_L,int PWM_R,int PWM_L_2,int PWM_R_2)
{
	if(PWM_L>0)
	{
		 __HAL_TIM_SetCompare(&htim1,TIM_CHANNEL_1,PWM_L);
		 __HAL_TIM_SetCompare(&htim1,TIM_CHANNEL_2,0);
	}
	else
	{
		 __HAL_TIM_SetCompare(&htim1,TIM_CHANNEL_1,0);
		 __HAL_TIM_SetCompare(&htim1,TIM_CHANNEL_2,-PWM_L);
	}
	if(PWM_R>0)
	{
		 __HAL_TIM_SetCompare(&htim1,TIM_CHANNEL_3,0);
		 __HAL_TIM_SetCompare(&htim1,TIM_CHANNEL_4,PWM_R);
	}
	else
	{
		 __HAL_TIM_SetCompare(&htim1,TIM_CHANNEL_3,-PWM_R);
		 __HAL_TIM_SetCompare(&htim1,TIM_CHANNEL_4,0);
	}
	if(PWM_L_2>0)
	{
		 __HAL_TIM_SetCompare(&htim8,TIM_CHANNEL_1,PWM_L_2);
		 __HAL_TIM_SetCompare(&htim8,TIM_CHANNEL_2,0);
	}
	else
	{
		 __HAL_TIM_SetCompare(&htim8,TIM_CHANNEL_1,0);
		 __HAL_TIM_SetCompare(&htim8,TIM_CHANNEL_2,-PWM_L_2);
	}
	if(PWM_R_2>0)
	{
		 __HAL_TIM_SetCompare(&htim8,TIM_CHANNEL_3,0);
		 __HAL_TIM_SetCompare(&htim8,TIM_CHANNEL_4,PWM_R_2);
	}
	else
	{
		 __HAL_TIM_SetCompare(&htim8,TIM_CHANNEL_3,-PWM_R_2);
		 __HAL_TIM_SetCompare(&htim8,TIM_CHANNEL_4,0);
	}
	Limit(&PWM_L,&PWM_R);
	Limit(&PWM_L_2,&PWM_R_2);
}
/**********************
PWM限幅
**********************/
void Limit(int* PWMA,int* PWMB)
{
	if(* PWMA>PWM_MAX)  *PWMA=PWM_MAX;
	if(* PWMA<PWM_MIN)  *PWMA=PWM_MIN;
	if(* PWMB>PWM_MAX)  *PWMB=PWM_MAX;
	if(* PWMB<PWM_MIN)  *PWMB=PWM_MIN;
}

/**
  * @brief  电机使能函数
  * @param  无
	*	@note 	无 
  * @retval 无
  */

uint8_t   is_motor_en  = 0;   //电机使能标志位
uint8_t   is_motor2_en = 0;   //电机1使能标志位

void set_motor_enable(void)
{
	
}

/**
  * @brief  电机失能函数
  * @param  无
	*	@note 	无 
  * @retval 无
  */
void set_motor_disable(void)
{
	__HAL_TIM_SetCompare(&htim1,TIM_CHANNEL_1,0);
	__HAL_TIM_SetCompare(&htim1,TIM_CHANNEL_2,0);
	__HAL_TIM_SetCompare(&htim1,TIM_CHANNEL_3,0);
	__HAL_TIM_SetCompare(&htim1,TIM_CHANNEL_4,0);
	
	__HAL_TIM_SetCompare(&htim8,TIM_CHANNEL_1,0);
	__HAL_TIM_SetCompare(&htim8,TIM_CHANNEL_2,0);
	__HAL_TIM_SetCompare(&htim8,TIM_CHANNEL_3,0);
	__HAL_TIM_SetCompare(&htim8,TIM_CHANNEL_4,0);
}

//int F_Left_Encoder,F_Right_Encoder,B_Left_Encoder,B_Right_Encoder;   					//编码值
//float F_Left_Speed_cm_s,F_Right_Speed_cm_s,B_Left_Speed_cm_s,B_Right_Speed_cm_s;		//速度
//float F_Left_Speed_RPM,F_Right_Speed_RPM,B_Left_Speed_RPM,B_Right_Speed_RPM;			//转速

void Read_Encoder_control(void)
{
	//读取四个轮子编码值
	F_Left_Encoder	= -Read_Encoder_Cnt(4);
	F_Right_Encoder =  Read_Encoder_Cnt(3);
	B_Left_Encoder	= -Read_Encoder_Cnt(2);
	B_Right_Encoder =  Read_Encoder_Cnt(5);
	
	//计算四个轮子的速度  cm/s
	F_Left_Speed_cm_s  = ((float)((LunZi_Diameter*Pai)*F_Left_Encoder)*100)/(float)YiQuan_Encoder; 
	F_Right_Speed_cm_s = ((float)((LunZi_Diameter*Pai)*F_Right_Encoder)*100)/(float)YiQuan_Encoder; 
	B_Left_Speed_cm_s  = ((float)((LunZi_Diameter*Pai)*B_Left_Encoder)*100)/(float)YiQuan_Encoder; 
	B_Right_Speed_cm_s = ((float)((LunZi_Diameter*Pai)*B_Right_Encoder)*100)/(float)YiQuan_Encoder; 
	
	//计算四个轮子的转速  r/min
	F_Left_Speed_RPM  = ((float)(F_Left_Encoder)*100*60)/(float)YiQuan_Encoder;
	F_Right_Speed_RPM = ((float)(F_Right_Encoder)*100*60)/(float)YiQuan_Encoder;
	B_Left_Speed_RPM  = ((float)(B_Left_Encoder)*100*60)/(float)YiQuan_Encoder;
	B_Right_Speed_RPM = ((float)(B_Right_Encoder)*100*60)/(float)YiQuan_Encoder;
}

