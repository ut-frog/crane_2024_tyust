/**
 * @file shell_port.c
 * @author Letter (NevermindZZT@gmail.com)
 * @brief 
 * @version 0.1
 * @date 2019-02-22
 * 
 * @copyright (c) 2019 Letter
 * 
 */
#include "module_config.h"
#include "shell.h"
#include "log.h"


#define LT_SHELL_RX_RINGBUFF_LENGTH			(32)
#define LT_SHELL_BUFF_LENGTH						(128)

Shell shell;
char shell_buff[LT_SHELL_BUFF_LENGTH] = {0};
uint8_t shell_rx_buff[LT_SHELL_RX_RINGBUFF_LENGTH] = {0};
SemaphoreHandle_t shell_tx_mutex;
ringbuff_t shell_rx_fifo = {0};
void shell_uart_write(char* buffer, short len)
{
	if( shell_tx_mutex != NULL )
		xSemaphoreTake(shell_tx_mutex, portMAX_DELAY);
	else
		while(1);//互斥锁未初始化
	for(short i = 0; i < len; i++)
	{
	while(LL_USART_IsActiveFlag_TC(USART1) != 1)
	{
	
	};	//等待发送完成
		LL_USART_TransmitData8(USART1,(uint8_t)(buffer[i] & ((uint8_t)0xff)));
	}
	xSemaphoreGive(shell_tx_mutex);
}

void log_write(char* buffer, short len)
{
	//shellWriteEndLine(&shell, buffer, len);
	shell_uart_write(buffer, len);
}

Log uartLog = {
    .write = log_write,
    .active = 1,
    .level = LOG_DEBUG
};



/**
 * @brief 用户shell写
 * 
 * @param data 数据
 */
void shell_write(char data)
{
    shell_uart_write(&data , 1);
}


/**
 * @brief 用户shell读
 * 
 * @param data 数据
 * @return char 状态
 */
signed char shell_read(char *data)
{
    if(ringbuff_read(&shell_rx_fifo, (uint8_t*)data, 1))
			return 0;
		else
			return -1;
    
}

void serial_init(void);

/**
 * @brief 用户shell初始化
 * 
 */
void letter_shell_init(void)
{
		shell_tx_mutex = xSemaphoreCreateMutex();		
		ringbuff_init(&shell_rx_fifo, shell_rx_buff, LT_SHELL_RX_RINGBUFF_LENGTH);
		serial_init();
    shell.write = shell_write;
    shell.read = shell_read;
    shellInit(&shell, shell_buff, LT_SHELL_BUFF_LENGTH);
		logRegister(&uartLog, NULL);
		xTaskCreate(shellTask, "letter_shell",512, &shell, 2, NULL);
}



void serial_init(void)
{
LL_USART_InitTypeDef USART_InitStruct = {0};
  LL_GPIO_InitTypeDef GPIO_InitStruct = {0};
	
  LL_APB2_GRP1_EnableClock(LL_APB2_GRP1_PERIPH_USART1);
  LL_AHB1_GRP1_EnableClock(LL_AHB1_GRP1_PERIPH_GPIOA);

  GPIO_InitStruct.Pin = LL_GPIO_PIN_9|LL_GPIO_PIN_10;
  GPIO_InitStruct.Mode = LL_GPIO_MODE_ALTERNATE;
  GPIO_InitStruct.Speed = LL_GPIO_SPEED_FREQ_VERY_HIGH;
  GPIO_InitStruct.OutputType = LL_GPIO_OUTPUT_PUSHPULL;
  GPIO_InitStruct.Pull = LL_GPIO_PULL_NO;
  GPIO_InitStruct.Alternate = LL_GPIO_AF_7;
  LL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  NVIC_SetPriority(USART1_IRQn, NVIC_EncodePriority(NVIC_GetPriorityGrouping(),5, 0));
  NVIC_EnableIRQ(USART1_IRQn);

  USART_InitStruct.BaudRate = 115200;
  USART_InitStruct.DataWidth = LL_USART_DATAWIDTH_8B;	
  USART_InitStruct.StopBits = LL_USART_STOPBITS_1;
  USART_InitStruct.Parity = LL_USART_PARITY_NONE;
  USART_InitStruct.TransferDirection = LL_USART_DIRECTION_TX_RX;
  USART_InitStruct.HardwareFlowControl = LL_USART_HWCONTROL_NONE;
  USART_InitStruct.OverSampling = LL_USART_OVERSAMPLING_16;
  LL_USART_Init(USART1, &USART_InitStruct);
  LL_USART_ConfigAsyncMode(USART1);
  LL_USART_Enable(USART1);
	
	LL_USART_EnableIT_RXNE(USART1);
}

void USART1_IRQHandler(void)
{
	uint8_t ch = 0;
	if(LL_USART_IsActiveFlag_RXNE(USART1) != 0 && LL_USART_IsEnabledIT_RXNE(USART1) != 0)
	{
		ch = LL_USART_ReceiveData8(USART1);
		ringbuff_write(&shell_rx_fifo, &ch, 1);
	}
}


