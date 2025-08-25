#ifndef __MY_ANTENNA_L1_H__
#define __MY_ANTENNA_L1_H__
#include "bsp_config.h"

//typedef enum __MY_ANTENA_EVENT__
//{	
//	ANT_GET_OFFSET,		
//	ANT_SET_OFFSET,		
//	
//	ANT_GET_RANGE,
//	ANT_SET_RANGE,
//	
//	ANT_GET_BUTE,
//	ANT_SET_BUTE,
//	
//	ANT_GET_DATATYPE,
//	ANT_SET_DATATYPE,
//	
//	ANT_GET_ADDR,
//	ANT_SET_ADDR,
//	
//	ANT_GET_FREQUENCY,
//	ANT_SET_FREQUENCY,
//	
//	ANT_GET_AUTMEAS,
//	ANT_SET_AUTMEAS,
//	
//	ANT_GET_SM,
//	ANT_SET_ACM,
//	ANT_SET_FACM,
//	ANT_SET_HALT,
//	ANT_SET_LD,
//	ANT_GET_PON_MSGOUT,
//	ANT_SET_PON_VERSION,
//	ANT_GET_PON_LD,
//	ANT_SET_PON_LD,
//	
//	EVENT_MAX_NUM
//}my_antena_event;

//const char protocal_msg[EVENT_MAX_NUM] = 
//{
//	[ANT_GET_OFFSET] 		= "iGET:1",
//	[ANT_SET_OFFSET] 		= "iSET:1,%d",
//	
//	[ANT_GET_RANGE] 		= "iGET:2",
//	[ANT_SET_RANGE]			= "iSET:2,%d",

//	[ANT_GET_BUTE]			= "iGET:3",
//	[ANT_SET_BUTE]			= "iSET:3,%d",
//	
//	[ANT_GET_DATATYPE]	= "iGET:4",
//	[ANT_SET_DATATYPE]	= "iSET:4,%d",
//	
//	[ANT_GET_ADDR]=			= "",
//	[ANT_SET_ADDR]=
//	
//	[ANT_GET_FREQUENCY]= ,
//	[ANT_SET_FREQUENCY]=,
//	
//	[ANT_GET_AUTMEAS]=,
//	[ANT_SET_AUTMEAS]=,
//	
//	[ANT_GET_SM]=,
//	[ANT_SET_ACM]=
//	[ANT_SET_FACM]=
//	[ANT_SET_HALT]=
//	[ANT_SET_LD]=
//	[ANT_GET_PON_MSGOUT]=
//	[ANT_SET_PON_VERSION]=
//	[ANT_GET_PON_LD]=
//	[ANT_SET_PON_LD]=
//}

#define MY_ANTENA_STATUS_FACM			(2)
#define MY_ANTENA_STATUS_ACM			(1)
#define MY_ANTENA_STATUS_NORMAL		(0)


#define MY_ANTENA_RESP_OK					(0)
#define MY_ANTENA_RESP_TIMEOUT		(-1)
#define MY_ANTENA_RESP_FULL				(-2)
#define MY_ANTENA_RESP_ERROR			(-3)
#define MY_ANTENA_RESP_BUSY			  (-4)

#define MY_ANTENA_CB_ACM_EVENT		(1)
#define MY_ANTENA_CB_FACM_EVENT		(2)


typedef struct __MY_ANTENA_L1_TAG__		my_antena_l1_t;
typedef struct __MY_ANT_RESP_TAG__		my_ant_resp_t;

struct __MY_ANTENA_L1_TAG__
{
	void (*write)(const char* dat, uint32_t num);	//写数据接口
	uint32_t (*read)(char*, uint32_t len);				//读数据
	uint8_t inited;																//是否初始化标志位
	my_ant_resp_t* resp;
	QueueHandle_t dis_mq;
	char *recv_line_buf;													//当前接收行数据
	uint32_t recv_line_len;												//当前接收行的数据长度
	uint32_t recv_max_len;												//接收的最大长度
	SemaphoreHandle_t lock;												//锁
	SemaphoreHandle_t resp_notice;								//响应同步
	SemaphoreHandle_t rx_notice;									//数据接收的计数信号量
	void (*callback)(my_antena_l1_t* hantena, uint8_t event);
	TaskHandle_t parser_thread;										//解析线程
	
};


typedef struct __MY_ANT_RESP_TAG__
{
	int resp_status;					//响应状态
	char* buf;								//接收buff	
	uint32_t buff_size;				//最大长度
	uint32_t buf_len;					//已经接收的长度
	
	char* cmd;								//当前命令
	uint32_t cmd_size;
	uint32_t cmd_len;

	uint32_t line_count;			//已经接收的几行
	void* user;
}my_ant_resp_t;



int my_antenna_l1_init(
		my_antena_l1_t* h_antenna,											
		void (*write)(const char* data, uint32_t len),	
		uint32_t (*read)(char*, uint32_t len),													
		uint32_t recv_max_len, 
		void (*cb)(my_antena_l1_t* hantena, uint8_t event)
);
void my_antenna_l1_rx_notice(my_antena_l1_t* h_antenna);
my_ant_resp_t* my_antenna_l1_create_resp(uint32_t resp_max_len,
																				 uint32_t cmd_max_len);
void my_antenna_l1_delete_reap(my_ant_resp_t* resp);
int my_antenna_l1_cmd(my_antena_l1_t* h_antenna, my_ant_resp_t* resp, const char* cmd, TickType_t timeout);	
int32_t my_antenna_get_dist(my_antena_l1_t* h_antenna, TickType_t timeout);
		
#endif

