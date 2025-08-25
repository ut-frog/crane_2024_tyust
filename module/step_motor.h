#ifndef __STEP_MOTOR_H__
#define __STEP_MOTOR_H__
#include "bsp_config.h"

typedef struct __STEP_MOROT_TAG__		step_motor_t;

typedef enum
{
	STOP,
	RUN,
	DECEL,
	ACCEL,
	
}step_run_state_t;

typedef struct
{
	uint16_t 					last_accel_delay;
	uint32_t 					step_count;
	int32_t  					rest;
	
	int32_t 					accel_count;
	step_run_state_t 	run_state;
	int32_t 					step_delay;
	int32_t 					min_delay;
	int32_t 					decel_val;
	int32_t 					decel_start;
	uint8_t 					run_flag;
}srd_t;

typedef struct __STEP_MOTOR_INTERFACE_TAG__
{
	void (*set_dir)(uint8_t value);
	void (*enable_counter)(uint8_t value);
	void (*set_arr_cmp)(uint32_t value);
	void (*set_count)(uint32_t value);
}step_motor_interface_t;

struct __STEP_MOROT_TAG__
{
	srd_t srd;
	SemaphoreHandle_t busy;
	uint8_t sub_div;
	double gear_ratio;
	double cycle_dist;										//一圈的周长
	int32_t  current_pos;
	uint32_t target_steps;
	step_motor_interface_t* interface;
	void (*finish_callback)(step_motor_t* hstep_motor);
};

void step_motor_init(step_motor_t* hstep_motor,
										step_motor_interface_t* interface, 
										void (*finish_callback)(step_motor_t* hstep_motor),double cycle_dist, double gear_ratio,
											uint8_t sub_div);
void step_motor_move_teed(step_motor_t *hstep_motor, uint32_t step, uint32_t accel, uint32_t decel, uint32_t speed, uint8_t dir);
void step_motor_teed_iar(step_motor_t* hstep_motor);
void step_motor_move(step_motor_t *hstep_motor, uint32_t speed, uint8_t dir);
void step_motor_stop(step_motor_t *hstep_motor);
void step_motor_force_stop(step_motor_t *hstep_motor);
void step_motor_move_dist(step_motor_t *hstep_motor, double dist_cm, uint32_t accel, uint32_t decel, uint32_t speed, uint8_t dir);
void step_motor_wait_finish(step_motor_t *hstep_motor);
#endif

