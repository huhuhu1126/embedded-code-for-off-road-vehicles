#include "operation.h"

bool Cont_1=0,Cont_2=0,Cont_3=0;

void Logic(void)
{
	if(Ei_Key1==1)Cont_1=1;
	if(Ei_Key2==1)Cont_2=1;
	if(Ei_Key3==1)Cont_3=1;
	
	if(Cont_1==0 && Cont_2==0 && Cont_3==0)
	{
		Set_PWM(0,0,0,0);
		set_motor_disable();
	}
	if(Cont_1==1)
	{
		
	}
	if(Cont_2==1)
	{
		
	}
	if(Cont_3==1)
	{
		
	}
}
