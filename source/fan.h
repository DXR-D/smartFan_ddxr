#ifndef __FAN_H__
#define __FAN_H__

#include "vconfig.h"

typedef struct fan_t
{
	uint8_t speed; //0 .. 99

	uint8_t run_state;//运行状态 0:停止 1:运行

	TIM_HandleTypeDef *htim;
	uint32_t channel;
	
} fan_t;

extern fan_t g_fan;

void fan_init(TIM_HandleTypeDef *htim, uint32_t channel);
void fan_start(void);
void fan_stop(void);
void fan_set_speed(uint8_t speed);


#endif
