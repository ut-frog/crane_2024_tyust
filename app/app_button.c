#include "app_config.h"

uint8_t second_identify_flag = 0;
uint8_t mid_second_start = 1;

static Button btn1;

static Button laser1;
static Button laser2;
static Button laser3;


static uint8_t key_get_level(uint8_t id);
static void button_task(void * para);
static void btn_handler(void* btn);

void btn_gpio_init(void)
{
	LL_GPIO_InitTypeDef GPIO_InitStruct = {0};
	
  LL_AHB1_GRP1_EnableClock(LL_AHB1_GRP1_PERIPH_GPIOA);
	LL_AHB1_GRP1_EnableClock(LL_AHB1_GRP1_PERIPH_GPIOE);
	
	LL_GPIO_StructInit(&GPIO_InitStruct);
  GPIO_InitStruct.Pin = LL_GPIO_PIN_15;
  GPIO_InitStruct.Speed = LL_GPIO_SPEED_FREQ_LOW;
  GPIO_InitStruct.Mode = LL_GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = LL_GPIO_PULL_UP;
  LL_GPIO_Init(GPIOA, &GPIO_InitStruct);
	
	LL_GPIO_StructInit(&GPIO_InitStruct);
	GPIO_InitStruct.Pin = LL_GPIO_PIN_2|LL_GPIO_PIN_3|LL_GPIO_PIN_1;
  GPIO_InitStruct.Mode = LL_GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = LL_GPIO_PULL_DOWN;
  LL_GPIO_Init(GPIOE, &GPIO_InitStruct);
	
}


void app_button_init(void)
{
	btn_gpio_init();
	button_init(&btn1,key_get_level , 0, 0);
	button_attach(&btn1, PRESS_DOWN, btn_handler);
	button_start(&btn1);
	
	button_init(&laser1,key_get_level , 1, 1);
	button_attach(&laser1, PRESS_DOWN, btn_handler);
	button_start(&laser1);
	
	button_init(&laser2,key_get_level , 1, 2);
	button_attach(&laser2, PRESS_DOWN, btn_handler);
	button_start(&laser2);
	
	button_init(&laser3,key_get_level , 1, 3);
	button_attach(&laser3, PRESS_DOWN, btn_handler);
	button_start(&laser3);
	
	xTaskCreate(button_task, "btn_task", 128, NULL, 4, NULL);
}



static uint8_t key_get_level(uint8_t id)
{                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                      
	uint8_t ret = 0;
	switch(id)
	{
		case 0:
			ret = LL_GPIO_IsInputPinSet(GPIOA, LL_GPIO_PIN_15);
		break;	
		case 1:
			ret = LL_GPIO_IsInputPinSet(GPIOE, LL_GPIO_PIN_1);
		break;	
		case 2:
			ret = LL_GPIO_IsInputPinSet(GPIOE, LL_GPIO_PIN_2);
		break;	
		case 3:
			ret = LL_GPIO_IsInputPinSet(GPIOE, LL_GPIO_PIN_3);
		break;	
	}
	return ret;
}

static void button_task(void * para)
{
	while(1)
	{
		button_ticks();
		vTaskDelay(TICKS_INTERVAL);
	}
}

static void btn_handler(void* btn)
{
	
	#if(PLANA)
	if(btn == &btn1 && get_button_event(btn) == PRESS_DOWN)
	{
		logInfo("btn1 press_down!");
	}
	
	if(btn == &laser1 && get_button_event(btn) == PRESS_DOWN)
	{
		if(!second_identify_flag)
		{
//		clear_weight_grid(2, 1);
//		set_weight_grid (3, 2);
			logInfo("frist lift Outside: Yes");
			set_weight_grid(2, 1);
			clear_weight_grid (3, 2);
		}else
		{
			
//			clear_weight_grid(6, 1);
//			set_weight_grid(5, 2);
			logInfo("sacond lift Outside: Yes");
			set_weight_grid(6, 1);
			clear_weight_grid(5, 2);
			
		}
		logInfo("laser1 press_down!");
	}
	
	if(btn == &laser2 && get_button_event(btn) == PRESS_DOWN)
	{

//		clear_weight_grid(1, 3);
//		set_weight_grid(2, 3);
		if(mid_second_start)
		{
			set_weight_grid(1, 3);
			clear_weight_grid(2, 3);
			logInfo("Mid1:Yes");
		}
//		logInfo("laser2 press_down!");
	}

	if(btn == &laser3 && get_button_event(btn) == PRESS_DOWN)
	{
		if(!second_identify_flag)
		{
			
//			clear_weight_grid(2, 5);
//			set_weight_grid(3, 4);
			logInfo("frist right Outside: Yes");
			set_weight_grid(2, 5);
			clear_weight_grid(3, 4);
		}else
		{
//			clear_weight_grid(6, 5);
//			set_weight_grid(5, 4);
			logInfo("sacond right Outside: Yes");
			set_weight_grid(6, 5);
			clear_weight_grid(5, 4);
		}
		logInfo("laser3 press_down!");
	}
	#endif
}



