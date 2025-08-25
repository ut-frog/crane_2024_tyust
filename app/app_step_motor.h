#ifndef __APP_STEP_MOTOR_H__
#define __APP_STEP_MOTOR_H__
#include "module_config.h"


extern step_motor_t hstep_motor1;
void app_car_init(void);

extern step_motor_t hstep_lifter_rod1;
extern step_motor_t hstep_lifter_rod2;
extern step_motor_t hstep_translate1;
extern step_motor_t hstep_translate2;

void lifter_rod1_init(void);
void translate1_init(void);

void lifter_rod2_init(void);
void translate2_init(void);
#endif
