#include "app_config.h"

uint32_t rang1_buff[256] = {0};

uint32_t rang2_buff[256] = {0};


#define RANG1_RINGBUFF_SIZE (32)
my_antena_l1_t hrang1;
ringbuff_t ranging1_rx;
uint8_t ring1_buff[RANG1_RINGBUFF_SIZE];

TaskHandle_t ring1_task_handle;

#define RANG2_RINGBUFF_SIZE (32)
my_antena_l1_t hrang2;
ringbuff_t ranging2_rx;
uint8_t ring2_buff[RANG2_RINGBUFF_SIZE];
TaskHandle_t ring2_task_handle;

void ring_callback(my_antena_l1_t *hantena, uint8_t event);

void app_ranging_port_init(void)
{
	LL_USART_InitTypeDef USART_InitStruct = {0};
	LL_GPIO_InitTypeDef GPIO_InitStruct = {0};

	LL_APB1_GRP1_EnableClock(LL_APB1_GRP1_PERIPH_UART4);
	LL_AHB1_GRP1_EnableClock(LL_AHB1_GRP1_PERIPH_GPIOC);

	GPIO_InitStruct.Pin = LL_GPIO_PIN_10 | LL_GPIO_PIN_11;
	GPIO_InitStruct.Mode = LL_GPIO_MODE_ALTERNATE;
	GPIO_InitStruct.Speed = LL_GPIO_SPEED_FREQ_VERY_HIGH;
	GPIO_InitStruct.OutputType = LL_GPIO_OUTPUT_PUSHPULL;
	GPIO_InitStruct.Pull = LL_GPIO_PULL_NO;
	GPIO_InitStruct.Alternate = LL_GPIO_AF_8;
	LL_GPIO_Init(GPIOC, &GPIO_InitStruct);
	//  PC10   ------> UART4_TX
	//  PC11   ------> UART4_RX
	NVIC_SetPriority(UART4_IRQn, NVIC_EncodePriority(NVIC_GetPriorityGrouping(), 5, 0));
	NVIC_EnableIRQ(UART4_IRQn);

	USART_InitStruct.BaudRate = 115200;
	USART_InitStruct.DataWidth = LL_USART_DATAWIDTH_8B;
	USART_InitStruct.StopBits = LL_USART_STOPBITS_1;
	USART_InitStruct.Parity = LL_USART_PARITY_NONE;
	USART_InitStruct.TransferDirection = LL_USART_DIRECTION_TX_RX;
	USART_InitStruct.HardwareFlowControl = LL_USART_HWCONTROL_NONE;
	USART_InitStruct.OverSampling = LL_USART_OVERSAMPLING_16;
	LL_USART_Init(UART4, &USART_InitStruct);
	LL_USART_ConfigAsyncMode(UART4);
	LL_USART_Enable(UART4);

	LL_USART_EnableIT_RXNE(UART4);

	LL_APB1_GRP1_EnableClock(LL_APB1_GRP1_PERIPH_UART5);

	LL_AHB1_GRP1_EnableClock(LL_AHB1_GRP1_PERIPH_GPIOC);
	LL_AHB1_GRP1_EnableClock(LL_AHB1_GRP1_PERIPH_GPIOD);
	/**UART5 GPIO Configuration
	PC12   ------> UART5_TX
	PD2   ------> UART5_RX
	*/
	GPIO_InitStruct.Pin = LL_GPIO_PIN_12;
	GPIO_InitStruct.Mode = LL_GPIO_MODE_ALTERNATE;
	GPIO_InitStruct.Speed = LL_GPIO_SPEED_FREQ_VERY_HIGH;
	GPIO_InitStruct.OutputType = LL_GPIO_OUTPUT_PUSHPULL;
	GPIO_InitStruct.Pull = LL_GPIO_PULL_NO;
	GPIO_InitStruct.Alternate = LL_GPIO_AF_8;
	LL_GPIO_Init(GPIOC, &GPIO_InitStruct);

	GPIO_InitStruct.Pin = LL_GPIO_PIN_2;
	GPIO_InitStruct.Mode = LL_GPIO_MODE_ALTERNATE;
	GPIO_InitStruct.Speed = LL_GPIO_SPEED_FREQ_VERY_HIGH;
	GPIO_InitStruct.OutputType = LL_GPIO_OUTPUT_PUSHPULL;
	GPIO_InitStruct.Pull = LL_GPIO_PULL_NO;
	GPIO_InitStruct.Alternate = LL_GPIO_AF_8;
	LL_GPIO_Init(GPIOD, &GPIO_InitStruct);

	NVIC_SetPriority(UART5_IRQn, NVIC_EncodePriority(NVIC_GetPriorityGrouping(), 5, 0));
	NVIC_EnableIRQ(UART5_IRQn);

	USART_InitStruct.BaudRate = 115200;
	USART_InitStruct.DataWidth = LL_USART_DATAWIDTH_8B;
	USART_InitStruct.StopBits = LL_USART_STOPBITS_1;
	USART_InitStruct.Parity = LL_USART_PARITY_NONE;
	USART_InitStruct.TransferDirection = LL_USART_DIRECTION_TX_RX;
	USART_InitStruct.HardwareFlowControl = LL_USART_HWCONTROL_NONE;
	USART_InitStruct.OverSampling = LL_USART_OVERSAMPLING_16;
	LL_USART_Init(UART5, &USART_InitStruct);
	LL_USART_ConfigAsyncMode(UART5);
	LL_USART_Enable(UART5);
	LL_USART_EnableIT_RXNE(UART5);
}

void ring1_write(const char *dat, uint32_t len)
{
	for (short i = 0; i < len; i++)
	{
		while (LL_USART_IsActiveFlag_TC(UART4) != 1)
		{

		}; // 等待发送完成
		LL_USART_TransmitData8(UART4, (uint8_t)(dat[i] & ((uint8_t)0xff)));
	}
}

uint32_t ring1_read(char *dat, uint32_t len)
{
	return ringbuff_read(&ranging1_rx, dat, len);
}

void ring2_write(const char *dat, uint32_t len)
{
	for (short i = 0; i < len; i++)
	{
		while (LL_USART_IsActiveFlag_TC(UART5) != 1)
		{

		}; // 等待发送完成
		LL_USART_TransmitData8(UART5, (uint8_t)(dat[i] & ((uint8_t)0xff)));
	}
}

uint32_t ring2_read(char *dat, uint32_t len)
{
	return ringbuff_read(&ranging2_rx, dat, len);
}

SemaphoreHandle_t rang_init_sem;
void app_rang_init_entry(void *para)
{
  LL_GPIO_InitTypeDef GPIO_InitStruct = {0};
	LL_AHB1_GRP1_EnableClock(LL_AHB1_GRP1_PERIPH_GPIOC);

//	my_ant_resp_t *resp1 = NULL;
//	my_ant_resp_t *resp2 = NULL;
	
	GPIO_InitStruct.Pin = LL_GPIO_PIN_8|LL_GPIO_PIN_9;
  GPIO_InitStruct.Mode = LL_GPIO_MODE_OUTPUT;
  GPIO_InitStruct.Speed = LL_GPIO_SPEED_FREQ_LOW;
  GPIO_InitStruct.OutputType = LL_GPIO_OUTPUT_PUSHPULL;
  GPIO_InitStruct.Pull = LL_GPIO_PULL_NO;
  LL_GPIO_Init(GPIOC, &GPIO_InitStruct);
//	LL_GPIO_ResetOutputPin(GPIOC, LL_GPIO_PIN_8|LL_GPIO_PIN_9);
	LL_GPIO_SetOutputPin(GPIOC, LL_GPIO_PIN_8|LL_GPIO_PIN_9);
//	LL_GPIO_SetOutputPin(GPIOC, LL_GPIO_PIN_8);
	app_ranging_port_init();
	rang_init_sem = xSemaphoreCreateBinary();
	xSemaphoreTake(rang_init_sem, 0);
	
	ringbuff_init(&ranging1_rx, ring1_buff, RANG1_RINGBUFF_SIZE);
	ringbuff_init(&ranging2_rx, ring2_buff, RANG2_RINGBUFF_SIZE);

//my_antenna_l1_init(&hrang1, ring1_write,  ring1_read, 128, ring_callback);
//my_antenna_l1_init(&hrang2, ring2_write,  ring2_read, 128, ring_callback);
	my_antenna_l1_init(&hrang1, ring1_write, ring1_read, 128, NULL);
	my_antenna_l1_init(&hrang2, ring2_write, ring2_read, 128, NULL);



			hrang1.inited = 1;
			hrang2.inited = 1;
			
			vTaskDelete(NULL);
//		}
//	}
} 
void close_ring1(void)
{
	LL_GPIO_ResetOutputPin(GPIOC, LL_GPIO_PIN_8);
}
void open_ring1(void)
{
	LL_GPIO_SetOutputPin(GPIOC, LL_GPIO_PIN_8);
}
void close_ring2(void)
{
	LL_GPIO_ResetOutputPin(GPIOC, LL_GPIO_PIN_9);
}
void open_ring2(void)
{
	LL_GPIO_SetOutputPin(GPIOC, LL_GPIO_PIN_9);
}



void app_ranging_init(void)
{
	xTaskCreate(app_rang_init_entry, "ring_init", 512, NULL, 2, NULL);
}

void ring_callback(my_antena_l1_t *hantena, uint8_t event)
{
	double ftemp = 0.0;
	uint32_t itemp1 = 0;
	uint32_t dist = 0;
	uint32_t bs;
	if (hantena == &hrang1)
	{
		if (event == 1)
		{
			sscanf(strstr(hantena->recv_line_buf, "D="), "D=%5lfm,%3d#", &ftemp, &itemp1);
			bs = itemp1;
			dist = ftemp * 1000;
			logDebug("mod1 ditance = %dmm, bs = %d", dist, bs);
		}
		if (event == 2)
		{
			sscanf(strstr(hantena->recv_line_buf, "D="), "D=%5lfm", &ftemp);
			logDebug("mod1 ditance = %dmm", dist);
		}
	}
	else if (hantena == &hrang2)
	{
		if (event == 1)
		{
			sscanf(strstr(hantena->recv_line_buf, "D="), "D=%5lfm,%3d#", &ftemp, &itemp1);
			bs = itemp1;
			dist = ftemp * 1000;
			logDebug("mod2 ditance = %dmm, bs = %d", dist, bs);
		}
		if (event == 2)
		{
			sscanf(strstr(hantena->recv_line_buf, "D="), "D=%5lfm", &ftemp);
			logDebug("mod2 ditance = %dmm", dist);
		}
	}
}

int32_t app_get_rang1_dist(void)
{
	int32_t ret = 0;
	if (hrang1.inited == 1)
	{
		my_antenna_get_dist(&hrang1, 0);
		open_ring1();
		ret = my_antenna_get_dist(&hrang1, 1000);
		close_ring1();
		logInfo("ring1 dist = %dmm", ret);
	}
	else
	{
		logInfo("ring1 Not initialized!");
	}
	return ret;
}

SHELL_EXPORT_CMD(SHELL_CMD_ENABLE_UNCHECKED | SHELL_CMD_DISABLE_RETURN, get_rang1, app_get_rang1_dist, get rang1 distence);

int32_t app_get_rang2_dist(void)
{
	int32_t ret = 0;
	if (hrang2.inited == 1)
	{
		my_antenna_get_dist(&hrang2, 0);
		open_ring2();
		ret = my_antenna_get_dist(&hrang2, 1000);
		logInfo("ring2 dist = %dmm", ret);
		close_ring2();
	}
	else
	{
		logInfo("rang2 Not initialized!");
	}
	return ret;
}

SHELL_EXPORT_CMD(SHELL_CMD_ENABLE_UNCHECKED | SHELL_CMD_DISABLE_RETURN, get_rang2, app_get_rang2_dist, get rang2 distence);

void UART4_IRQHandler(void)
{
	uint8_t ch = 0;
	if (LL_USART_IsActiveFlag_RXNE(UART4) != 0 && LL_USART_IsEnabledIT_RXNE(UART4) != 0)
	{
		ch = LL_USART_ReceiveData8(UART4);
		ringbuff_write(&ranging1_rx, &ch, 1);
		LL_USART_ClearFlag_RXNE(UART4);
		my_antenna_l1_rx_notice(&hrang1);
	}
}

void UART5_IRQHandler(void)
{
	uint8_t ch = 0;
	if (LL_USART_IsActiveFlag_RXNE(UART5) != 0 && LL_USART_IsEnabledIT_RXNE(UART5) != 0)
	{
		ch = LL_USART_ReceiveData8(UART5);
		ringbuff_write(&ranging2_rx, &ch, 1);
		LL_USART_ClearFlag_RXNE(UART5);
		my_antenna_l1_rx_notice(&hrang2);
	}
}

uint8_t weight_positon[6] = {0, 0, 0, 0, 0, 0};
void weight_detection(void)
{
	int32_t dist1 = 0;
	int32_t dist2 = 0;
	uint8_t state1 = 0;
	uint8_t state2 = 0;
	
	uint8_t rang1_index = 0; 
	uint8_t rang2_index = 0;
	vTaskDelay(300);
	dist1 = my_antenna_get_dist(&hrang1, 10);
	dist2 = my_antenna_get_dist(&hrang2, 10);
	dist1 = my_antenna_get_dist(&hrang1, 10);
	dist2 = my_antenna_get_dist(&hrang2, 10);
	dist1 = my_antenna_get_dist(&hrang1, 10);
	dist2 = my_antenna_get_dist(&hrang2, 10);
	rang1_index = 0;
	rang2_index = 0;
	
	step_motor_move_dist(&hstep_motor1, 1.5, 1000, 1000, 1000, 1);
	while(!(xSemaphoreTake(hstep_motor1.busy, 0)))
	{
		dist1 = my_antenna_get_dist(&hrang1, 10);
		dist2 = my_antenna_get_dist(&hrang2, 10);
		if(dist1 > 0)
		{
			rang1_buff[rang1_index] = dist1;
			rang1_index++;
		}
		
		if(dist2 > 0)
		{
			rang2_buff[rang2_index] = dist2;
			rang2_index++;
		}
	}
	xSemaphoreGive(hstep_motor1.busy);
	step_motor_move_dist(&hstep_motor1, 3, 1000, 1000, 1000, 0);
	
	while(!(xSemaphoreTake(hstep_motor1.busy, 0)))
	{
		dist1 = my_antenna_get_dist(&hrang1, 10);
		dist2 = my_antenna_get_dist(&hrang2, 10);
		if(dist1 > 0)
		{
			rang1_buff[rang1_index] = dist1;
			rang1_index++;
		}
		
		if(dist2 > 0)
		{
			rang2_buff[rang2_index] = dist2;
			rang2_index++;
		}
	}
	
	xSemaphoreGive(hstep_motor1.busy);
	step_motor_move_dist(&hstep_motor1, 1.5, 1000, 1000, 1000, 1);
	
	while(!(xSemaphoreTake(hstep_motor1.busy, 0)))
	{
		dist1 = my_antenna_get_dist(&hrang1, 10);
		dist2 = my_antenna_get_dist(&hrang2, 10);
		if(dist1 > 0)
		{
			rang1_buff[rang1_index] = dist1;
			rang1_index++;
		}
		
		if(dist2 > 0)
		{
			rang2_buff[rang2_index] = dist2;
			rang2_index++;
		}
	}
	xSemaphoreGive(hstep_motor1.busy);
	
	logInfo("buff1:");
	
	for(uint32_t i = 0; i < 255; i++)
	{
		if(i % 8 == 0)
		{
			logPrint("\r\n");
		}
		logPrint("%04d\t",rang1_buff[i]);

	}
	
	logInfo("\r\nbuff2:");
	
	for(uint32_t i = 0; i < 255; i++)
	{
		if(i % 8 == 0)
		{
			logPrint("\r\n");
		}
		logPrint("%04d\t",rang2_buff[i]);
	}
	//logHexDump(LOG_ALL_OBJ, rang2_buff, 256);
	switch (hpos_car.current_pos)
	{

	case 1:
	{
		
		state1 = 0;
		state2 = 0;
		for(uint8_t i = 0; i < rang1_index; i++)
		{						
			if(rang1_buff[i] < 900)
			{
				state1++;
			}else
			{
				state2++;
			}
		}
		if (state1 > state2 || state1 > 0)
		{
			weight_positon[0] = 1;
			set_weight_grid(1, 3);		
		}
		else
		{
			weight_positon[0] = 2;
			set_weight_grid(2, 3);
		}
	}
	break;
	
	case 2:
	{
		state1 = 0;
		state2 = 0;
		for(uint8_t i = 0; i < rang1_index; i++)
		{						
			if(rang1_buff[i] < 300)
			{
				state1++;
			}else
			{
				state2++;
			}
		}
		
		
		if (state1 > state2 ||  state1 > 0)  //外圈有 
		{
			weight_positon[1] = 1;
			set_weight_grid(2, 1);
		}
		else
		{
			weight_positon[1] = 2;
			set_weight_grid(3, 2);
		}

		
		state1 = 0;
		state2 = 0;
		for(uint8_t i = 0; i < rang2_index; i++)
		{						
			if(rang2_buff[i] < 300)
			{
				state1++;
			}else
			{
				state2++;
			}
		}
		
		if (state1 > state2 ||  state1 > 0)
		{
			weight_positon[5] = 1;
			set_weight_grid(2, 5);
		}
		else
		{
			weight_positon[5] = 2;
			set_weight_grid(3, 4);
		}
	}
	break;
	
	case 3:
	{
		
		state1 = 0;
		state2 = 0;
		for(uint8_t i = 0; i < rang1_index; i++)
		{						
			if(rang1_buff[i] < 600)
			{
				state1++;
			}else
			{
				state2++;
			}
		}
		
		//if (app_get_rang1_dist() < 600)
		if (state1 > state2 ||  state1 > 0)
		{
			weight_positon[1] = 2;
			set_weight_grid(3, 2);
		}
		else
		{
			weight_positon[1] = 1;
			set_weight_grid(2, 1);
		}
		
		
		
		state1 = 0;
		state2 = 0;
		for(uint8_t i = 0; i < rang2_index; i++)
		{						
			if(rang2_buff[i] < 600)
			{
				state1++;
			}else
			{
				state2++;
			}
		}
		
		//if (app_get_rang2_dist() < 600)
		if (state1 > state2 ||  state1 > 0)
		{
			weight_positon[5] = 2;
			set_weight_grid(3, 4);
		}
		else
		{
			weight_positon[5] = 1;
			set_weight_grid(2, 5);
		}
	}
	break;
	case 5:
	{
		state1 = 0;
		state2 = 0;
		for(uint8_t i = 0; i < rang1_index; i++)
		{						
			if(rang1_buff[i] < 600)
			{
				state1++;
			}else
			{
				state2++;
			}
		}		
		if (state1 > state2 ||  state1 > 0)
		{
			weight_positon[2] = 2;
			set_weight_grid(5, 2);
		}
		else
		{
			logHexDump(LOG_ALL_OBJ, rang1_buff, 256);
			weight_positon[2] = 1;
			set_weight_grid(6, 1);
		}

		state1 = 0;
		state2 = 0;
		
		
		for(uint8_t i = 0; i < rang2_index; i++)
		{						
			if(rang2_buff[i] < 600)
			{
				state1++;
			}else
			{
				state2++;
			}
		}
		
		//if (app_get_rang2_dist() < 600)
		if(state1 > state2 ||  state1 > 0)
		{
			weight_positon[4] = 2;
			set_weight_grid(5, 4);
		}
		else
		{
			weight_positon[4] = 1;
			set_weight_grid(6, 5);
		}
	}
	break;
	case 6:
	{
		state1 = 0;
		state2 = 0;
		for(uint8_t i = 0; i < rang1_index; i++)
		{						
			if(rang1_buff[i] < 300)
			{
				state1++;
			}else
			{
				state2++;
			}
		}
		
		//if (app_get_rang1_dist() < 300)
		if(state1 > state2 ||  state1 > 0)
		{
			weight_positon[2] = 1;
			set_weight_grid(6, 1);
		}
		else
		{
			weight_positon[2] = 2;
			set_weight_grid(5, 2);
		}

		state1 = 0;
		state2 = 0;
		for(uint8_t i = 0; i < rang2_index; i++)
		{						
			if(rang2_buff[i] < 300)
			{
				state1++;
			}else
			{
				state2++;
			}
		}
		
		//if (app_get_rang2_dist() < 300)
		
		if(state1 > state2 ||  state1 > 0)
		{
			weight_positon[4] = 1;
			set_weight_grid(6, 5);
		}
		else
		{
			weight_positon[4] = 2;
			set_weight_grid(5, 4);
		}
	}
	break;
	case 7:
	{
		state1 = 0;
		state2 = 0;
		for(uint8_t i = 0; i < rang2_index; i++)
		{						
			if(rang2_buff[i] < 900)
			{
				state1++;
			}else
			{
				state2++;
			}
		}
		
//		state1 = 0;
//		state2 = 0;
		if (state1 > state2 ||  state1 > 0)
		{
			weight_positon[3] = 1;
			set_weight_grid(6, 3);
		}
		else
		{
			weight_positon[3] = 2;
			set_weight_grid(5, 3);
		}
				state1 = 0;
				state2 = 0;
	}
	break;
	}
}
SHELL_EXPORT_CMD(SHELL_CMD_PERMISSION(0) | SHELL_CMD_TYPE(SHELL_TYPE_CMD_FUNC), weight_detect, weight_detection, weight detection);

void view_weight_pos(void)
{
	logInfo("--------------------");
	logInfo(" index |  positon  |");					//            		car    	slide    	car    	slide
	logInfo("   0   |     %d    |", weight_positon[0]); // 0对应：pos	1:	 1				0		 2:  2        0
	logInfo("   1   |     %d    |", weight_positon[1]); // 0对应：pos	1:	 2			 -2		 2:  3        -1
	logInfo("   2   |     %d    |", weight_positon[2]); // 0对应：pos	1:	 5			 -2		 2:  4        -1
	logInfo("   3   |     %d    |", weight_positon[3]); // 0对应：pos	1:	 6			  0		 2:  5        0
	logInfo("   4   |     %d    |", weight_positon[4]); // 0对应：pos	1:	 5			  2		 2:  4        1
	logInfo("   5   |     %d    |", weight_positon[5]); // 0对应：pos	1:	 2			  2		 2:  3        1
	return;
}

SHELL_EXPORT_CMD(SHELL_CMD_PERMISSION(0) | SHELL_CMD_TYPE(SHELL_TYPE_CMD_FUNC), view_weight_pos, view_weight_pos, view weight);


uint8_t weight_grid[8][5] = {						//0则没有 1则有
{	 0xff, 0xff, 0xff, 0xff, 0xff   },		//为了配合car_current添加的一行起始位置
{	 0xff, 0xff, 0x00, 0xff, 0xff 	},		
{	 0x00, 0xff, 0x00, 0xff, 0x00   },		
{	 0xff, 0x00, 0xff, 0x00, 0xff   },
{	 0xff, 0xff, 0xff, 0xff, 0xff   },		//为了配合car_current添加的一行中间木桩位置
{	 0xff, 0x00, 0xff, 0x00, 0xff   },
{	 0x00, 0xff, 0x00, 0xff, 0x00   },
{	 0xff, 0xff, 0x00, 0xff, 0xff   }
};


void set_weight_grid(uint8_t i, uint8_t j)
{
	j--;
	weight_grid[i][j] = 1;
}
void clear_weight_grid(uint8_t i, uint8_t j)
{
	j--;
	weight_grid[i][j] = 0;
}

//输入car pos 返回当前的左边有没有砝码

int8_t get_lift_weight(int8_t car_pos)
{
		if(car_pos == 0 || 
		 car_pos <  0 || 
		 car_pos == 4 || 
		 car_pos >  7)
	{
			logInfo("此位置不是砝码区域");
	}
	
	for(int8_t i = 0; i < 2; i++) 
	{
		if(weight_grid[car_pos][i] == 1)
		{
			return i - 2;
		}
	}
	return 0x7f;

}

int8_t get_mid_weight(int8_t car_pos)
{
	if(car_pos == 0 || 
		 car_pos <  0 || 
		 car_pos == 4 || 
		 car_pos >  7)
	{
		logInfo("此位置不是砝码区域");
	}
	if(weight_grid[car_pos][2] == 1)
	{
		return 0;
	}
	return 0x7f;
}

//输入car pos 返回当前的右边有没有砝码 包含中间
int8_t get_right_weight(int8_t car_pos)
{
	if(car_pos == 0 || 
		 car_pos <  0 || 
		 car_pos == 4 || 
		 car_pos >  7)
	{
		logInfo("此位置不是砝码区域");
	}
	
	for(uint8_t i = 3; i < 5; i++) 
	{
		if(weight_grid[car_pos][i] == 1)
		{
			return i - 2;
		}
	}
	return 0x7f;
}


