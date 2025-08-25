#include "module_config.h"

//void steer



void steer1_angle(double angle)
{
	LL_TIM_OC_SetCompareCH1(TIM9, angle / 180 * 2000 + 500);
}
		
void steer2_angle(double angle)
{
	LL_TIM_OC_SetCompareCH2(TIM9, angle / 180 * 2000 + 500);
}

