#include "fan.h"
#include "vconfig.h"


fan_t g_fan;

//TIM_CHANNEL_1  TIM_CHANNEL_2  TIM_CHANNEL_3  TIM_CHANNEL_4
void fan_init(TIM_HandleTypeDef *htim, uint32_t channel)
{
	g_fan.speed = 0;
	g_fan.run_state = 0;

	g_fan.htim = htim;
	g_fan.channel = channel;
}

void fan_start()
{
	g_fan.run_state = 1;
	HAL_TIM_PWM_Start(g_fan.htim, g_fan.channel);
}

void fan_stop()
{
	g_fan.run_state = 0;
	HAL_TIM_PWM_Stop(g_fan.htim, g_fan.channel);
}

void fan_set_speed(uint8_t speed)
{
	if (speed >= 100) {
		speed = 99;
	}
	g_fan.speed = speed;

	//是否更新到定时器PWM CCR要看运行的状态
	if (g_fan.run_state == 1) {
		__HAL_TIM_SetCompare(g_fan.htim, g_fan.channel, speed);
	}
}

