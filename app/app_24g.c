#include "app_config.h"


QueueHandle_t rx_24g_queue;

void app_24g_port_init(void)
{
  LL_USART_InitTypeDef USART_InitStruct = {0};
	rx_24g_queue = xQueueCreate(1, sizeof(uint8_t) * 8);
	
	
  LL_GPIO_InitTypeDef GPIO_InitStruct = {0};
  LL_APB1_GRP1_EnableClock(LL_APB1_GRP1_PERIPH_USART2);

  LL_AHB1_GRP1_EnableClock(LL_AHB1_GRP1_PERIPH_GPIOD);
  /**USART2 GPIO Configuration
  PD5   ------> USART2_TX
  */
  GPIO_InitStruct.Pin = LL_GPIO_PIN_5;
  GPIO_InitStruct.Mode = LL_GPIO_MODE_ALTERNATE;
  GPIO_InitStruct.Speed = LL_GPIO_SPEED_FREQ_VERY_HIGH;
  GPIO_InitStruct.OutputType = LL_GPIO_OUTPUT_OPENDRAIN;
  GPIO_InitStruct.Pull = LL_GPIO_PULL_NO;
  GPIO_InitStruct.Alternate = LL_GPIO_AF_7;
  LL_GPIO_Init(GPIOD, &GPIO_InitStruct);

  NVIC_SetPriority(USART2_IRQn, NVIC_EncodePriority(NVIC_GetPriorityGrouping(),5, 0));
  NVIC_EnableIRQ(USART2_IRQn);

  USART_InitStruct.BaudRate = 115200;
  USART_InitStruct.DataWidth = LL_USART_DATAWIDTH_8B;
  USART_InitStruct.StopBits = LL_USART_STOPBITS_1;
  USART_InitStruct.Parity = LL_USART_PARITY_NONE;
  USART_InitStruct.TransferDirection = LL_USART_DIRECTION_RX;
  USART_InitStruct.OverSampling = LL_USART_OVERSAMPLING_16;
  LL_USART_Init(USART2, &USART_InitStruct);
  LL_USART_Enable(USART2);
  LL_USART_ConfigHalfDuplexMode(USART2);
	LL_USART_Enable(USART2);
	LL_USART_EnableIT_RXNE(USART2);
}


void USART2_IRQHandler(void)
{
	uint8_t ch = 0;
	__IO uint8_t temp = 0;
	BaseType_t xHigherPriorityTaskWoken = pdFALSE;
	static uint8_t rx_24g_buff[8] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
	if (LL_USART_IsActiveFlag_RXNE(USART2) != 0 && LL_USART_IsEnabledIT_RXNE(USART2) != 0)
	{
		ch = LL_USART_ReceiveData8(USART2);
		LL_USART_ClearFlag_RXNE(USART2);

			rx_24g_buff[7] = rx_24g_buff[6];
			rx_24g_buff[6] = rx_24g_buff[5];
			rx_24g_buff[5] = rx_24g_buff[4];
			rx_24g_buff[4] = rx_24g_buff[3];
			rx_24g_buff[3] = rx_24g_buff[2];
			rx_24g_buff[2] = rx_24g_buff[1];
			rx_24g_buff[1] = rx_24g_buff[0];
			rx_24g_buff[0] = ch;
		
		
			if(rx_24g_buff[0] == 0x55 && rx_24g_buff[7] == 0XAA)
			{
				
				temp = rx_24g_buff[0]; 
				rx_24g_buff[0] = rx_24g_buff[7]; 
				rx_24g_buff[7] = temp;
			
				temp = rx_24g_buff[1]; 
				rx_24g_buff[1] = rx_24g_buff[6]; 
				rx_24g_buff[6] = temp;
			
				temp = rx_24g_buff[2]; 
				rx_24g_buff[2] = rx_24g_buff[5]; 
				rx_24g_buff[5] = temp;
				
				temp = rx_24g_buff[3]; 
				rx_24g_buff[3] = rx_24g_buff[4]; 
				rx_24g_buff[4] = temp;
		
				xQueueOverwriteFromISR(rx_24g_queue, rx_24g_buff, &xHigherPriorityTaskWoken);
				if( xHigherPriorityTaskWoken == pdTRUE )
				{
					portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
				}
			}
	}
}

extern uint8_t* weight_positon;
uint8_t result_count[6][2] = {0};
uint8_t successful_count = 0;
uint8_t modify_identify_result(void)
{
	uint8_t result[8] = {0};
	for(uint8_t i = 0; i < 20; i++)
	{
		if(xQueueReceive(rx_24g_queue, result, 150))
		{
			successful_count++;
			
			
			if(result[1] == 0)
			{
				result_count[0][0]++;
			}else
			{
				result_count[0][1]++;
			}
			
			if(result[2] == 0)
			{
				result_count[1][0]++;
			}else
			{
				result_count[1][1]++;
			}
			
			if(result[3] == 0)
			{
				result_count[2][0]++;
			}else
			{
				result_count[2][1]++;
			}
			
					if(result[4] == 0)
			{
				result_count[3][0]++;
			}else
			{
				result_count[3][1]++;
			}
			
			
			if(result[5] == 0)
			{
				result_count[4][0]++;
			}else
			{
				result_count[4][1]++;
			}
			
			if(result[6] == 0)
			{
				result_count[5][0]++;
			}else
			{
				result_count[5][1]++;
			}			
		}
		
		
	
	}
		
		if(result_count[0][0] > result_count[0][1])
		{
			result[1] = 0;
		}else
		{
			result[1] = 1;
		}
		
		
		if(result_count[1][0] > result_count[1][1])
		{
			result[2] = 0;
		}else
		{
			result[2] = 1;
		}
		
		if(result_count[2][0] > result_count[2][1])
		{
			result[3] = 0;
		}else
		{
			result[3] = 1;
		}
		
				if(result_count[3][0] > result_count[3][1])
		{
			result[4] = 0;
		}else
		{
			result[4] = 1;
		}
		
				if(result_count[4][0] > result_count[4][1])
		{
			result[5] = 0;
		}else
		{
			result[5] = 1;
		}
		
		if(result_count[5][0] > result_count[5][1])
		{
			result[6] = 0;
		}else
		{
			result[6] = 1;
		}
	if(successful_count > 1)
	{
		vTaskDelay(1000);
		logInfo("no1 = %d", result[1]);
		logInfo("no2 = %d", result[2]);
		logInfo("no3 = %d", result[3]);
		logInfo("no4 = %d", result[4]);
		logInfo("no5 = %d", result[5]);
		logInfo("no6 = %d", result[6]);
		
		if(result[1])
		{
			set_weight_grid(5, 2);
		}else
		{
			set_weight_grid(6, 1);
		}	
		
		
		if(result[2])  // 没有
		{
			set_weight_grid(2, 1);
		}else								// 有
		{
			set_weight_grid(3, 2);
		}	
		
		if(result[3])
		{
			set_weight_grid(1, 3);		
		}else
		{
			set_weight_grid(2, 3);
		}		
		
		if(result[4])
		{
			set_weight_grid(2, 5);
			
		}else
		{
			set_weight_grid(3, 4);
		}		
		
		if(result[5])
		{ 
			set_weight_grid(5, 4);
		}else
		{
			set_weight_grid(6, 5);
		}
	
		if(result[6] != 0)
		{
			set_weight_grid(6, 3);
		}else
		{
			set_weight_grid(7, 3);
		}
		return 1;
	}else 
	{
		logInfo("not result");
		return 0;
	}
}


