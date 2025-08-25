#ifndef __POSITION_H__
#define __POSITION_H__

#include "module_config.h"

typedef enum 
{
	POSITION_WAIT_MSG,
	POSITION_RUN,
	POSITION_FINE_TUNE,
	POSITION_DETECTION_GRAY,
	POSITION_RUN_FINISH
	
}position_entry_state_t;

	
typedef struct __POSITION_TABLE_TAG__
{

	double  per_distance;
	int8_t pos_index;
	double  next_distance;
}position_table_t;

typedef struct __POSITION_MSG_TAG__
{
	uint32_t acc;
	uint32_t speed;
	uint32_t dec;
	int8_t pos;
}position_msg_t;

typedef struct __POSITION_TAG__
{	
	char name[17];
	step_motor_t* hstep_motor;
	position_table_t* table;
	int8_t current_pos;
	int8_t max_pos;
	int8_t min_pos;
	SemaphoreHandle_t lock;
	SemaphoreHandle_t finish_notice;
	QueueHandle_t msg_mq;
	position_entry_state_t state;
	uint8_t busy;
}position_t;
void position_wait_finish(position_t* hpos);
void positon_notion_run_finish(position_t* hpos);
void position_init(position_t* hpos, const char* name, step_motor_t* hstep_motor , position_table_t* table, int8_t current_pos);
void position_run_to_pos(position_t* hpos, int8_t pos, uint32_t acc, uint32_t dec, uint32_t speed);
//void position_test(void);
#endif


