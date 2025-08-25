#ifndef __APP_RANGING_H__
#define __APP_RANGING_H__
#include "module_config.h"

extern SemaphoreHandle_t rang_init_sem;
void app_ranging_port_init(void);
void app_ranging_init(void);
void weight_detection(void);
void view_weight_pos(void);
void weight_get_car_and_slide_pos(uint8_t weight_pos, int8_t *car_pos, int8_t *slide_pos);
void clear_weight_grid(uint8_t i, uint8_t j);
void set_weight_grid(uint8_t i, uint8_t j);
int8_t get_right_weight(int8_t car_pos);
int8_t get_lift_weight(int8_t car_pos);
int8_t get_mid_weight(int8_t car_pos);
int32_t app_get_rang1_dist(void);
int32_t app_get_rang2_dist(void);
#endif

