#include "app_config.h"
#define CAR_OFFSET_F1_0				(-0.3)
#define CAR_OFFSET_0_1				(0)
#define CAR_OFFSET_1_2				(0)
#define CAR_OFFSET_2_3				(0)
#define CAR_OFFSET_3_4				(0)
#define CAR_OFFSET_4_5				(0)
#define CAR_OFFSET_5_6				(0)
#define CAR_OFFSET_6_7				(0)
#define CAR_OFFSET_7_8				(0)


position_table_t car_pos[] = {
	//per_distance  index  next_distannce
	{-1, 																						-1, 	130.5 									+ CAR_OFFSET_F1_0},   									// 木桩
	{130.5 + 	                    CAR_OFFSET_F1_0,   0, 	45.0  - CAR_OFFSET_F1_0 + CAR_OFFSET_0_1},  	// 起始位置
	{45.0  - 	CAR_OFFSET_F1_0 + 	CAR_OFFSET_0_1, 	 1, 	37.5  - CAR_OFFSET_0_1  + CAR_OFFSET_1_2},   	// 第一排砝码
	{37.5  - 	CAR_OFFSET_0_1  + 	CAR_OFFSET_1_2, 	 2, 	18.75 - CAR_OFFSET_1_2  + CAR_OFFSET_2_3},  	// 第二排砝码
	{18.75 - 	CAR_OFFSET_1_2	+		CAR_OFFSET_2_3, 	 3, 	18.75 - CAR_OFFSET_2_3  + CAR_OFFSET_3_4}, 		// 第三排砝码
	{18.75 -  CAR_OFFSET_2_3	+		CAR_OFFSET_3_4, 	 4, 	18.75 - CAR_OFFSET_3_4 	+ CAR_OFFSET_4_5}, 		// 中心木桩
	{18.75 -  CAR_OFFSET_3_4	+		CAR_OFFSET_4_5,		 5, 	18.75 - CAR_OFFSET_4_5  + CAR_OFFSET_5_6}, 		// 第四排砝码
	{18.75 -  CAR_OFFSET_4_5  +   CAR_OFFSET_5_6, 	 6, 	37.5  - CAR_OFFSET_5_6  + CAR_OFFSET_6_7},  	// 第五排砝码
	{37.5  -  CAR_OFFSET_5_6  + 	CAR_OFFSET_6_7, 	 7, 	25.5  - CAR_OFFSET_6_7  + CAR_OFFSET_7_8},   	// 第六排砝码
	{25.5  -	CAR_OFFSET_6_7  + 	CAR_OFFSET_7_8, 	 8, 	-1}	   // 木桩
};

position_table_t lifter_rod_pos[] =
	{
//		{-1,-4, 5}, // 预放置高木桩的位置
//		{5, -3, 4},	 // 放置低木桩的位置
//		{4, -2, 6},	 // 预放置低木桩的位置
//		{6, -1, 10}, // 放置低木桩的位置 同时也是抓取砝码的位置
//		{10, 0, -1}	 // 地面
		{-1, 		-7, 5.0},			 									// 预放置高木桩的位置				280		
		{5.0,   -6, 5.0},			 			 						// 预放置高木桩的位置				280		
		{5.0,   -5, 5.263},			 			    			// 放置高木桩的位置							同时也是离开低木桩的位置
		{5.263,	-4, 3.309 + 0.5},  		 					// 预放置低木桩的位置			161.87
		{3.309 + 0.5, -3, 1.213 - 0.5 - 0.5},	 	// 放置低木桩的位置				128.78
		{1.213 - 0.5 - 0.5 +0.5, -2, 8.618 + 0.5 +0.5 +0.5},	 	// 预抓取的位置						116.65
		{8.618 + 0.5 + 0.5, -1, 2.747 - 0.5 - 0.5}, 	// 抓取时的位置						27.47
		{2.747 - 0.5 - 0.5, 0, -1}	 		 		 			 		// 地面		
};

position_table_t translate_pos[] = {
	// per_distance   index   next_dista                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    nnce
	{-1, 							-3, 10.5480947 - 1},		// 左侧第三列 砝码
	{10.5480947 - 1, 	-2, 32.4759526}, 		// 左侧第二列 砝码
	{32.4759526, 			-1, 32.4759526},		// 左侧第一列 木桩
	{32.4759526, 			0, 	32.4759526},		// 中心原点
	{32.4759526, 			1, 	32.4759526},		// 右侧第一列 砝码
	{32.4759526, 			2, 	10.5480947 - 1},		// 右侧第二列 砝码
	{10.5480947 - 1, 	3, 	-1}							// 右侧第三列 木桩
};

position_t hpos_car;
position_t hpos_lifter1;
position_t hpos_lifter2;
position_t hpos_translate1;
position_t hpos_translate2;

void app_position_init(void)
{
	app_car_init();
	lifter_rod1_init();
	lifter_rod2_init();
	translate1_init();
	translate2_init();
	position_init(&hpos_car, "car_pos_task", &hstep_motor1, car_pos, 0);
	position_init(&hpos_lifter1, "lifter1_pos_task", &hstep_lifter_rod1, lifter_rod_pos, 0);
	position_init(&hpos_lifter2, "lifter2_pos_task", &hstep_lifter_rod2, lifter_rod_pos, 0);
	position_init(&hpos_translate1, "tran1_pos_task", &hstep_translate1, translate_pos, -1);
	position_init(&hpos_translate2, "tran2_pos_task", &hstep_translate2, translate_pos, 1);
}

void car_goto(int8_t car_pos)
{
	position_run_to_pos(&hpos_car, car_pos, 20000, 20000, 20000);
	position_wait_finish(&hpos_car);
}
SHELL_EXPORT_CMD(SHELL_CMD_PERMISSION(0) | SHELL_CMD_TYPE(SHELL_TYPE_CMD_FUNC), car_goto, car_goto, car_goto);

void slide2_goto(int8_t slide_pos)
{
	position_run_to_pos(&hpos_translate2, slide_pos, 60000, 60000, 60000);
	position_wait_finish(&hpos_translate2);
}
SHELL_EXPORT_CMD(SHELL_CMD_PERMISSION(0) | SHELL_CMD_TYPE(SHELL_TYPE_CMD_FUNC), slide2_goto, slide2_goto, slide2_goto);

void crawl2_low(void)
{
	steer1_angle(90);
	position_run_to_pos(&hpos_lifter2, -1, 100000, 100000, 100000); // 起升到放置低木桩的位置
	position_wait_finish(&hpos_lifter2);
	position_run_to_pos(&hpos_lifter2, 0, 100000, 100000, 100000); // 下降到地面抓取
	position_wait_finish(&hpos_lifter2);
	steer1_angle(STEER1_ANGEL_START); // 抓取
	vTaskDelay(500);
	position_run_to_pos(&hpos_lifter2, -2, 100000, 100000, 100000); // 起升
}
SHELL_EXPORT_CMD(SHELL_CMD_PERMISSION(0) | SHELL_CMD_TYPE(SHELL_TYPE_CMD_FUNC), crawl2_low, crawl2_low, crawl2_low);

void car_goto_pos(int8_t car_pos)
{
	position_run_to_pos(&hpos_car, car_pos, CAR_SPEED * CAR_ACC, CAR_SPEED, CAR_SPEED * CAR_ACC);
}

void wait_car_run_finish(void)
{
	position_wait_finish(&hpos_car);
}

void slide2_goto_pos(int8_t pos)
{
	position_run_to_pos(&hpos_translate2, pos, SLIDE_SPEED, SLIDE_SPEED, SLIDE_SPEED);
}

void wait_slide2_finish(void)
{
	position_wait_finish(&hpos_translate2);
}

void lifter2_goto_pos(int8_t pos)
{
	position_run_to_pos(&hpos_lifter2, pos, LIFTER_SPEED, LIFTER_SPEED*2, LIFTER_SPEED *2); 
}

void wait_lifter2_run_finish(void)
{
	position_wait_finish(&hpos_lifter2);
}

void slide2_move_dist(double dist_cm, uint8_t dir) //0 lift 1 right
{
	step_motor_move_dist(&hstep_translate2, dist_cm, 100000, 100000, 100000, dir);
}

void wait_slide2_move_finish(void)
{
	step_motor_wait_finish(&hstep_translate2);
}



void slide1_goto_pos(int8_t pos)
{
	position_run_to_pos(&hpos_translate1, pos, SLIDE_SPEED, SLIDE_SPEED *2, SLIDE_SPEED * 2);
}

void wait_slide1_finish(void)
{
	position_wait_finish(&hpos_translate1);
}

void lifter1_goto_pos(int8_t pos)
{
	position_run_to_pos(&hpos_lifter1, pos, LIFTER_SPEED, LIFTER_SPEED, LIFTER_SPEED); 
}

void wait_lifter1_run_finish(void)
{
	position_wait_finish(&hpos_lifter1);
}

void slide1_move_dist(double dist_cm, uint8_t dir) //0 lift 1 right
{
	step_motor_move_dist(&hstep_translate1, dist_cm, 100000, 100000, 100000, dir);
}

void wait_slide1_move_finish(void)
{
	step_motor_wait_finish(&hstep_translate1);
}


//执行抓取动作

void weight_grabbing(uint8_t pos, uint8_t low_or_high)			//1 
{
	position_t * hpos = NULL;
	if(pos == 1)
	{
		hpos = &hpos_lifter1;
	}else if(pos == 2)
	{
		hpos = &hpos_lifter2;
	}else
	{
		logError("para error! only 1 or 2");
		return ;
	}
	position_wait_finish(hpos);
	position_run_to_pos(hpos, -2, LIFTER_SPEED, LIFTER_SPEED, LIFTER_SPEED);
	
	//等待到位
	position_wait_finish(hpos);							
	if(hpos == &hpos_lifter1)								//等平移
	{
		position_wait_finish(&hpos_translate1);					
	}else if(hpos == &hpos_lifter2)
	{
		position_wait_finish(&hpos_translate2);
	}
	position_wait_finish(&hpos_car);
	
	//已经到位
	position_run_to_pos(hpos, -1, LIFTER_SPEED, LIFTER_SPEED, LIFTER_SPEED);
	position_wait_finish(hpos);	
	if(hpos == &hpos_lifter1)
	{
		steer1_angle(STEER1_ANGEL_START);
	}else if(hpos == &hpos_lifter2)
	{
		steer2_angle(STEER2_ANGEL_START);
	}
	if(PLANA)
		vTaskDelay(700);
	else
		vTaskDelay(700);
//	if(low_or_high == 1)
//	{
//		position_run_to_pos(hpos, -4, 80000, 80000, 80000);
//	}
//	else if(low_or_high == 2)
//	{
//		position_run_to_pos(hpos, -6, 80000, 80000, 80000);
//	}
	
	//抓取完成
}


void place_low_stake(uint8_t pos)
{	
	
	position_t * hpos = NULL;
	if(pos == 1)
	{
		hpos = &hpos_lifter1;
	}else if(pos == 2)
	{
		hpos = &hpos_lifter2;
	}else
	{
		logError("para error! only 1 or 2");
//		while(1);
		return ;
	}
	position_wait_finish(hpos);	
	position_run_to_pos(hpos, -4, LIFTER_SPEED, LIFTER_SPEED, LIFTER_SPEED);

	position_wait_finish(hpos);
	if(hpos == &hpos_lifter1)								//等平移
	{
		position_wait_finish(&hpos_translate1);					
	}else if(hpos == &hpos_lifter2)
	{
		position_wait_finish(&hpos_translate2);
	}
	wait_car_run_finish();
	
	position_run_to_pos(hpos, -3, LIFTER_SPEED, LIFTER_SPEED, LIFTER_SPEED);
	position_wait_finish(hpos);	
	
	if(hpos == &hpos_lifter1)
	{
		steer1_angle(STEER1_ANGEL);
	}else if(hpos == &hpos_lifter2)
	{
		steer2_angle(STEER2_ANGEL);
	}
	vTaskDelay(200);
	position_run_to_pos(hpos, -5, LIFTER_SPEED, LIFTER_SPEED, LIFTER_SPEED);
	position_wait_finish(hpos);	
}

void place_high_stake(uint8_t pos)
{	
	
	position_t * hpos = NULL;
	if(pos == 1)
	{
		hpos = &hpos_lifter1;
	}else if(pos == 2)
	{
		hpos = &hpos_lifter2;
	}else
	{
		logError("para error! only 1 or 2");
		//while(1);
		return ;
	}
	
	position_run_to_pos(hpos, -6, LIFTER_SPEED, LIFTER_SPEED, LIFTER_SPEED);
	position_wait_finish(hpos);	
	if(hpos == &hpos_lifter1)								//等平移
	{
		position_wait_finish(&hpos_translate1);					
	}else if(hpos == &hpos_lifter2)
	{
		position_wait_finish(&hpos_translate2);
	}
	wait_car_run_finish();
	
	position_run_to_pos(hpos, -5, LIFTER_SPEED, LIFTER_SPEED, LIFTER_SPEED);
	position_wait_finish(hpos);	

	if(hpos == &hpos_lifter1)
	{
		steer1_angle(STEER1_ANGEL);
	}else if(hpos == &hpos_lifter2)
	{
		steer2_angle(STEER2_ANGEL);
	}
	vTaskDelay(200);
	position_run_to_pos(hpos, -7, LIFTER_SPEED, LIFTER_SPEED, LIFTER_SPEED);
	position_wait_finish(hpos);	

}
