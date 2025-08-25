#include "module_config.h"

#define ADC_CHANNEL_NUMBER				8
#define ADC_SINGLE_CHANELL_NUMBER	64
#define ADC_COLLECT_TICK					20 	

//平移的磁铁阈值为3000-3200



void grayscale_port_init(void);
uint16_t adc_dma_buff[ADC_CHANNEL_NUMBER * ADC_SINGLE_CHANELL_NUMBER];
QueueHandle_t adc_value_queue[ADC_CHANNEL_NUMBER];

SemaphoreHandle_t adc_conversion_cpld ;

void grayscale_entry(void* para);
void grayscale_init(void)
{
	uint8_t i = 0;
	grayscale_port_init();
	adc_conversion_cpld = xSemaphoreCreateBinary();
	if(!adc_conversion_cpld)
	{
		logError("adc cpld binary semaphore create failed!");
	}
	for(i = 0; i < ADC_CHANNEL_NUMBER; i++)
	{
		adc_value_queue[i] = xQueueCreate(1, 4);
		if(!adc_value_queue[i])
		{
			logError("adc value queue %d create failed!", i);
			break;
		}
	}

	if (adc_conversion_cpld != NULL && i == 8)
	{
			xTaskCreate(grayscale_entry, "gray_task", 256, NULL, 2, NULL);
	}else
	{
			logError("grayscale init failed!");
	}

}


void grayscale_entry(void* para)
{
	uint32_t adc_value_temp[ADC_CHANNEL_NUMBER] = {0};
	
	logInfo("grayscale init successful!");
	LL_DMA_SetDataLength(DMA2,LL_DMA_STREAM_0, ADC_CHANNEL_NUMBER * ADC_SINGLE_CHANELL_NUMBER);
	//设置数据长度
	LL_DMA_SetPeriphAddress(DMA2,LL_DMA_STREAM_0,LL_ADC_DMA_GetRegAddr(ADC1, LL_ADC_DMA_REG_REGULAR_DATA));
	//设置外设地址
	LL_DMA_SetMemoryAddress(DMA2,LL_DMA_STREAM_0,(uint32_t)&adc_dma_buff);
	//设置存储器地址
	LL_DMA_EnableStream(DMA2,LL_DMA_STREAM_0);
	//使能流0	
	LL_DMA_ClearFlag_TC0(DMA2);
	//清除DMA传输完成标志位
	LL_DMA_EnableIT_TC(DMA2, LL_DMA_STREAM_0);	
	//使能DMA传输完成终端	
	LL_ADC_REG_SetContinuousMode(ADC1, LL_ADC_REG_CONV_CONTINUOUS);
	LL_ADC_REG_SetDMATransfer(ADC1,LL_ADC_REG_DMA_TRANSFER_UNLIMITED);	
	LL_ADC_Enable(ADC1);		
	LL_ADC_REG_StartConversionSWStart(ADC1);
	while(1)
	{
		xSemaphoreTake(adc_conversion_cpld, portMAX_DELAY);
		for(uint8_t i = 0; i < ADC_CHANNEL_NUMBER; i++)
		{
			for(uint32_t j = 0; j < ADC_SINGLE_CHANELL_NUMBER; j++)
			{
				adc_value_temp[i] += adc_dma_buff[i + j * ADC_CHANNEL_NUMBER];
			}
			adc_value_temp[i] /= ADC_SINGLE_CHANELL_NUMBER;
			xQueueOverwrite(adc_value_queue[i], &adc_value_temp[i]);
		}
		
		vTaskDelay(ADC_COLLECT_TICK);
		LL_DMA_DisableStream(DMA2, LL_DMA_STREAM_0);
			
			
		while(LL_DMA_IsEnabledStream(DMA2, LL_DMA_STREAM_0));
		LL_DMA_SetDataLength(DMA2,LL_DMA_STREAM_0, ADC_CHANNEL_NUMBER * ADC_SINGLE_CHANELL_NUMBER);
		LL_DMA_EnableStream(DMA2,LL_DMA_STREAM_0);
		LL_ADC_Enable(ADC1);		
		LL_ADC_REG_StartConversionSWStart(ADC1);

		
		//重启一个ad转换
	}
}


uint16_t get_gray_value(uint8_t ch)
{
	uint32_t temp = 0;
	if(ch >= ADC_CHANNEL_NUMBER)
	{
		logError("not have channel %d", ch);
		return 0;
	}
	
	if(xQueueReceive(adc_value_queue[ch], &temp, portMAX_DELAY) == pdTRUE)
	{
		logInfo("grayscale ch%d value = %d", ch);
	}else{
		logError("get grayscale channel %d timeout!", ch);
	}
	return temp;
}

SHELL_EXPORT_CMD(SHELL_CMD_PERMISSION(0)|SHELL_CMD_TYPE(SHELL_TYPE_CMD_FUNC), get_grayscale, get_gray_value, get grayscale value in para = uint8_t ch);



void grayscale_port_init(void)
{
	LL_ADC_InitTypeDef ADC_InitStruct = {0};
  LL_ADC_REG_InitTypeDef ADC_REG_InitStruct = {0};
  LL_ADC_CommonInitTypeDef ADC_CommonInitStruct = {0};

  LL_GPIO_InitTypeDef GPIO_InitStruct = {0};
	
  LL_AHB1_GRP1_EnableClock(LL_AHB1_GRP1_PERIPH_DMA2);

  NVIC_SetPriority(DMA2_Stream0_IRQn, NVIC_EncodePriority(NVIC_GetPriorityGrouping(),5, 0));
  NVIC_EnableIRQ(DMA2_Stream0_IRQn);

  /* Peripheral clock enable */
  LL_APB2_GRP1_EnableClock(LL_APB2_GRP1_PERIPH_ADC1);

  LL_AHB1_GRP1_EnableClock(LL_AHB1_GRP1_PERIPH_GPIOA);
  LL_AHB1_GRP1_EnableClock(LL_AHB1_GRP1_PERIPH_GPIOB);
  /**ADC1 GPIO Configuration
  PA1   ------> ADC1_IN1
  PA2   ------> ADC1_IN2
  PA3   ------> ADC1_IN3
  PA4   ------> ADC1_IN4
  PA5   ------> ADC1_IN5
  PA6   ------> ADC1_IN6
  PA7   ------> ADC1_IN7
  PB0   ------> ADC1_IN8
  */
  GPIO_InitStruct.Pin = LL_GPIO_PIN_1|LL_GPIO_PIN_2|LL_GPIO_PIN_3|LL_GPIO_PIN_4
                          |LL_GPIO_PIN_5|LL_GPIO_PIN_6|LL_GPIO_PIN_7;
  GPIO_InitStruct.Mode = LL_GPIO_MODE_ANALOG;
  GPIO_InitStruct.Pull = LL_GPIO_PULL_NO;
  LL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  GPIO_InitStruct.Pin = LL_GPIO_PIN_0;
  GPIO_InitStruct.Mode = LL_GPIO_MODE_ANALOG;
  GPIO_InitStruct.Pull = LL_GPIO_PULL_NO;
  LL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* ADC1 Init */
  LL_DMA_SetChannelSelection(DMA2, LL_DMA_STREAM_0, LL_DMA_CHANNEL_0);

  LL_DMA_SetDataTransferDirection(DMA2, LL_DMA_STREAM_0, LL_DMA_DIRECTION_PERIPH_TO_MEMORY);

  LL_DMA_SetStreamPriorityLevel(DMA2, LL_DMA_STREAM_0, LL_DMA_PRIORITY_VERYHIGH);

  LL_DMA_SetMode(DMA2, LL_DMA_STREAM_0, LL_DMA_MODE_CIRCULAR);

  LL_DMA_SetPeriphIncMode(DMA2, LL_DMA_STREAM_0, LL_DMA_PERIPH_NOINCREMENT);

  LL_DMA_SetMemoryIncMode(DMA2, LL_DMA_STREAM_0, LL_DMA_MEMORY_INCREMENT);

  LL_DMA_SetPeriphSize(DMA2, LL_DMA_STREAM_0, LL_DMA_PDATAALIGN_HALFWORD);

  LL_DMA_SetMemorySize(DMA2, LL_DMA_STREAM_0, LL_DMA_MDATAALIGN_HALFWORD);

  LL_DMA_DisableFifoMode(DMA2, LL_DMA_STREAM_0);

  /* USER CODE BEGIN ADC1_Init 1 */

  /* USER CODE END ADC1_Init 1 */

  /** Common config
  */
  ADC_InitStruct.Resolution = LL_ADC_RESOLUTION_12B;
  ADC_InitStruct.DataAlignment = LL_ADC_DATA_ALIGN_RIGHT;
  ADC_InitStruct.SequencersScanMode = LL_ADC_SEQ_SCAN_ENABLE;
  LL_ADC_Init(ADC1, &ADC_InitStruct);
  ADC_REG_InitStruct.TriggerSource = LL_ADC_REG_TRIG_SOFTWARE;
  ADC_REG_InitStruct.SequencerLength = LL_ADC_REG_SEQ_SCAN_ENABLE_8RANKS;
  ADC_REG_InitStruct.SequencerDiscont = LL_ADC_REG_SEQ_DISCONT_DISABLE;
	ADC_REG_InitStruct.ContinuousMode = LL_ADC_REG_CONV_SINGLE;
  ADC_REG_InitStruct.DMATransfer = LL_ADC_REG_DMA_TRANSFER_UNLIMITED;
  LL_ADC_REG_Init(ADC1, &ADC_REG_InitStruct);
  LL_ADC_REG_SetFlagEndOfConversion(ADC1, LL_ADC_REG_FLAG_EOC_SEQUENCE_CONV);
  ADC_CommonInitStruct.CommonClock = LL_ADC_CLOCK_SYNC_PCLK_DIV4;
  ADC_CommonInitStruct.Multimode = LL_ADC_MULTI_INDEPENDENT;
  LL_ADC_CommonInit(__LL_ADC_COMMON_INSTANCE(ADC1), &ADC_CommonInitStruct);

  /** Configure Regular Channel
  */
  LL_ADC_REG_SetSequencerRanks(ADC1, LL_ADC_REG_RANK_1, LL_ADC_CHANNEL_1);
  LL_ADC_SetChannelSamplingTime(ADC1, LL_ADC_CHANNEL_1, LL_ADC_SAMPLINGTIME_480CYCLES);

  /** Configure Regular Channel
  */
  LL_ADC_REG_SetSequencerRanks(ADC1, LL_ADC_REG_RANK_2, LL_ADC_CHANNEL_2);
  LL_ADC_SetChannelSamplingTime(ADC1, LL_ADC_CHANNEL_2, LL_ADC_SAMPLINGTIME_480CYCLES);

  /** Configure Regular Channel
  */
  LL_ADC_REG_SetSequencerRanks(ADC1, LL_ADC_REG_RANK_3, LL_ADC_CHANNEL_3);
  LL_ADC_SetChannelSamplingTime(ADC1, LL_ADC_CHANNEL_3, LL_ADC_SAMPLINGTIME_480CYCLES);

  /** Configure Regular Channel
  */
  LL_ADC_REG_SetSequencerRanks(ADC1, LL_ADC_REG_RANK_4, LL_ADC_CHANNEL_4);
  LL_ADC_SetChannelSamplingTime(ADC1, LL_ADC_CHANNEL_4, LL_ADC_SAMPLINGTIME_480CYCLES);

  /** Configure Regular Channel
  */
  LL_ADC_REG_SetSequencerRanks(ADC1, LL_ADC_REG_RANK_5, LL_ADC_CHANNEL_5);
  LL_ADC_SetChannelSamplingTime(ADC1, LL_ADC_CHANNEL_5, LL_ADC_SAMPLINGTIME_480CYCLES);

  /** Configure Regular Channel
  */
  LL_ADC_REG_SetSequencerRanks(ADC1, LL_ADC_REG_RANK_6, LL_ADC_CHANNEL_6);
  LL_ADC_SetChannelSamplingTime(ADC1, LL_ADC_CHANNEL_6, LL_ADC_SAMPLINGTIME_480CYCLES);

  /** Configure Regular Channel
  */
  LL_ADC_REG_SetSequencerRanks(ADC1, LL_ADC_REG_RANK_7, LL_ADC_CHANNEL_7);
  LL_ADC_SetChannelSamplingTime(ADC1, LL_ADC_CHANNEL_7, LL_ADC_SAMPLINGTIME_480CYCLES);

  /** Configure Regular Channel
  */
  LL_ADC_REG_SetSequencerRanks(ADC1, LL_ADC_REG_RANK_8, LL_ADC_CHANNEL_8);
  LL_ADC_SetChannelSamplingTime(ADC1, LL_ADC_CHANNEL_8, LL_ADC_SAMPLINGTIME_480CYCLES);
}


void DMA2_Stream0_IRQHandler(void)
{
	BaseType_t higher_priority_task_woken = pdFALSE;
	if(LL_DMA_IsActiveFlag_TC0(DMA2))
	{	
		LL_ADC_Disable(ADC1);
		xSemaphoreGiveFromISR(adc_conversion_cpld, &higher_priority_task_woken);
		portYIELD_FROM_ISR(higher_priority_task_woken);
	}
	LL_DMA_ClearFlag_TC0(DMA2);
}

