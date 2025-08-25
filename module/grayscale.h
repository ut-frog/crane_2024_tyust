#ifndef __GRAYSCALE_H__
#define __GRAYSCALE_H__
#include "bsp_config.h"
void grayscale_port_init(void);
void grayscale_init(void);
uint16_t get_gray_value(uint8_t ch);
#endif

