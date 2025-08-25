#include "app_config.h"

double positon_calc_run_to_pos_dist(position_t* hpos, int8_t pos, int8_t* dir);
void positon_entry(void* para);

void position_init(position_t* hpos, const char* name, step_motor_t* hstep_motor , position_table_t* table, int8_t current_pos)
{
	
	hpos->current_pos = current_pos;
	hpos->table = table;
	for(uint8_t i = 0; hpos->table[i].next_distance != -1; i++)		//确定有多少个node
	{
			hpos->max_pos = hpos->table[i].pos_index;									//并确定最大的索引
	}
	hpos->max_pos++;																							//并确定最大的索引
	hpos->min_pos = hpos->table[0].pos_index;											//确定最小的索引
	if(hpos->current_pos >hpos->max_pos)
		hpos->current_pos = hpos->max_pos;	
	if(hpos->current_pos < hpos->min_pos)
		hpos->current_pos = hpos->max_pos;
	if(hpos->current_pos != hpos->current_pos)
		logInfo("pos  beyond the scope");
	hpos->finish_notice = xSemaphoreCreateBinary();								
	hpos->lock = xSemaphoreCreateBinary();
	xSemaphoreGive(hpos->lock);
	hpos->msg_mq = xQueueCreate(1, sizeof(position_msg_t));
	memset(hpos->name, 0, 17);
	if(strlen(name) > 16)
	{
		strncpy(hpos->name, name, 16);
	}else
	{
		strcpy(hpos->name, name);
	}
	hpos->hstep_motor = hstep_motor;
	hpos->busy = 0;
	xTaskCreate(positon_entry, hpos->name, 256, hpos, 4, NULL);
}

void positon_entry(void* para)
{
	position_t* hpos = (position_t* )para;
	position_msg_t msg;
	int8_t dir;
	while(1)
	{
		switch(hpos->state)
		{
			case POSITION_WAIT_MSG:
			{
				xQueueReceive(hpos->msg_mq, &msg, portMAX_DELAY);
				hpos->state = POSITION_RUN;
			}break;
			
			case POSITION_RUN:
			{

				double dist = 0;
				dist = positon_calc_run_to_pos_dist(hpos, msg.pos, &dir);
				if(dist == 0)
					hpos->state = POSITION_RUN_FINISH;
				else{
					step_motor_move_dist(hpos->hstep_motor, dist, msg.acc, msg.dec, msg.speed, dir);
					xSemaphoreTake(hpos->finish_notice, portMAX_DELAY);
					hpos->state = POSITION_RUN_FINISH;
				}
				
			}break;
			case POSITION_FINE_TUNE:
			{
				hpos->busy = 2;
//				step_motor_move_dist(hpos->hstep_motor, 100, msg.acc, msg.dec, msg.speed, dir);
//				hpos->state = POSITION_DETECTION_GRAY;
			}
			case POSITION_DETECTION_GRAY:
			{
//					hpos->state = POSITION_RUN_FINISH;
				//}
			}break;
			
			case POSITION_RUN_FINISH:
			{
				hpos->state = POSITION_WAIT_MSG;
				hpos->current_pos = msg.pos;
				msg.acc = 0;
				msg.dec = 0;
				msg.pos = 0;
				msg.speed = 0;
				hpos->busy = 0;
				dir = 0;
				
				xSemaphoreGive(hpos->lock);
			}break;
		}
	}
}

void positon_notion_run_finish(position_t* hpos)
{
	if(hpos->state == POSITION_RUN)
		xSemaphoreGiveFromISR(hpos->finish_notice, NULL);
}


double positon_calc_run_to_pos_dist(position_t* hpos, int8_t pos, int8_t *dir)
{
	double dist = 0;
	uint8_t current_table_index = 0;
	
	if(pos == hpos->current_pos || pos > hpos->max_pos || pos < hpos->min_pos)
		return 0;
	current_table_index = hpos->current_pos - hpos->table[0].pos_index;
	
	//前进  
	//对于平移电机		 	0是向左 	1是向右
	//对于车的电机			0是向后 	1是向前  
	//对于上下的电机		0是向上 	1是向下
	if(pos  > hpos->current_pos) 		
	{
		for(uint8_t i = pos - hpos->current_pos; i; i--, current_table_index++)
		{
			dist += hpos->table[current_table_index].next_distance;
		}
		*dir = 1;
	}
	
	if(pos  < hpos->current_pos)		//后退
	{
		for(uint8_t i = hpos->current_pos - pos; i; i--, current_table_index--)
		{
			dist += hpos->table[current_table_index].per_distance;
		}
		*dir = 0;
	}
	
	return dist;
}


void position_run_to_pos(position_t* hpos, int8_t pos, uint32_t acc, uint32_t dec, uint32_t speed)
{
	position_msg_t msg;		
	if(hpos->current_pos == pos)
		return ;
	xSemaphoreTake(hpos->lock, portMAX_DELAY);
	msg.acc = acc;
	msg.dec = dec;
	msg.pos = pos;
	msg.speed = speed;
	hpos->busy = 1;
	xQueueSend(hpos->msg_mq, &msg, portMAX_DELAY);
}

void position_wait_finish(position_t* hpos)
{
	xSemaphoreTake(hpos->lock, portMAX_DELAY);
	xSemaphoreGive(hpos->lock);
}


//position_t hpos_test;

//void position_test(void)
//{
//	position_init(&hpos_test, "position_test", &hstep_translate2, translate_pos, 2);
//	position_run_to_pos(&hpos_test, 3, 5000, 5000, 5000);
//}
