#include "app_config.h"

void mcu_init(void *para);
void led_task(void *para);
void test_entry(void *para);
void led_gpio_init(void);
void lift_pow_place_entry(void *para);
void right_pow_place_entry(void *para);





void obj_right_place_weight_high(int8_t slide_pos);
void obj_right_place_weight_low(int8_t slide_pos);
void obj_lift_place_weight_high(int8_t slide_pos);
void obj_lift_place_weight_low(int8_t slide_pos);
void obj_right_pow_weight_high(int8_t slide_pos);
void obj_right_pow_weight_low(int8_t slide_pos);
void obj_lift_pow_weight_high(int8_t slide_pos);
void obj_lift_pow_weight_low(int8_t slide_pos);

void wait_obj_lift_finish(void);
void wait_obj_right_finish(void);
#define OBJ_OPS_LOW_WEIGHT 1
#define OBJ_OPS_HIGH_WEIGHT 2

#define OBJ_OPS_POW 1
#define OBJ_OPS_PLACE 2

typedef struct
{

	uint8_t pow_or_place;
	uint8_t low_or_high;
	int8_t slide_pos; 

} obj_msg;

QueueHandle_t lift_obj_que;
QueueHandle_t right_obj_que;

SemaphoreHandle_t lift_obj_sem;
SemaphoreHandle_t right_obj_sem;

int main(void)
{
	LL_APB2_GRP1_EnableClock(LL_APB2_GRP1_PERIPH_SYSCFG);
	LL_APB1_GRP1_EnableClock(LL_APB1_GRP1_PERIPH_PWR);
	LL_AHB1_GRP1_EnableClock(LL_AHB1_GRP1_PERIPH_GPIOH);
	
	SystemClock_Config();
	xTaskCreate(mcu_init, "mcu_init", 1024, NULL, configMAX_PRIORITIES - 1, NULL);
	vTaskStartScheduler();
	while (1)
	{
	}
}

void mcu_init(void *para)
{
	#if(PLANA)
	clear_weight_grid(6, 5);
	set_weight_grid(5, 4);	
	
	clear_weight_grid(6, 1);
	set_weight_grid(5, 2);
	
	clear_weight_grid(2, 5);
	set_weight_grid(3, 4);
	
	clear_weight_grid(2, 1);
	set_weight_grid (3, 2);
	
	clear_weight_grid(1, 3);
	set_weight_grid(2, 3);	
	#endif
	
//	
//	
//	set_weight_grid(6, 5);
//	clear_weight_grid(5, 4);	
//	
//	set_weight_grid(6, 1);
//	clear_weight_grid(5, 2);
//	
//	set_weight_grid(2, 5);
//	clear_weight_grid(3, 4);
//	
//	set_weight_grid(2, 1);
//	clear_weight_grid (3, 2);
//	
//	set_weight_grid(1, 3);
//	clear_weight_grid(2, 3);	
//	
	
	app_24g_port_init();
	letter_shell_init();
	if(PLANA)
		app_button_init();
	app_ranging_init();
	
	//grayscale_init();
	tim1_init();
	tim9_init();
	tim2_init();
	tim3_init();
	tim4_init();
	tim5_init();
	lift_obj_sem = xSemaphoreCreateBinary();
	lift_obj_que = xQueueCreate(1, sizeof(obj_msg));
	right_obj_sem = xSemaphoreCreateBinary();
	right_obj_que = xQueueCreate(1, sizeof(obj_msg));
	
	xSemaphoreGive(lift_obj_sem);
	xSemaphoreGive(right_obj_sem);//说明有一个资源
	app_position_init();
	xTaskCreate(led_task, "led_run", 128, NULL, 1, NULL);
	xTaskCreate(test_entry, "test", 512, NULL, 2, NULL);
	xTaskCreate(lift_pow_place_entry, "lift_obj", 256, NULL, 3, NULL);
	xTaskCreate(right_pow_place_entry, "right_obj", 256, NULL, 3, NULL);
	
	vTaskDelete(NULL);

	while (1)
	{
	}
}

extern my_antena_l1_t hrang1;
void led_task(void *para)
{
	led_gpio_init();
	while (1)
	{
		LL_GPIO_TogglePin(GPIOC, LL_GPIO_PIN_13);
		vTaskDelay(200);
	}
}

void lift_pow_place_entry(void *para)
{
	obj_msg msg = {0};

	while (1)
	{
		xQueueReceive(lift_obj_que, &msg, portMAX_DELAY); 
		if (msg.slide_pos != 0x7f)
			slide1_goto_pos(msg.slide_pos);
		switch (msg.low_or_high) // 确定高低  				1低       2高
		{
			// 低砝码
				case 1:
					switch (msg.pow_or_place) // 确定放置还是抓取   1抓取  		2放置
					{
						// 抓取
						case 1:
							weight_grabbing(1, 1);
						break;

						// 放置
						case 2:
							place_low_stake(1);
						break;
					}
				break;

			// 高砝码
				case 2:
				{
					switch (msg.pow_or_place) // 确定放置还是抓取  1抓取  		2放置
					{
						// 抓取
						case 1:
							weight_grabbing(1, 2);
						break;
						// 放置
						case 2:
							place_high_stake(1);
						break;
					}
				}break;
			}
				xSemaphoreGive(lift_obj_sem);
	}
}

void right_pow_place_entry(void *para)
{
	obj_msg msg = {0};
	while (1)
	{
		xQueueReceive(right_obj_que, &msg, portMAX_DELAY);
		if (msg.slide_pos != 0x7f)
			slide2_goto_pos(msg.slide_pos);
		
		switch (msg.low_or_high) 			// 确定高低  				 1低       2高
		{
			// 低砝码
			case 1:
				switch (msg.pow_or_place) // 确定放置还是抓取  1抓取  		2放置
				{
					// 抓取
					case 1:
						weight_grabbing(2, 1);
					break;

					// 放置
					case 2:
						place_low_stake(2);
					break;
				}
				break;

			// 高砝码
			case 2:
				switch (msg.pow_or_place) // 确定放置还是抓取  1抓取  		2放置
				{
					// 抓取
					case 1:
						weight_grabbing(2, 2);
					break;

					// 放置
					case 2:
						place_high_stake(2);
					break;
				}	
			break;
		}
		xSemaphoreGive(right_obj_sem);
	}
}



void obj_lift_pow_weight_low(int8_t slide_pos)
{
	obj_msg msg = {0};
	if(slide_pos == 0x7f)
		return ;
	xSemaphoreTake(lift_obj_sem, portMAX_DELAY);
	msg.low_or_high = OBJ_OPS_LOW_WEIGHT;
	msg.pow_or_place = OBJ_OPS_POW;
	msg.slide_pos = slide_pos;
	xQueueSend(lift_obj_que, &msg, portMAX_DELAY);
}

void obj_lift_pow_weight_high(int8_t slide_pos)
{
	obj_msg msg = {0};
	if(slide_pos == 0x7f)
		return ;
	xSemaphoreTake(lift_obj_sem, portMAX_DELAY);
	msg.low_or_high = OBJ_OPS_HIGH_WEIGHT;
	msg.pow_or_place = OBJ_OPS_POW;
	msg.slide_pos = slide_pos;
	xQueueSend(lift_obj_que, &msg, portMAX_DELAY);
}

void obj_right_pow_weight_low(int8_t slide_pos)
{
	obj_msg msg = {0};
	if(slide_pos == 0x7f)
		return ;
	xSemaphoreTake(right_obj_sem, portMAX_DELAY);
	msg.low_or_high = OBJ_OPS_LOW_WEIGHT;
	msg.pow_or_place = OBJ_OPS_POW;
	msg.slide_pos = slide_pos;
	xQueueSend(right_obj_que, &msg, portMAX_DELAY);
}

void obj_right_pow_weight_high(int8_t slide_pos)
{
	obj_msg msg = {0};
	if(slide_pos == 0x7f)
		return ;
	xSemaphoreTake(right_obj_sem, portMAX_DELAY);
	msg.low_or_high = OBJ_OPS_HIGH_WEIGHT;
	msg.pow_or_place = OBJ_OPS_POW;
	msg.slide_pos = slide_pos;
	xQueueSend(right_obj_que, &msg, portMAX_DELAY);
}


void wait_obj_lift_finish(void)
{	
	xSemaphoreTake(lift_obj_sem, portMAX_DELAY);
	xSemaphoreGive(lift_obj_sem);
}

void wait_obj_right_finish(void)
{
	xSemaphoreTake(right_obj_sem, portMAX_DELAY);
	xSemaphoreGive(right_obj_sem);
}



void obj_lift_place_weight_low(int8_t slide_pos)
{
	obj_msg msg = {0};
	if(slide_pos == 0x7f)
		return ;
	xSemaphoreTake(lift_obj_sem, portMAX_DELAY);
	msg.low_or_high = OBJ_OPS_LOW_WEIGHT;
	msg.pow_or_place = OBJ_OPS_PLACE;
	msg.slide_pos = slide_pos;
	xQueueSend(lift_obj_que, &msg, portMAX_DELAY);
}

void obj_lift_place_weight_high(int8_t slide_pos)
{
	obj_msg msg = {0};
	if(slide_pos == 0x7f)
		return ;
	xSemaphoreTake(lift_obj_sem, portMAX_DELAY);
	msg.low_or_high = OBJ_OPS_HIGH_WEIGHT;
	msg.pow_or_place = OBJ_OPS_PLACE;
	msg.slide_pos = slide_pos;
	xQueueSend(lift_obj_que, &msg, portMAX_DELAY);
}

void obj_right_place_weight_low(int8_t slide_pos)
{
	obj_msg msg = {0};
	if(slide_pos == 0x7f)
		return ;
	xSemaphoreTake(right_obj_sem, portMAX_DELAY);
	msg.low_or_high = OBJ_OPS_LOW_WEIGHT;
	msg.pow_or_place = OBJ_OPS_PLACE;
	msg.slide_pos = slide_pos;
	xQueueSend(right_obj_que, &msg, portMAX_DELAY);
}

void obj_right_place_weight_high(int8_t slide_pos)
{
	obj_msg msg = {0};
	if(slide_pos == 0x7f)
		return ;
	xSemaphoreTake(right_obj_sem, portMAX_DELAY);
	msg.low_or_high = OBJ_OPS_HIGH_WEIGHT;
	msg.pow_or_place = OBJ_OPS_PLACE;
	msg.slide_pos = slide_pos;
	xQueueSend(right_obj_que, &msg, portMAX_DELAY);
}

#define DELAY_DIMUZHUANG		(200)



void test_entry(void *para)
{
	int8_t right_slide_pos = 0x7f;
	int8_t mid_slide_pos = 0x7f;
	int8_t lift_slide_pos = 0x7f;

	steer1_angle(STEER1_ANGEL);
	steer2_angle(STEER2_ANGEL);
	lifter2_goto_pos(-2); 			// 起升到抓取的位置
	lifter1_goto_pos(-2); 			// 起升到抓取的位置
	slide2_goto_pos(0);
	car_goto_pos(1);
	wait_car_run_finish();
//	
//	
//while(1)
//{
//		vTaskDelay(1000);
//		steer1_angle(STEER1_ANGEL_START);
//	steer2_angle(STEER2_ANGEL_START);

////modify_identify_result();
//}
	if(PLANA)
//	if(modify_identify_result())
	{
		

//	car_goto_pos(1);				//走到第一排砝码位置
//	wait_car_run_finish();			
//	wait_lifter2_run_finish();
//	wait_lifter1_run_finish();

//	logInfo("detect pos 1:");
//	weight_detection();				//识别位置2
//	view_weight_pos();
//	vTaskDelay(3000);
	mid_slide_pos = get_mid_weight(1);
		mid_second_start = 0;
	if(mid_slide_pos != 0x7f)
	{
		car_goto_pos(1);				//走到第一排砝码位置
		wait_car_run_finish();		
		second_identify_flag = 1;		
		wait_lifter2_run_finish();
		wait_lifter1_run_finish();
		obj_right_pow_weight_low(0);
		wait_obj_right_finish();
		lifter2_goto_pos(-4);
		vTaskDelay(000);
	}
	mid_slide_pos = 0x7f;

	mid_slide_pos = get_mid_weight(2);
	if(mid_slide_pos != 0x7f)
	{
		car_goto_pos(2);				//走到第二排砝码位置
		wait_car_run_finish();	
		second_identify_flag = 1;
		obj_right_pow_weight_low(0);
		wait_obj_right_finish();
		lifter2_goto_pos(-5);	
			vTaskDelay(000);
		//在这里添加延时以确保不会撞到低木桩
	}
	car_goto_pos(4);				//走到低木桩位置
	wait_car_run_finish();
	wait_lifter2_run_finish();
	lift_slide_pos = get_lift_weight(5);
	if(lift_slide_pos != 0x7f)
	{
		slide1_goto_pos(-1);
	
	}else
	{
		slide1_goto_pos(-2);
	}
		
	obj_right_place_weight_low(0);	//放置
	wait_obj_right_finish();
	
	//到这里低木桩放置结束
	
	
	lift_slide_pos = 0x7f;
	right_slide_pos = 0x7f;

	lift_slide_pos = get_lift_weight(5);
	right_slide_pos = get_right_weight(5);

	if(lift_slide_pos != 0x7f && right_slide_pos != 0x7f)
	{
		slide1_goto_pos(-1);
		slide2_goto_pos(1);
		car_goto_pos(5);
		vTaskDelay(DELAY_DIMUZHUANG);
		lifter1_goto_pos(-2);
		lifter2_goto_pos(-2);
		
		
		wait_car_run_finish();

		obj_lift_pow_weight_high(-1);
		obj_right_pow_weight_high(1);
	}else if(lift_slide_pos == 0x7f && right_slide_pos == 0x7f)
	{		
		
		slide1_goto_pos(-2);
		slide2_goto_pos(2);
		car_goto_pos(6);
		vTaskDelay(DELAY_DIMUZHUANG);
		lifter1_goto_pos(-2);
		lifter2_goto_pos(-2);

		//car_goto_pos(2);
		//vTaskDelay(250);
		//如果会撞到那么在这里加延时


		wait_car_run_finish();
//		vTaskDelay(0);
		obj_lift_pow_weight_high(-2);
		obj_right_pow_weight_high(2);
	}else if(lift_slide_pos != 0x7f && right_slide_pos == 0x7f)
	{		
		slide1_goto_pos(-1);
		slide2_goto_pos(2);		
		car_goto_pos(5);
		
		vTaskDelay(DELAY_DIMUZHUANG);
		lifter1_goto_pos(-2);
		lifter2_goto_pos(-2);

		//car_goto_pos(3);
		//vTaskDelay(250);

		obj_lift_pow_weight_high(-1);
		wait_obj_lift_finish();
		lifter1_goto_pos(-7);
		slide1_goto_pos(-3);

		car_goto_pos(6);;
		//car_goto_pos(2);
		wait_car_run_finish();
//		vTaskDelay(0);	
		obj_right_pow_weight_high(2);
		wait_obj_right_finish();
		lifter2_goto_pos(-7);
		slide2_goto_pos(3);
		//vTaskDelay();
	}else if(lift_slide_pos == 0x7f && right_slide_pos != 0x7f)
	{		
		
		slide1_goto_pos(-2);
		slide2_goto_pos(1);		
		car_goto_pos(5);
		
		vTaskDelay(DELAY_DIMUZHUANG);
		lifter1_goto_pos(-2);
		lifter2_goto_pos(-2);

		//car_goto_pos(3);
		//vTaskDelay(250);

		vTaskDelay(0);
		obj_right_pow_weight_high(1);
		wait_obj_right_finish();
		lifter2_goto_pos(-7);
		slide2_goto_pos(3);

		car_goto_pos(6);
		//car_goto_pos(2);
		wait_car_run_finish();

		obj_lift_pow_weight_high(-2);
		wait_obj_lift_finish();
		lifter1_goto_pos(-7);
		slide1_goto_pos(-3);
		//vTaskDelay();
	}
	wait_obj_lift_finish();
	wait_obj_right_finish();
	position_run_to_pos(&hpos_car, 8, 40000, 50000, 50000);;
	//car_goto_pos(8);
	obj_right_place_weight_high(3);
	obj_lift_place_weight_high(-3);
	wait_obj_lift_finish();  
	wait_obj_right_finish();

	lift_slide_pos = 0x7f;
	right_slide_pos = 0x7f;

	lift_slide_pos = get_lift_weight(3);
	right_slide_pos = get_right_weight(3);

	if(lift_slide_pos != 0x7f && right_slide_pos != 0x7f)
	{
		
		position_run_to_pos(&hpos_car, 3, 35000, 35000, 35000);;
		//car_goto_pos(3);
		vTaskDelay(350);
		//如果会撞到那么在这里加延时
		slide1_goto_pos(-1);
		slide2_goto_pos(1);
		lifter1_goto_pos(-2);
		lifter2_goto_pos(-2);
		
		wait_car_run_finish();
//		vTaskDelay(0);
		obj_lift_pow_weight_high(-1);
		obj_right_pow_weight_high(1);
	}else if(lift_slide_pos == 0x7f && right_slide_pos == 0x7f)
	{
		position_run_to_pos(&hpos_car, 2, 35000, 35000, 35000);;
		//car_goto_pos(2);
		vTaskDelay(350);
		//如果会撞到那么在这里加延时
		slide1_goto_pos(-2);
		slide2_goto_pos(2);
		lifter1_goto_pos(-2);
		lifter2_goto_pos(-2);

		wait_car_run_finish();
//		vTaskDelay(0);
		obj_lift_pow_weight_high(-2);
		obj_right_pow_weight_high(2);
	}else if(lift_slide_pos != 0x7f && right_slide_pos == 0x7f)
	{
		position_run_to_pos(&hpos_car, 3, 35000, 35000, 35000);;
		//car_goto_pos(3);
		vTaskDelay(350);
		slide1_goto_pos(-1);
		slide2_goto_pos(2);
		lifter1_goto_pos(-2);
		lifter2_goto_pos(-2);
		obj_lift_pow_weight_high(-1);
		wait_obj_lift_finish();
		lifter1_goto_pos(-7);
		slide1_goto_pos(-3);

		position_run_to_pos(&hpos_car, 2, 35000, 35000, 35000);;
		//car_goto_pos(2);
		wait_car_run_finish();
//		vTaskDelay(0);	
		obj_right_pow_weight_high(2);
		wait_obj_right_finish();
		lifter2_goto_pos(-7);
		slide2_goto_pos(3);
		//vTaskDelay();
	}else if(lift_slide_pos == 0x7f && right_slide_pos != 0x7f)
	{
		position_run_to_pos(&hpos_car, 3, 35000, 35000, 35000);;
		//car_goto_pos(3);
		vTaskDelay(350);
		slide1_goto_pos(-2);
		slide2_goto_pos(1);
		lifter1_goto_pos(-2);
		lifter2_goto_pos(-2);
		vTaskDelay(0);
		obj_right_pow_weight_high(1);
		wait_obj_right_finish();
		lifter2_goto_pos(-7);
		slide2_goto_pos(3);

		position_run_to_pos(&hpos_car, 2, 35000, 35000, 35000);;
		//car_goto_pos(2);
		wait_car_run_finish();

		obj_lift_pow_weight_high(-2);
		wait_obj_lift_finish();
		lifter1_goto_pos(-7);
		slide1_goto_pos(-3);
		//vTaskDelay();
	}
	wait_obj_lift_finish();
	wait_obj_right_finish();
	position_run_to_pos(&hpos_car, -1, 30000, 30000, 30000);
	//wait_car_run_finish();
	obj_right_place_weight_high(3);
	obj_lift_place_weight_high(-3);
	
	
	
	
	
	
	
	
	}else
	{
		
	car_goto_pos(1);				//走到第一排砝码位置
	wait_car_run_finish();			
	wait_lifter2_run_finish();
	wait_lifter1_run_finish();

	logInfo("detect pos 1:");
	weight_detection();				//识别位置2
	view_weight_pos();
	
	mid_slide_pos = get_mid_weight(hpos_car.current_pos);
	if(mid_slide_pos != 0x7f)
	{
		obj_right_pow_weight_low(0);
		wait_obj_right_finish();
		lifter2_goto_pos(-4);
		vTaskDelay(500);
	}
	mid_slide_pos = 0x7f;
	
	car_goto_pos(2);				//走到第二排砝码位置
	wait_car_run_finish();	

	logInfo("detect pos 2:");
	weight_detection();
	view_weight_pos();


	mid_slide_pos = get_mid_weight(hpos_car.current_pos);
	if(mid_slide_pos != 0x7f)
	{
		obj_right_pow_weight_low(0);
		wait_obj_right_finish();
		lifter2_goto_pos(-4);	
			vTaskDelay(500);
		//在这里添加延时以确保不会撞到低木桩
	}
	car_goto_pos(4);				//走到低木桩位置
	wait_car_run_finish();
	wait_lifter2_run_finish();
	obj_right_place_weight_low(0);	//放置
	wait_obj_right_finish();
	
	car_goto_pos(5);
	slide2_goto_pos(1);
	//在这里添加延时以确保不会撞到有了砝码的低木桩
	vTaskDelay(250);
	lifter2_goto_pos(-2);
	wait_car_run_finish();
	
	logInfo("detect pos 5!");
	weight_detection();
	view_weight_pos();
	
	lift_slide_pos = get_lift_weight(hpos_car.current_pos);
	right_slide_pos = get_right_weight(hpos_car.current_pos);
	
	obj_lift_pow_weight_high(lift_slide_pos);
	obj_right_pow_weight_high(right_slide_pos);
	wait_obj_lift_finish();
	wait_obj_right_finish();

	if(lift_slide_pos != 0x7f)	//抬升
		lifter1_goto_pos(-7);
	if(right_slide_pos != 0x7f) //抬升
		lifter2_goto_pos(-7);
	
	if(right_slide_pos != 0x7f && lift_slide_pos != 0x7f)
	{
		//如果会撞到可以在这里加延时
		wait_lifter1_run_finish();
		wait_lifter2_run_finish();
		//最差延时
		car_goto_pos(8);
	}else{
		car_goto_pos(6);
		if(lift_slide_pos != 0x7f)
		{
			lifter1_goto_pos(-7);
			slide1_goto_pos(-3);
		}
		else{
			lift_slide_pos = get_lift_weight(6);
			obj_lift_pow_weight_high(lift_slide_pos);
		}

		if(right_slide_pos != 0x7f)
		{
			lifter2_goto_pos(-7);
			slide2_goto_pos(3);
		}
		else{
			right_slide_pos = 0x7f;
			right_slide_pos = get_right_weight(6);
			obj_right_pow_weight_high(right_slide_pos);
		}
		wait_obj_lift_finish();
		wait_obj_right_finish();
		lifter1_goto_pos(-7);
		lifter2_goto_pos(-7);
		
	}
	slide1_goto_pos(-3);
	slide2_goto_pos(3);
	//如果放置到高木桩时会撞到 在这里加延时
	wait_lifter1_run_finish();
	wait_lifter2_run_finish();
	car_goto_pos(8);
	obj_right_place_weight_high(3);
	obj_lift_place_weight_high(-3);

	wait_obj_lift_finish();
	wait_obj_right_finish();

	//vTaskDelay(3000);

	lift_slide_pos = 0x7f;
	right_slide_pos = 0x7f;

	lift_slide_pos = get_lift_weight(3);
	right_slide_pos = get_right_weight(3);

	if(lift_slide_pos != 0x7f && right_slide_pos != 0x7f)
	{
		
		position_run_to_pos(&hpos_car, 3, 35000, 35000, 35000);;
		//car_goto_pos(3);
		vTaskDelay(250);
		//如果会撞到那么在这里加延时
		slide1_goto_pos(-1);
		slide2_goto_pos(1);
		lifter1_goto_pos(-2);
		lifter2_goto_pos(-2);
		
		wait_car_run_finish();
//		vTaskDelay(0);
		obj_lift_pow_weight_high(-1);
		obj_right_pow_weight_high(1);
		vTaskDelay(1800);
		//vTaskDelay();
	}else if(lift_slide_pos == 0x7f && right_slide_pos == 0x7f)
	{
		position_run_to_pos(&hpos_car, 2, 35000, 35000, 35000);;
		//car_goto_pos(2);
		vTaskDelay(250);
		//如果会撞到那么在这里加延时
		slide1_goto_pos(-2);
		slide2_goto_pos(2);
		lifter1_goto_pos(-2);
		lifter2_goto_pos(-2);

		wait_car_run_finish();
//		vTaskDelay(0);
		obj_lift_pow_weight_high(-2);
		obj_right_pow_weight_high(2);
		vTaskDelay(1800);
		//vTaskDelay(10000);
	}else if(lift_slide_pos != 0x7f && right_slide_pos == 0x7f)
	{
		position_run_to_pos(&hpos_car, 3, 35000, 35000, 35000);;
		//car_goto_pos(3);
		vTaskDelay(250);
		slide1_goto_pos(-1);
		slide2_goto_pos(2);
		lifter1_goto_pos(-2);
		lifter2_goto_pos(-2);
		obj_lift_pow_weight_high(-1);
		wait_obj_lift_finish();
		lifter1_goto_pos(-7);
		slide1_goto_pos(-3);

		position_run_to_pos(&hpos_car, 2, 35000, 35000, 35000);;
		//car_goto_pos(2);
		wait_car_run_finish();
//		vTaskDelay(0);	
		obj_right_pow_weight_high(2);
		wait_obj_right_finish();
		lifter2_goto_pos(-7);
		slide2_goto_pos(3);
		//vTaskDelay();
	}else if(lift_slide_pos == 0x7f && right_slide_pos != 0x7f)
	{
		position_run_to_pos(&hpos_car, 3, 35000, 35000, 35000);;
		//car_goto_pos(3);
		vTaskDelay(250);
		slide1_goto_pos(-2);
		slide2_goto_pos(1);
		lifter1_goto_pos(-2);
		lifter2_goto_pos(-2);
		vTaskDelay(0);
		obj_right_pow_weight_high(1);
		wait_obj_right_finish();
		lifter2_goto_pos(-7);
		slide2_goto_pos(3);

		position_run_to_pos(&hpos_car, 2, 35000, 35000, 35000);;
		//car_goto_pos(2);
		wait_car_run_finish();

		obj_lift_pow_weight_high(-2);
		wait_obj_lift_finish();
		lifter1_goto_pos(-7);
		slide1_goto_pos(-3);
		//vTaskDelay();
	}
	wait_obj_lift_finish();
	wait_obj_right_finish();
	//vTaskDelay();
	position_run_to_pos(&hpos_car, -1, 30000, 30000, 30000);
	//wait_car_run_finish();
	obj_right_place_weight_high(3);
	obj_lift_place_weight_high(-3);

	}
	
//step_motor_move(, uint32_t speed, uint8_t dir);








	
//	obj_lift_pow_weight_high(-1);
//	obj_right_pow_weight_high(0);

//	wait_obj_lift_finish();
//	wait_obj_right_finish();

//	obj_lift_place_weight_high(-1);
//	obj_right_place_weight_high(0);
	


	while (1)
	{
		vTaskDelay(1000);
	}
}

void led_gpio_init(void)
{
	LL_GPIO_InitTypeDef GPIO_InitStruct = {0};
	LL_AHB1_GRP1_EnableClock(LL_AHB1_GRP1_PERIPH_GPIOC);
	LL_GPIO_ResetOutputPin(GPIOC, LL_GPIO_PIN_13);

	GPIO_InitStruct.Pin = LL_GPIO_PIN_13;
	GPIO_InitStruct.Mode = LL_GPIO_MODE_OUTPUT;
	GPIO_InitStruct.Speed = LL_GPIO_SPEED_FREQ_LOW;
	GPIO_InitStruct.OutputType = LL_GPIO_OUTPUT_PUSHPULL;
	GPIO_InitStruct.Pull = LL_GPIO_PULL_NO;

	LL_GPIO_Init(GPIOC, &GPIO_InitStruct);
}

void Error_Handler(void)
{
	__disable_irq();
	while (1)
	{
	}
}

void test_rang_range(void)
{
	step_motor_move_dist(&hstep_motor1, 2.8, 300, 100, 100, 1);
	while(1)
	{
		if(xSemaphoreTake(hstep_motor1.busy, 0))
		{
			break;
		}else
		{
			app_get_rang2_dist();
		}
	}
	xSemaphoreGive(hstep_motor1.busy);
	step_motor_move_dist(&hstep_motor1, 5.6, 300, 100, 100, 0);
	while(1)
	{
		if(xSemaphoreTake(hstep_motor1.busy, 0))
		{
			break;
		}else
		{
			app_get_rang2_dist();
		}
	}
	
	xSemaphoreGive(hstep_motor1.busy);
	step_motor_move_dist(&hstep_motor1, 2.8, 300, 1000, 1000, 1);
	while(1)
	{
		if(xSemaphoreTake(hstep_motor1.busy, 0))
		{
			break;
		}else
		{
			app_get_rang2_dist();
		}
	}
	xSemaphoreGive(hstep_motor1.busy);
}
