#ifndef __APP_CAR_H__
#define __APP_CAR_H__

#include "module_config.h"


extern position_t hpos_car;
extern position_t hpos_lifter1;
extern position_t hpos_lifter2;
extern position_t hpos_translate1;
extern position_t hpos_translate2;

void crawl2_low(void);
void slide2_goto(int8_t slide_pos);
void car_goto(int8_t car_pos);
void app_position_init(void);

void wait_lifter2_run_finish(void);
void lifter2_goto_pos(int8_t pos);
void wait_slide2_finish(void);
void slide2_goto_pos(int8_t pos);
void wait_car_run_finish(void);
void car_goto_pos(int8_t car_pos);

void slide2_move_dist(double dist_cm, uint8_t dir); //0 lift 1 right
void wait_slide2_move_finish(void);


void wait_slide1_move_finish(void);
void slide1_move_dist(double dist_cm, uint8_t dir); 
void wait_lifter1_run_finish(void);
void lifter1_goto_pos(int8_t pos);
void wait_slide1_finish(void);
void slide1_goto_pos(int8_t pos);


void weight_grabbing(uint8_t pos, uint8_t low_or_high);
void place_low_stake(uint8_t pos);
void place_high_stake(uint8_t pos);

#endif

