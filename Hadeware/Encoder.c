//#include "Encoder.h"

//short Encoder_L_Get(void)			//读取左编码器读数
//{
//	int16_t Temp;
//	Temp = encoder_L;//使用2023.6.4的pcb版时使用，4倍频
////	Temp = encoder_L*2.018;//2倍频变为4倍频时使用
//	encoder_L = 0;
//	return Temp;
//}
//short Encoder_R_Get(void)			//读取右编码器读数
//{
//	int16_t Temp;
//	Temp = encoder_R;//使用2023.6.4的pcb版时使用，4倍频
////	Temp = encoder_R*2.018;//2倍频变为4倍频时使用
//	encoder_R = 0;
//	return Temp;
//}
//short Encoder_L_Get_2(void)			//读取左1编码器读数
//{
//	int16_t Temp;
//	Temp = encoder_L_2;
//	encoder_L_2 = 0;
//	return Temp;
//}
//short Encoder_R_Get_2(void)			//读取右2编码器读数
//{
//	int16_t Temp;
//	Temp = encoder_R_2;
//	encoder_R_2 = 0;
//	return Temp;
//}

//void Encoder_control(void)
//{
//		Left_Read_encoder =Encoder_L_Get();			//读取编码器值
//		Right_Read_encoder=-Encoder_R_Get();		//读取编码器值
//		encoder_L_count+=Left_Read_encoder;			//左轮编码值累加
//		encoder_R_count+=Right_Read_encoder;		//右轮编码值累加
//	
//		Left_Read_encoder_2 =-Encoder_L_Get_2();	//读取编码器值
//		Right_Read_encoder_2=Encoder_R_Get_2();	    //读取编码器值
//		encoder_L_count_2+=Left_Read_encoder_2;		//左轮编码值累加
//		encoder_R_count_2+=Right_Read_encoder_2;	//右轮编码值累加
//	
////	Left_Speed_m_S=	((float) ((LunZi_Diameter*Pai)*Left_Read_encoder) )/ ((float)YiQuan_Encoder*0.001);  			//转换成平时 用的速度 0.01s是中断读取的时间
//	
//	Left_Speed_cm_S=	((float) ((LunZi_Diameter*Pai)*Left_Read_encoder)*100)/(float)YiQuan_Encoder;  				//转换成平时 用的速度 0.01s是中断读取的时间
//	Right_Speed_cm_S= ((float) ((LunZi_Diameter*Pai)*Right_Read_encoder)*100) /(float)YiQuan_Encoder				//cm/s
//		
//	Left_Speed_cm_S_2=	((float) ((LunZi_Diameter*Pai)*Left_Read_encoder_2)*100)/(float)YiQuan_Encoder;  			//转换成平时 用的速度 0.01s是中断读取的时间
//	Right_Speed_cm_S_2= ((float) ((LunZi_Diameter*Pai)*Right_Read_encoder_2)*100) /(float)YiQuan_Encoder			//cm/s
//	
//	Left_Speed_RPM=((float) (Left_Read_encoder)*100*60)/(float)YiQuan_Encoder;										//转速r/min
//	Right_Speed_RPM=((float) (Right_Read_encoder)*100*60)/(float)YiQuan_Encoder;
//	
//	Left_Speed_RPM_2=((float) (Left_Read_encoder_2)*100*60)/(float)YiQuan_Encoder;									//转速r/min
//	Right_Speed_RPM_2=((float) (Right_Read_encoder_2)*100*60)/(float)YiQuan_Encoder;
//}

