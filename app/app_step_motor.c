#include "app_config.h"
//0 up 1 down
//0 lift  1 right
//position_t hpos_car;
//position_t hpos_lifter1;
//position_t hpos_lifter2;
//position_t hpos_translate1;
//position_t hpos_translate2;

void step_motor_finish_callback(step_motor_t* hstep_motor)
{
	if(hstep_motor == &hstep_lifter_rod1)
	{
		positon_notion_run_finish(&hpos_lifter1);
	}
	if(hstep_motor == &hstep_lifter_rod2)
	{
		positon_notion_run_finish(&hpos_lifter2);
	}
	if(hstep_motor == &hstep_translate1)
	{
		positon_notion_run_finish(&hpos_translate1);
	}
	if(hstep_motor == &hstep_translate2)
	{
		positon_notion_run_finish(&hpos_translate2);
	}
	if(hstep_motor == &hstep_motor1)
	{
		positon_notion_run_finish(&hpos_car);
	}
}

step_motor_t hstep_lifter_rod1 = {NULL};
static void lifter_rod1_set_count(uint32_t value);
static void lifter_rod1_set_arr_cmp(uint32_t value);
static void lifter_rod1_enable_counter(uint8_t value);
static void lifter_rod1_set_dir(uint8_t value);

step_motor_interface_t lifter_rod1_step_interface =
{
	.set_dir = lifter_rod1_set_dir,
	.enable_counter = lifter_rod1_enable_counter,
	.set_arr_cmp = lifter_rod1_set_arr_cmp,
	.set_count = lifter_rod1_set_count
};

void lifter_rod1_init(void)
{
	step_motor_init(&hstep_lifter_rod1, &lifter_rod1_step_interface, step_motor_finish_callback , 6.28318, 1, 32);
}

static void lifter_rod1_set_count(uint32_t value)
{
	LL_TIM_SetCounter(TIM2, value);
	return;
}

static void lifter_rod1_set_arr_cmp(uint32_t value)
{
	LL_TIM_OC_SetCompareCH2(TIM2, value / 2);
	LL_TIM_SetAutoReload(TIM2, value);
	return;
}

static void lifter_rod1_enable_counter(uint8_t value)
{
	
	if(value)
		LL_TIM_EnableCounter(TIM2);
	else
		LL_TIM_DisableCounter(TIM2);
	
	return;
}

static void lifter_rod1_set_dir(uint8_t value)
{
	if(value)
	{
		LL_GPIO_SetOutputPin(GPIOB, LL_GPIO_PIN_4);
	}
	else
	{
		LL_GPIO_ResetOutputPin(GPIOB, LL_GPIO_PIN_4);
	}
	
	return;
}

void TIM2_IRQHandler(void)
{
	if(LL_TIM_IsActiveFlag_UPDATE(TIM2) == 1)
	{
		LL_TIM_ClearFlag_UPDATE(TIM2);
		if(hstep_lifter_rod1.srd.run_flag)
		{
			step_motor_teed_iar(&hstep_lifter_rod1);
		}
	}
}

step_motor_t hstep_lifter_rod2 = {NULL};
static void lifter_rod2_set_count(uint32_t value);
static void lifter_rod2_set_arr_cmp(uint32_t value);
static void lifter_rod2_enable_counter(uint8_t value);
static void lifter_rod2_set_dir(uint8_t value);

step_motor_interface_t lifter_rod2_step_interface =
{
	.set_dir = lifter_rod2_set_dir,
	.enable_counter = lifter_rod2_enable_counter,
	.set_arr_cmp = lifter_rod2_set_arr_cmp,
	.set_count = lifter_rod2_set_count
};

void lifter_rod2_init(void)
{
	step_motor_init(&hstep_lifter_rod2, &lifter_rod2_step_interface, step_motor_finish_callback , 6.28318, 1, 32);
}

static void lifter_rod2_set_count(uint32_t value)
{
	LL_TIM_SetCounter(TIM3, value);
	
	return;
}

static void lifter_rod2_set_arr_cmp(uint32_t value)
{
	LL_TIM_OC_SetCompareCH1(TIM3, value / 2);
	LL_TIM_SetAutoReload(TIM3, value);
	return;
}

static void lifter_rod2_enable_counter(uint8_t value)
{
	if(value)
		LL_TIM_EnableCounter(TIM3);
	else
		LL_TIM_DisableCounter(TIM3);
	
	return;
}

static void lifter_rod2_set_dir(uint8_t value)
{
	if(value)
	{
		LL_GPIO_SetOutputPin(GPIOC, LL_GPIO_PIN_7);
	}
	else
	{
		LL_GPIO_ResetOutputPin(GPIOC, LL_GPIO_PIN_7);
	}
	return;
}

void TIM3_IRQHandler(void)
{
	if(LL_TIM_IsActiveFlag_UPDATE(TIM3) == 1)
		{
			LL_TIM_ClearFlag_UPDATE(TIM3);
			if(hstep_lifter_rod2.srd.run_flag)
			{
				step_motor_teed_iar(&hstep_lifter_rod2);
			}
		}
}

step_motor_t hstep_translate2 = {NULL};
static void translate2_set_count(uint32_t value);
static void translate2_set_arr_cmp(uint32_t value);
static void translate2_enable_counter(uint8_t value);
static void translate2_set_dir(uint8_t value);

step_motor_interface_t translate2_step_interface =
{
	.set_dir = translate2_set_dir,
	.enable_counter = translate2_enable_counter,
	.set_arr_cmp = translate2_set_arr_cmp,
	.set_count = translate2_set_count
};

void translate2_init(void)
{
	step_motor_init(&hstep_translate2, &translate2_step_interface, step_motor_finish_callback , 9.99462, 1, 32);
}

static void translate2_set_count(uint32_t value)
{
	LL_TIM_SetCounter(TIM4, value);
	
	return;
}

static void translate2_set_arr_cmp(uint32_t value)
{
	LL_TIM_OC_SetCompareCH1(TIM4, value / 2);
	LL_TIM_SetAutoReload(TIM4, value);
	return;
}

static void translate2_enable_counter(uint8_t value)
{
	if(value)
		LL_TIM_EnableCounter(TIM4);
	else
		LL_TIM_DisableCounter(TIM4);
	
	return;
}

static void translate2_set_dir(uint8_t value)
{
	if(value)
	{
		LL_GPIO_SetOutputPin(GPIOD, LL_GPIO_PIN_13);
	}
	else
	{
		LL_GPIO_ResetOutputPin(GPIOD, LL_GPIO_PIN_13);
	}
	return;
}
void TIM4_IRQHandler(void)
{
		if(LL_TIM_IsActiveFlag_UPDATE(TIM4) == 1)
		{
			LL_TIM_ClearFlag_UPDATE(TIM4);
			if(hstep_translate2.srd.run_flag)
			{
				step_motor_teed_iar(&hstep_translate2);
			}
		}
}

step_motor_t hstep_translate1 = {NULL};
static void translate1_set_count(uint32_t value);
static void translate1_set_arr_cmp(uint32_t value);
static void translate1_enable_counter(uint8_t value);
static void translate1_set_dir(uint8_t value);
void translate1_finish_callback(step_motor_t* hstep_motor);

step_motor_interface_t translate1_step_interface =
{
	.set_dir = translate1_set_dir,
	.enable_counter = translate1_enable_counter,
	.set_arr_cmp = translate1_set_arr_cmp,
	.set_count = translate1_set_count
};

void translate1_init(void)
{
	step_motor_init(&hstep_translate1, &translate1_step_interface, step_motor_finish_callback , 9.999462, 1, 32);
}

static void translate1_set_count(uint32_t value)
{
	LL_TIM_SetCounter(TIM5, value);
	
	return;
}

static void translate1_set_arr_cmp(uint32_t value)
{
	LL_TIM_OC_SetCompareCH1(TIM5, value / 2);
	LL_TIM_SetAutoReload(TIM5, value);
	return;
}

static void translate1_enable_counter(uint8_t value)
{
	if(value)
		LL_TIM_EnableCounter(TIM5);
	else
		LL_TIM_DisableCounter(TIM5);
	
	return;
}

static void translate1_set_dir(uint8_t value)
{
	if(value)
	{
		LL_GPIO_ResetOutputPin(GPIOD, LL_GPIO_PIN_0);
	}
	else
	{
		LL_GPIO_SetOutputPin(GPIOD, LL_GPIO_PIN_0);	
	}
	return;
}


void TIM5_IRQHandler(void)
{
	if(LL_TIM_IsActiveFlag_UPDATE(TIM5) == 1)
	{
		LL_TIM_ClearFlag_UPDATE(TIM5);
		if(hstep_translate1.srd.run_flag)
		{
			step_motor_teed_iar(&hstep_translate1);
		}
	}
}

step_motor_t hstep_motor1 = {NULL};
static void tim1_set_count(uint32_t value);
static void tim1_set_arr_cmp(uint32_t value);
static void tim1_enable_counter(uint8_t value);
static void tim1_set_dir(uint8_t value);

step_motor_interface_t tim1_step_interface =
{
	.set_dir = tim1_set_dir,
	.enable_counter = tim1_enable_counter,
	.set_arr_cmp = tim1_set_arr_cmp,
	.set_count = tim1_set_count
};


void app_car_init(void)
{
		step_motor_init(&hstep_motor1, &tim1_step_interface, step_motor_finish_callback, 30.0, 3.70, 32);
}

static void tim1_set_count(uint32_t value)
{
	LL_TIM_SetCounter(TIM1, value);
	return;
}

static void tim1_set_arr_cmp(uint32_t value)
{
	LL_TIM_OC_SetCompareCH1(TIM1, value / 2);
	LL_TIM_OC_SetCompareCH2(TIM1, value / 2);
	LL_TIM_OC_SetCompareCH3(TIM1, value / 2);
	LL_TIM_OC_SetCompareCH4(TIM1, value / 2);
	LL_TIM_SetAutoReload(TIM1, value);
	return;
}

static void tim1_enable_counter(uint8_t value)
{
	if(value)
		LL_TIM_EnableCounter(TIM1);
	else
		LL_TIM_DisableCounter(TIM1);
	return;
}

static void tim1_set_dir(uint8_t value)
{
	if(value)
	{
		LL_GPIO_ResetOutputPin(GPIOE, LL_GPIO_PIN_8);
		LL_GPIO_ResetOutputPin(GPIOE, LL_GPIO_PIN_10);
		LL_GPIO_SetOutputPin(GPIOE, LL_GPIO_PIN_12);
		LL_GPIO_SetOutputPin(GPIOE, LL_GPIO_PIN_15);
	}
	else
	{
		LL_GPIO_SetOutputPin(GPIOE, LL_GPIO_PIN_8);
		LL_GPIO_SetOutputPin(GPIOE, LL_GPIO_PIN_10);
		LL_GPIO_ResetOutputPin(GPIOE, LL_GPIO_PIN_12);
		LL_GPIO_ResetOutputPin(GPIOE, LL_GPIO_PIN_15);
	}
	return;
}

void TIM1_UP_TIM10_IRQHandler(void)
{
	if(LL_TIM_IsActiveFlag_UPDATE(TIM1) == 1)
	{
		LL_TIM_ClearFlag_UPDATE(TIM1);
		if(hstep_motor1.srd.run_flag)
		{
			step_motor_teed_iar(&hstep_motor1);
		}
	}
}

