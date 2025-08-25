#include "app_config.h"

int letter_shell_ps(void)
{
	TaskStatus_t *task_status_array;
	volatile UBaseType_t task_num;
	uint32_t total_run_time;
	int name_max_len = configMAX_TASK_NAME_LEN;
	task_num = uxTaskGetNumberOfTasks();											//获取当前存在的任务数量
	task_status_array = (TaskStatus_t*)pvPortMalloc(task_num * sizeof(TaskStatus_t));
	if(task_status_array == NULL)
	{
		logPrintln("malloc failed!");
		return -1;
	}
	uxTaskGetSystemState(task_status_array, task_num, &total_run_time);	
	//在这里没有用到 Freertos 统计时间的功能故没有用到total_run_time
	
	logPrintln("");
	logPrintln("%-*s  pri   status   rss", 16, "thread"); 
	while (name_max_len--) logPrint("-");
	logPrintln(    "  ---  -------  ----");
	for(; task_num > 0; task_num--)
	{
		logPrint("%-*s %3d  ", configMAX_TASK_NAME_LEN, task_status_array[task_num - 1].pcTaskName, 	task_status_array[task_num - 1].uxCurrentPriority);
		switch(task_status_array[task_num - 1].eCurrentState)
		{
			case eRunning		: logPrint(" running");break;  			/* A task is querying the state of itself, so must be running. */
			case eReady			: logPrint(" ready  ");break;    		/* The task being queried is in a ready or pending ready list. */
			case eBlocked		: logPrint(" blocked");break;    		/* The task being queried is in the Blocked state. */
			case eSuspended	: logPrint(" suspend");break;   		/* The task being queried is in the Suspended state, or is in the Blocked state with an infinite time out. */
			case eDeleted		: logPrint(" deleted");break;     	/* The task being queried has been deleted, but its TCB has not yet been freed. */
			case eInvalid 	: logPrint(" invalid");break;    		/* Used as an 'invalid state' value. */
			default:
			{
				;//should not run to here;
			}
		}
		logPrintln("  %4d",task_status_array[task_num - 1].usStackHighWaterMark);
	}
	logPrintln("------------------------------------");
	logPrintln("task total number = %d", task_num);
	vPortFree(task_status_array);
	return 0;
}

SHELL_EXPORT_CMD(SHELL_CMD_ENABLE_UNCHECKED|SHELL_CMD_DISABLE_RETURN, ps, letter_shell_ps, list thread);

int letter_shell_free(void)
{
	HeapStats_t heap_stats;
	vPortGetHeapStats(&heap_stats);
	logPrint("");
	logPrintln("------------   ----------  ---------------   --------------   ------------");
	logPrintln("avail memory   remain min   free min block   free max block   block number");
	logPrintln("%12d   "      "%10d   "    "%14d   "        "%14d   "        "%12d",         
							heap_stats.xAvailableHeapSpaceInBytes,			/* 当前可用堆空间的总大小 - 这是所有空闲块的总和，而不是可以分配的最大块。 */
							heap_stats.xMinimumEverFreeBytesRemaining,	/* 自系统启动以来堆中剩余的总空闲内存的最小量（所有空闲块的总和）。 */
							heap_stats.xSizeOfSmallestFreeBlockInBytes,	/* 在调用vPortGetHeapStats()时，堆内所有空闲块的最小大小（以字节为单位）。 */
							heap_stats.xSizeOfLargestFreeBlockInBytes,	/* 在调用vPortGetHeapStats()时，堆内所有空闲块的最大大小（以字节为单位）。 */
							heap_stats.xNumberOfFreeBlocks);						/* 在调用vPortGetHeapStats()时，堆内的空闲内存块数量。 */
	logPrintln("successful allocate count = %d.", heap_stats.xNumberOfSuccessfulAllocations); 	/* pvPortMalloc()成功返回有效内存块的调用次数。 */
	logPrintln("successful free     count = %d.", heap_stats.xNumberOfSuccessfulFrees);			 		/* vPortFree()成功释放内存块的调用次数。 */
	logPrintln("--------------------------------------------------------------------------");
	return 0;
}
SHELL_EXPORT_CMD(SHELL_CMD_ENABLE_UNCHECKED|SHELL_CMD_DISABLE_RETURN, free, letter_shell_free, list memory);
