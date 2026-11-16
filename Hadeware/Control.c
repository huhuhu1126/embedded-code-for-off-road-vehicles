#include "Control.h"

uint16_t TIM6_Count=0;
uint8_t Num = 0;
uint8_t USART_RX_STA[3] = { 0 };       //接收状态标记	  

uint8_t fire_recive_data[64];       //野火接收数据

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)  	//回调函数
{
	if(htim==&htim6)  //10ms
	{
//		printf("Theta_Err=%3d\r\n",Theta_Err);
		Read_Encoder_control();
		Trace_King_2();
		zoulu();
//		Trace_Test();
//		TIM6_Count++;
//		if(TIM6_Count>100)
//		{
//			HAL_UART_Transmit(&huart2,USART2_Tx,1,50);
//			TIM6_Count=0;
//		}
		if(Wan_En) Wan_Time++;
		/*oled*/
		/*0,0,0*/
//		aim_speed=85;
//		set_pid(&B_Left_wheel,7.6,0,0);  // 左轮闭环pid    /*7.6,0,0.15*/
//		set_pid(&F_Right_wheel,0,0,0); // 右轮闭环pid   *7.5,0,0*/
//		set_pid(&F_Left_wheel, 0,0,0);  // 左轮闭环pid    /*7.7, 0, 0.02*/
//		set_pid(&B_Right_wheel,0,0,0); // 右轮闭环pid /*7.5,0,0*/
//		Speed_closeloop();
//		Set_PWM(F_L_pid_out, F_R_pid_out, B_L_pid_out, B_R_pid_out);
////		Set_PWM(520,450,520,450);
//		OLED_Float(3,50,F_Left_Speed_cm_s,12);
//		OLED_Float(4,50,F_Right_Speed_cm_s,12);
//		OLED_Float(5,50,B_Left_Speed_cm_s,12);
//		OLED_Float(6,50,B_Right_Speed_cm_s,12);
//		OLED_Float(3,50,F_Left_Encoder,12);
//		OLED_Float(4,50,F_Right_Encoder,12);
//		OLED_Float(5,50,B_Left_Encoder,12);
//		OLED_Float(6,50,B_Right_Encoder,12);
		/*************************************************/
//		printf("1111:%.2f\r\n",F_Left_Speed_cm_s);
//		printf("2222:%.2f\r\n",F_Right_Speed_cm_s);
//		printf("3333:%.2f\r\n",B_Left_Speed_cm_s);
//		printf("4444:%.2f\r\n",B_Right_Speed_cm_s);
//		printf("--------------\r\n");
	}
}

int temp_test;//野火读取整型数据
//@brief  野火PID助手函数
void PID_DeBug_Control(void)//	//用来野火助手看波形  需要读取编码值才有波形
{
	temp_test = F_Left_Speed_cm_s;			//修改需要显示的数值（如:F_Left_Speed_cm_s,F_Right_Speed_cm_s,B_Left_Speed_cm_s,B_Right_Speed_cm_s）
	#if defined(PID_ASSISTANT_EN)
	set_computer_value(SEND_FACT_CMD, CURVES_CH1, &temp_test, 1);	//给通道1发送实际值
	#endif
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)        //回调函数
{
	if(huart->Instance==USART2)    
	{
		HAL_UART_Receive_IT(&huart2,USART_RX_STA,1);
		Num++;
	}
}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
	if(GPIO_Pin == E1_Pin)
	{
		Ei_Key1=1;
//		printf("E1\r\n");
	}
	if(GPIO_Pin == E2_Pin)
	{
		Ei_Key1=1;
//		printf("E2\r\n");
	}
	if(GPIO_Pin == E3_Pin)
	{
		Ei_Key1=1;
//		printf("E3\r\n");
	}
}

/*********************************************************************
 *  函数名称：Read_Data(u8 *Data)
 *  函数功能：读取串口数据并赋给数据缓存区
 *  形    参：*Data，指针
 *  输    出：无
 *  备    注：
 *			   	   
 ********************************************************************/    
void Read_Data(uint16_t *Data)	       
{
	u8 y=0;
	uint16_t Receive_data = 0;       //数据缓存区
	
	HAL_UART_Transmit(&huart2,USART2_Tx,1,50);//发送数据
	
///////////////////////////数字量数值///////////////////////////////	
	while(Num != 2)
	{
		HAL_Delay(1);
		if(y>7)
		{
			y=0;
			break;
		}
		y++;
	}
	Receive_data = USART_RX_STA[1];
	Receive_data <<= 8;
	Receive_data |= USART_RX_STA[0];

	*Data = Receive_data;

	Num = 0; 
}
