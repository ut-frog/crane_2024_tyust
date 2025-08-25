#include "module_config.h"
void my_antenna_l1_parser(my_antena_l1_t* h_antenna);
int my_antenna_l1_init(
		my_antena_l1_t* h_antenna,
		void (*write)(const char* data, uint32_t len),
		uint32_t (*read)(char*, uint32_t len),
		uint32_t recv_max_len,
		void (*cb)(my_antena_l1_t* hantena, uint8_t event)
)
{
	#define MY_ANT_THREAD_NAME		"ant_parser"

	static uint32_t my_ant_num = 0;		//保存当前创建了几个对象
	char name[configMAX_TASK_NAME_LEN];

	h_antenna->inited = 0;
	h_antenna->write = write;				
	h_antenna->read = read;
	h_antenna->callback = cb;
	if(!write || !read)
	{
		logDebug("interface null!");
		goto _exit;
	}
	if(recv_max_len <= 0)
	{
		logDebug("max len cannot be 0!");
		goto _exit;
	}

	h_antenna->recv_max_len = recv_max_len;
	h_antenna->recv_line_buf = (char*)pvPortMalloc(recv_max_len);
	if(!h_antenna->recv_line_buf)
	{
		logDebug("recv_line_buf create failed!");
		goto _exit;
	}

	h_antenna->lock = xSemaphoreCreateMutex();
	if(!h_antenna->lock)
	{
		logDebug("lock malloc failed!");
		goto _exit;
	}
	h_antenna->resp_notice = xSemaphoreCreateBinary();
	if(!h_antenna->resp_notice)
	{
		logDebug("resp_notice create failed!");
		goto _exit;
	}
	h_antenna->rx_notice = xSemaphoreCreateCounting(32, 0);		//这里这个值和环形缓冲区中的数值保持一致
	if(!h_antenna->rx_notice)
	{
		logDebug("rx_notice create failed!");
		goto _exit;
	}
	h_antenna->dis_mq = xQueueCreate(1, 4);
	

	h_antenna->recv_line_len = 0;

	sprintf(name, MY_ANT_THREAD_NAME"%d", my_ant_num);
	h_antenna->inited = 1;
	xTaskCreate(
				(void (*)(void *parameter))my_antenna_l1_parser, 
				name, 
				256,
				h_antenna, 
				2, 
				&(h_antenna->parser_thread)
				);
	if(!h_antenna->parser_thread)
	{
		logDebug("parser_thread create failed!");
	}
	my_ant_num++;
	return 0;
	_exit:

	if(h_antenna->lock)
	{
		vPortFree(h_antenna->lock);
	}
	if(h_antenna->resp_notice)
	{
		vPortFree(h_antenna->resp_notice);
	}
	if(h_antenna->rx_notice)
	{
		vPortFree(h_antenna->rx_notice);
	}
	if(h_antenna->recv_line_buf)
	{
		vPortFree(h_antenna->recv_line_buf);
	}
	if(h_antenna->parser_thread)
	{
		vPortFree(h_antenna->parser_thread);
	}
	return -1;
}

void my_antenna_l1_rx_notice(my_antena_l1_t* h_antenna)
{
	BaseType_t higher_priority_task_woken = pdFALSE;
	xSemaphoreGiveFromISR(h_antenna->rx_notice, &higher_priority_task_woken);
	portYIELD_FROM_ISR(higher_priority_task_woken);
}

void my_antenna_l1_getchar(my_antena_l1_t* h_antenna, char* ch)	//读取一个字符
{
	xSemaphoreTake(h_antenna->rx_notice, portMAX_DELAY);
	h_antenna->read(ch, 1);
}

int my_antenna_l1_readline(my_antena_l1_t* h_antenna) 
{
	uint32_t read_len = 0;
	char ch = 0, last_ch = 0;
	uint8_t is_full = 0;
	memset(h_antenna->recv_line_buf, 0, h_antenna->recv_max_len);
	h_antenna->recv_line_len = 0;
	while(1)
	{
		my_antenna_l1_getchar(h_antenna, &ch);
		if(read_len < h_antenna->recv_max_len)
		{
			h_antenna->recv_line_buf[read_len++] = ch;
			h_antenna->recv_line_len = read_len;
		}else{
			is_full = 1;
		}
		if (ch == '\n' && last_ch == '\r')		//一行一行的接收如果这行是超过了最大长度则说明这行不能用， 需要最长的buff长点才行。
		{
			if (is_full)
			{
				logDebug("read line failed. The line data length is out of buffer size(%d)", h_antenna->recv_max_len);
				memset(h_antenna->recv_line_buf, 0, h_antenna->recv_max_len);
				h_antenna->recv_line_len = 0;
				return -1;	//full
			}
			break;
		}
		last_ch = ch;
	}
//	#ifdef MY_ANTENNA_PRINT_RAW_DATA
//		logDebug("recv_line:%s\r\n length = %d", h_antenna->recv_line_buf, read_len); 
//	#endif
	return read_len;
}

void my_antenna_l1_parser(my_antena_l1_t* h_antenna)
{
	double ftemp = 0.0;
	uint32_t itemp1 = 0;
	uint32_t dist = 0;
	
	
	while(1)
	{
		if(my_antenna_l1_readline(h_antenna) > 0)
		{
			if(strstr(h_antenna->recv_line_buf,"D=") && strstr(h_antenna->recv_line_buf,"m,"))
			{
				//获取连续测量数据
//				logDebug("%s", h_antenna->recv_line_buf);
				if(h_antenna->resp && (strstr(h_antenna->resp->cmd,"iACM") ||strstr(h_antenna->resp->cmd,"iSM")) )
				{
				//对单次测量和连续测量的响应
					xSemaphoreGive(h_antenna->resp_notice);
				}
				
				sscanf(strstr(h_antenna->recv_line_buf, "D="), "D=%5lfm,%3d#", &ftemp, &itemp1);
				dist = ftemp * 1000;
				xQueueOverwrite(h_antenna->dis_mq, &dist);		//发送
				
				if(h_antenna->callback)
				{
					h_antenna->callback(h_antenna, 1);
				}
//
				
			}else if(strstr(h_antenna->recv_line_buf,"D="))
			{
				//获取快速连续测量数据
//				logDebug("%s", h_antenna->recv_line_buf);
				if(h_antenna->resp && strstr(h_antenna->resp->cmd, "iFACM"))
				{
					//对快速连续测量的响应
					xSemaphoreGive(h_antenna->resp_notice);
				}
				
				sscanf(strstr(h_antenna->recv_line_buf, "D="), "D=%5lfm", &ftemp);
				dist = ftemp * 1000;
				xQueueOverwrite(h_antenna->dis_mq, &dist);		//发送
				//h_antenna->dis_mq
				if(h_antenna->callback)
				{
					h_antenna->callback(h_antenna, 2);
				}
				
			}else if(strstr(h_antenna->recv_line_buf,"E="))
			{
				//获取错误标识
				//logDebug("%s", h_antenna->recv_line_buf);
			}
			else if(h_antenna->resp)
			{
				my_ant_resp_t* resp = h_antenna->resp;
				h_antenna->recv_line_buf[h_antenna->recv_line_len - 1] = 0;
				if(resp->buf_len + h_antenna->recv_line_len < resp->buff_size)
				{
					memcpy(resp->buf + resp->buf_len, h_antenna->recv_line_buf, h_antenna->recv_line_len);
					resp->buf_len += h_antenna->recv_line_len;
					resp->line_count++;
				}else{
					resp->resp_status = MY_ANTENA_RESP_FULL;	//满了
          logError("Read response buffer failed. The Response buffer size is out of buffer size(%d)!", resp->buff_size);
				}

				if(strstr(h_antenna->recv_line_buf, "OK"))	//正确回应
				{
					logDebug("cmd %s:response line %d:%s", resp->cmd, resp->line_count, h_antenna->recv_line_buf);
					resp->resp_status = MY_ANTENA_RESP_OK;
					xSemaphoreGive(h_antenna->resp_notice);
				}else if(strstr(h_antenna->recv_line_buf, "BUSY"))
				{
					resp->resp_status = MY_ANTENA_RESP_BUSY;
					xSemaphoreGive(h_antenna->resp_notice);
				}else 
				{
					logDebug("cmd:%s:response line %d:%s" ,h_antenna->resp->cmd, h_antenna->resp->line_count, h_antenna->recv_line_buf);
				}
			}else{
				logDebug("unrecogized line:%.*s" ,h_antenna->recv_line_len, h_antenna->recv_line_buf);
			}
		}
	}
}


my_ant_resp_t* my_antenna_l1_create_resp(uint32_t resp_max_len, uint32_t cmd_max_len)
{
	my_ant_resp_t* ret = NULL;
	ret = pvPortMalloc(sizeof(my_ant_resp_t));
	
	if(!ret)
	{
		logDebug("ret malloc failed!");	
		goto _exit;
	}
	ret->buf = NULL;
	ret->buf = pvPortMalloc(resp_max_len);

	if(!ret->buf)
	{
		logDebug("resp buffer malloc failed!");
		goto _exit;
	}
	
	ret->cmd = NULL;
	ret->cmd = pvPortMalloc(cmd_max_len);
	
	if(!ret->cmd)
	{
		logDebug("cmd buffer malloc failed!");
		goto _exit;
	}
	ret->line_count = 0;
	ret->buff_size = resp_max_len;
	ret->cmd_size = cmd_max_len;
	return ret;
	_exit:
	
	if(ret->cmd)
	{
		vPortFree(ret->buf);
	}
	
	if(ret->buf)
	{
		vPortFree(ret->buf);
	}

	if(ret)
	{
		vPortFree(ret);
	}

	return NULL;
}

void my_antenna_l1_delete_reap(my_ant_resp_t* resp)
{
	if(resp->buf)
	{
		vPortFree(resp->buf);
	}
	if(resp->cmd)
	{
		vPortFree(resp->cmd);
	}
	if (resp)
	{
		vPortFree(resp);
	}
}

int my_antenna_l1_cmd(my_antena_l1_t* h_antenna, my_ant_resp_t* resp, const char* cmd, TickType_t timeout)
{
	int ret = 0;
	if(!h_antenna || !resp || !cmd)
	{
		logError("para invalid!");
		return -1;		//para invalid
	}
	
	if(strlen(cmd) > resp->cmd_size)
	{
		logError("cmd too long!");
		return -2;		//命令过长
	}
	
	xSemaphoreTake(h_antenna->lock, portMAX_DELAY);	//获取锁

	memset(resp->buf, 0, resp->buff_size);					//清空buff
	resp->buf_len = 0;															//清空buff长度
	resp->line_count = 0;
	resp->cmd_len = strlen(cmd);										//计算命令长度
	memset(resp->cmd, 0, resp->cmd_size);						//清空发送命令缓冲区
	memcpy(resp->cmd, cmd, resp->cmd_len);					//将命令拷贝到发送缓冲区

	while(xSemaphoreTake(h_antenna->resp_notice, 0) != pdFAIL)
			;	//清空信号量
	resp->resp_status = MY_ANTENA_RESP_OK;					//响应OK
	h_antenna->resp = resp;													//赋值响应结构体
	h_antenna->write(cmd, resp->cmd_len);
	
	if(xSemaphoreTake(h_antenna->resp_notice, timeout) != pdTRUE)
	{
		//logDebug("exec cmd %s timeout!", h_antenna->resp->cmd);
		resp->resp_status = MY_ANTENA_RESP_TIMEOUT;	
		ret = -3;																		 //超时
	}

	h_antenna->resp = NULL;
	xSemaphoreGive(h_antenna->lock);
	return ret;
}

int32_t my_antenna_get_dist(my_antena_l1_t* h_antenna, TickType_t timeout)
{
	int32_t dist = 0;
	if(xQueueReceive(h_antenna->dis_mq, &dist, timeout) == pdFALSE)
	{
		dist = -1;
		//logInfo("get distence timeout!");
	}
	return dist;
}
