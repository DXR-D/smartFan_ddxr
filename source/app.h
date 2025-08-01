#ifndef __APP_H__
#define __APP_H__
#include "vconfig.h"
#include "dclcd.h"
#include "vmsgexec.h"

#pragma pack(1)
typedef struct app_t {
	vwm_win_handle_t 	win_handle;
	vwm_timer_handle_t	led_timer; 
	vwm_timer_handle_t	light_sensor_timer; 
	dclcd_t*			lcd;
	uint8_t 			temp;
	uint8_t 			humi;

	//-----------------------------------------------
	//存储到Flash参数部分
	//-----------------------------------------------
	uint8_t 			fan_run_mode;//0 手动  1 自动
	uint8_t 			manul_fan_speed;//0~100

	//-----------------------------------------------

	uint8_t 			auto_fan_speed;//0~100

} app_t;
#pragma pack()


extern app_t g_app;

uint8_t app_init(void);
void app_set_manul_fan_speed(uint8_t speed);

void app_set_fan_run_mode(uint8_t mode);

#endif
