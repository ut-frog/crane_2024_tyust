#include "module_config.h"

#define STEP_MOTR_TIM_FREQ			(1000000)




void step_motor_init(step_motor_t* hstep_motor, step_motor_interface_t* interface, void (*finish_callback)(step_motor_t* hstep_motor),double cycle_dist, double gear_ratio, uint8_t sub_div)
{
	hstep_motor->cycle_dist = cycle_dist;
	hstep_motor->gear_ratio = gear_ratio;
	hstep_motor->sub_div = sub_div;
	hstep_motor->interface = interface;
	hstep_motor->finish_callback = finish_callback;
	hstep_motor->busy = xSemaphoreCreateBinary();
	xSemaphoreGive(hstep_motor->busy);
}


void step_motor_teed_iar(step_motor_t* hstep_motor)
{
	uint16_t new_step_delay=0;
	switch(hstep_motor->srd.run_state)
  {
		/*步进电机停止状态*/
		case STOP:
			hstep_motor->srd.step_count = 0;  // 清零步数计数器
			hstep_motor->srd.rest = 0;        // 清零余值
			hstep_motor->interface->enable_counter(0);
			hstep_motor->interface->set_count(0);
			hstep_motor->srd.run_flag = 0;
		break;
		
		/*步进电机加速状态*/
		case ACCEL:
			hstep_motor->srd.step_count++;
			hstep_motor->srd.accel_count++;
			new_step_delay = hstep_motor->srd.step_delay - (((2 *hstep_motor->srd.step_delay) + hstep_motor->srd.rest)/(4 * hstep_motor->srd.accel_count + 1));	//计算新(下)一步脉冲周期(时间间隔)
			hstep_motor->srd.rest = ((2 * hstep_motor->srd.step_delay)+	hstep_motor->srd.rest)%(4 * hstep_motor->srd.accel_count + 1);																							// 计算余数，下次计算补上余数，减少误差

			if(	hstep_motor->srd.step_count >= hstep_motor->srd.decel_start) 
			{
				hstep_motor->srd.accel_count = hstep_motor->srd.decel_val;
				hstep_motor->srd.run_state = DECEL;
			}
			else if(new_step_delay <= hstep_motor->srd.min_delay) 
			{
				hstep_motor->srd.last_accel_delay = new_step_delay;
				new_step_delay = hstep_motor->srd.min_delay;
				hstep_motor->srd.rest = 0;
				hstep_motor->srd.run_state = RUN;
			}
		break;
				 
		/*步进电机最大速度运行状态*/
		case RUN:
			hstep_motor->srd.step_count++;
			new_step_delay = hstep_motor->srd.min_delay;

			//检查是否需要开始减速
			if(	hstep_motor->srd.step_count >= hstep_motor->srd.decel_start)
			{
				hstep_motor->srd.accel_count = hstep_motor->srd.decel_val;
				//以最后一次加速的延时作为开始减速的延时
				new_step_delay = 	hstep_motor->srd.last_accel_delay;
				hstep_motor->srd.run_state = DECEL;
				
			}
		break;
			
		/*步进电机减速状态*/
		case DECEL:
			hstep_motor->srd.step_count++;
			hstep_motor->srd.accel_count++;
			new_step_delay = hstep_motor->srd.step_delay - (((2 * hstep_motor->srd.step_delay) + 	hstep_motor->srd.rest)/(4 * hstep_motor->srd.accel_count + 1)); //计算新(下)一步脉冲周期(时间间隔)
			hstep_motor->srd.rest = ((2 * hstep_motor->srd.step_delay)+	hstep_motor->srd.rest)%(4 * hstep_motor->srd.accel_count + 1);// 计算余数，下次计算补上余数，减少误差
			//检查是否为最后一步
			if(hstep_motor->srd.accel_count >= 0)
			{
				hstep_motor->srd.run_state = STOP;
			}
		break;
 	}
	
 
	if(hstep_motor->srd.run_state != STOP)
	{
		/*设置下一次间隔时间*/
			hstep_motor->srd.step_delay = new_step_delay;
			hstep_motor->interface->set_count(0);
			hstep_motor->interface->set_arr_cmp(hstep_motor->srd.step_delay);
			hstep_motor->interface->enable_counter(1);
	}else
	{
		hstep_motor->srd.step_count = 0;  // 清零步数计数器
		hstep_motor->srd.rest = 0;        // 清零余值
		hstep_motor->srd.last_accel_delay = 0;
		hstep_motor->srd.accel_count = 0;
		hstep_motor->srd.step_delay = 0;
		hstep_motor->srd.decel_val = 0;
		hstep_motor->srd.decel_start = 0;
		hstep_motor->srd.min_delay = 0;

		//关闭通道
		hstep_motor->interface->enable_counter(0);
		hstep_motor->interface->set_count(0);
		hstep_motor->srd.run_flag = 0;
		if(hstep_motor->finish_callback)
		{
				hstep_motor->finish_callback(hstep_motor);
		}
		{
			BaseType_t higher_priority_task_woken = pdFALSE;
			xSemaphoreGiveFromISR(hstep_motor->busy, &higher_priority_task_woken);		 
			portYIELD_FROM_ISR(higher_priority_task_woken);
//				xSemaphoreGiveFromISR(hstep_motor->busy, NULL);	
		}
	}
}




void step_motor_move_teed(step_motor_t *hstep_motor, uint32_t step, uint32_t accel, uint32_t decel, uint32_t speed, uint8_t dir)
{
	unsigned int max_s_lim;
	unsigned int accel_lim;

	if(step == 0)
	{
		return ;
	}else if(step == 1)
	{
		xSemaphoreTake(hstep_motor->busy, portMAX_DELAY);
		hstep_motor->srd.accel_count = -1;
		hstep_motor->srd.run_state = DECEL;
		hstep_motor->srd.step_delay = 1000;
	}else if(step != 0)
	{
		xSemaphoreTake(hstep_motor->busy, portMAX_DELAY);
		hstep_motor->srd.min_delay = (int32_t)(STEP_MOTR_TIM_FREQ/speed);
		hstep_motor->srd.step_delay = (STEP_MOTR_TIM_FREQ * sqrt(2.0/accel));
		max_s_lim = (uint32_t)((uint64_t)speed*(uint64_t)speed/(2*(uint64_t)accel));
		if(max_s_lim == 0)
		{
			max_s_lim = 1;
		}
		
		accel_lim = (uint32_t)((uint64_t)step*(uint64_t)decel/((uint64_t)accel+(uint64_t)decel));
		if(accel_lim == 0)
		{
			accel_lim = 1;
		}

		if(accel_lim <= max_s_lim)
		{
			hstep_motor->srd.decel_val = accel_lim - step;
		}else
		{
			hstep_motor->srd.decel_val = -((uint64_t)max_s_lim*(uint64_t)accel/(uint64_t)decel);
		}
		
		if(hstep_motor->srd.decel_val == 0)
		{
			hstep_motor->srd.decel_val = -1;
		}
		
		hstep_motor->srd.decel_start = step + hstep_motor->srd.decel_val;
		if(hstep_motor->srd.step_delay <= hstep_motor->srd.min_delay)
		{
			hstep_motor->srd.step_delay = hstep_motor->srd.min_delay;
			hstep_motor->srd.run_state = RUN;
		}
		else
		{
			hstep_motor->srd.run_state = ACCEL;
		}
		// 复位加速度计数值
		hstep_motor->srd.accel_count = 0;		
	}
	hstep_motor->interface->set_dir(dir);
	hstep_motor->srd.run_flag = 1;
	hstep_motor->interface->set_arr_cmp(hstep_motor->srd.step_delay);
	hstep_motor->interface->enable_counter(1);
}


void step_motor_move_dist(step_motor_t *hstep_motor, double dist_cm, uint32_t accel, uint32_t decel, uint32_t speed, uint8_t dir)
{
	uint32_t step = 0;
	step = (uint32_t)(dist_cm / hstep_motor->cycle_dist * hstep_motor->gear_ratio * 200.0 * hstep_motor->sub_div);
	step_motor_move_teed(hstep_motor, step, accel, decel, speed, dir);
}

void step_motor_force_stop(step_motor_t *hstep_motor)
{
	if(xSemaphoreTake(hstep_motor->busy, 0) == pdFAIL)
	{		
		hstep_motor->srd.step_count = 0;  // 清零步数计数器
		hstep_motor->srd.rest = 0;        // 清零余值
		hstep_motor->interface->enable_counter(0);
		hstep_motor->interface->set_count(0);	
		hstep_motor->srd.run_flag = 0;		
		hstep_motor->srd.run_state = STOP;
		xSemaphoreGive(hstep_motor->busy);
	}

}
void step_motor_move(step_motor_t *hstep_motor, uint32_t speed, uint8_t dir)
{
	uint32_t delay = 0;
	xSemaphoreTake(hstep_motor->busy, portMAX_DELAY);
	delay = STEP_MOTR_TIM_FREQ / speed;
	hstep_motor->interface->set_arr_cmp(delay);
	hstep_motor->interface->enable_counter(1);
}

void step_motor_stop(step_motor_t *hstep_motor)
{
	hstep_motor->interface->enable_counter(0);
	hstep_motor->interface->set_count(0);
	xSemaphoreGive(hstep_motor->busy);
}

void step_motor_wait_finish(step_motor_t *hstep_motor)
{
	xSemaphoreTake(hstep_motor->busy, portMAX_DELAY);
	xSemaphoreGive(hstep_motor->busy);
}

