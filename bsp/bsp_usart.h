#ifndef __BSP_USART_H__
#define __BSP_USART_H__
#include "mcu_lib.h"
#include "lwrb.h"

typedef struct __BSP_USART_TAG_
{
	uint8_t com_num;
	ringbuff_t* tx_buff;
	ringbuff_t* rx_buff;
	SemaphoreHandle_t tx_mutex;
	SemaphoreHandle_t rx_mutex;
	
}bsp_usart_t;

void bsp_usart_init(bsp_usart_t* bsp_husart);
#endif

