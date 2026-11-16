#include "Xunji.h"

/*白线1 绿色0*/
void Trace_King(void)
{
	if(Xin1==0 && Xin2==0  && Xin3==0  && Xin4==0  && Xin5==0  && Xin6==0  && Xin7==0  && Xin8==0 && 
	   Xin9==0 && Xin10==0 && Xin11==0 && Xin12==0 && Xin13==0 && Xin14==0 && Xin15==0 && Xin16==0)
	{Theta_Err=185;}//直行
	if(Xin8==1 || Xin9==1 ||(Xin8==1 && Xin9==1))//中间两条检车到白线后直行
	{Theta_Err=185;}//直行
	if(Xin7==1)
	{Theta_Err=179;}//左转1
	if(Xin6==1)                        //6
	{Theta_Err=165;}//左转2             
	if(Xin5==1)                        //5
	{Theta_Err=152;}//左转4                            
	if(Xin4==1)                        //4
	{Theta_Err=148;}//左转4 	//4
	if(Xin3==1)                        //3
	{Theta_Err=143;}//左转4 	//3
	if(Xin2==1)                      //2
	{Theta_Err=137;}//左转4                  
	if(Xin1==1)                        //1
	{Theta_Err=130;}//左转7

	if(Xin10==1)
	{Theta_Err=189;}//右转1
	if(Xin10==1&&Xin11==1)
	{Theta_Err=194;}//右转1
	if(Xin11==1)
	{Theta_Err=199;}//右转2
	if(Xin12==1)
	{Theta_Err=211;}//右转3
	if(Xin13==1)
	{Theta_Err=221;}//右转4
	if(Xin14==1)
	{Theta_Err=232;}//右转5
	if(Xin15==1)
	{Theta_Err=240;}//右转6
	if(Xin16==1)
	{Theta_Err=250;}//右转7
}

void Trace_King_2(void)
{
	if(Xin1==0 && Xin2==0  && Xin3==0  && Xin4==0  && Xin5==0  && Xin6==0  && Xin7==0  && Xin8==0 && 
	   Xin9==0 && Xin10==0 && Xin11==0 && Xin12==0 && Xin13==0 && Xin14==0 && Xin15==0 && Xin16==0)
	{Theta_Err=185;}//直行
	else if(Xin8==1 || Xin9==1 ||(Xin8==1 && Xin9==1))//中间两条检车到白线后直行
	{Theta_Err=185;}//直行
	else if(Xin1==1)                        //1
	{Theta_Err=177;}//左转7
	else if(Xin2==1)                      //2
	{Theta_Err=179;}//左转4  
	else if(Xin3==1)                        //3
	{Theta_Err=180;}//左转4 	            //3
	else if(Xin4==1)                        //4
	{Theta_Err=181;}//左转4 	
	else if(Xin5==1)                        //5
	{Theta_Err=182;}//左转4   
	else if(Xin6==1)                        //6
	{Theta_Err=183;}//左转2   
	else if(Xin7==1)
	{Theta_Err=184;}//左转1
	
	else if(Xin16==1)
	{Theta_Err=193;}//右转7
	else if(Xin15==1)
	{Theta_Err=191;}//右转6
	else if(Xin14==1)
	{Theta_Err=190;}//右转5
	else if(Xin13==1)
	{Theta_Err=189;}//右转4
	else if(Xin12==1)
	{Theta_Err=188;}//右转3
	else if(Xin11==1)
	{Theta_Err=187;}//右转2
	else if(Xin10==1)
	{Theta_Err=186;}//右转1
}

void Trace_Test(void)
{
	printf("Xin1: %d\r\n",(int)Xin1);
	printf("Xin2: %d\r\n",(int)Xin2);
	printf("Xin3: %d\r\n",(int)Xin3);
	printf("Xin4: %d\r\n",(int)Xin4);
	printf("Xin5: %d\r\n",(int)Xin5);
	printf("Xin6: %d\r\n",(int)Xin6);
	printf("Xin7: %d\r\n",(int)Xin7);
	printf("Xin8: %d\r\n",(int)Xin8);
	printf("Xin9: %d\r\n",(int)Xin9);
	printf("Xin10:%d\r\n",(int)Xin10);
	printf("Xin11:%d\r\n",(int)Xin11);
	printf("Xin12:%d\r\n",(int)Xin12);
	printf("Xin13:%d\r\n",(int)Xin13);
	printf("Xin14:%d\r\n",(int)Xin14);
	printf("Xin15:%d\r\n",(int)Xin15);
	printf("Xin16:%d\r\n",(int)Xin16);
}


