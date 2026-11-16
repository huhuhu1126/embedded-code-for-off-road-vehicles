#include "bsp_sys.h"

#define CAR_TYPE 0
#if CAR_TYPE
	#define Xin1  HAL_GPIO_ReadPin(GPIOE,GPIO_PIN_0)
	#define Xin2  HAL_GPIO_ReadPin(GPIOE,GPIO_PIN_1)
	#define Xin3  HAL_GPIO_ReadPin(GPIOE,GPIO_PIN_2)
	#define Xin4  HAL_GPIO_ReadPin(GPIOE,GPIO_PIN_3)
	#define Xin5  HAL_GPIO_ReadPin(GPIOE,GPIO_PIN_4)
	#define Xin6  HAL_GPIO_ReadPin(GPIOE,GPIO_PIN_5)
	#define Xin7  HAL_GPIO_ReadPin(GPIOE,GPIO_PIN_6)
	#define Xin8  HAL_GPIO_ReadPin(GPIOF,GPIO_PIN_0)
	#define Xin9  HAL_GPIO_ReadPin(GPIOF,GPIO_PIN_1)
	#define Xin10 HAL_GPIO_ReadPin(GPIOF,GPIO_PIN_2)
	#define Xin11 HAL_GPIO_ReadPin(GPIOF,GPIO_PIN_3)
	#define Xin12 HAL_GPIO_ReadPin(GPIOF,GPIO_PIN_4)
	#define Xin13 HAL_GPIO_ReadPin(GPIOF,GPIO_PIN_5)
	#define Xin14 HAL_GPIO_ReadPin(GPIOF,GPIO_PIN_6)
	#define Xin15 HAL_GPIO_ReadPin(GPIOF,GPIO_PIN_7)
	#define Xin16 HAL_GPIO_ReadPin(GPIOF,GPIO_PIN_8)
#else
	#define Xin1  !HAL_GPIO_ReadPin(GPIOE,GPIO_PIN_0)
	#define Xin2  !HAL_GPIO_ReadPin(GPIOE,GPIO_PIN_1)
	#define Xin3  !HAL_GPIO_ReadPin(GPIOE,GPIO_PIN_2)
	#define Xin4  !HAL_GPIO_ReadPin(GPIOE,GPIO_PIN_3)
	#define Xin5  !HAL_GPIO_ReadPin(GPIOE,GPIO_PIN_4)
	#define Xin6  !HAL_GPIO_ReadPin(GPIOE,GPIO_PIN_5)
	#define Xin7  !HAL_GPIO_ReadPin(GPIOE,GPIO_PIN_6)
	#define Xin8  !HAL_GPIO_ReadPin(GPIOF,GPIO_PIN_0)
	#define Xin9  !HAL_GPIO_ReadPin(GPIOF,GPIO_PIN_1)
	#define Xin10 !HAL_GPIO_ReadPin(GPIOF,GPIO_PIN_2)
	#define Xin11 !HAL_GPIO_ReadPin(GPIOF,GPIO_PIN_3)
	#define Xin12 !HAL_GPIO_ReadPin(GPIOF,GPIO_PIN_4)
	#define Xin13 !HAL_GPIO_ReadPin(GPIOF,GPIO_PIN_5)
	#define Xin14 !HAL_GPIO_ReadPin(GPIOF,GPIO_PIN_6)
	#define Xin15 !HAL_GPIO_ReadPin(GPIOF,GPIO_PIN_7)
	#define Xin16 !HAL_GPIO_ReadPin(GPIOF,GPIO_PIN_8)
#endif
void Trace_King(void);
void Trace_Test(void);
void Trace_King_2(void);

