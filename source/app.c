#include "app.h"
#include <string.h>
#include "vmsgexec.h"

#define LOG_TAG "APP"
#include "elog.h"

#include "main.h"

#include "dht11.h"
#include "key.h"
#include "lightsensor.h"

#include "dclcd.h"
#include "manul_screen.h"
#include "auto_screen.h"
#include "fan.h"

#include "datastore.h"

#define SCREEN_COUNT 2

const vscreen_t app_screens[SCREEN_COUNT] = {
	{MANUL_SCREEN_ID, dlg_manul__notifyscreen, dlg_manul__notifybutton, dlg_manul__notifytext, dlg_manul__notifyslider},
	{AUTO_SCREEN_ID, dlg_auto__notifyscreen, dlg_auto__notifybutton, dlg_auto__notifytext, NULL},


};


app_t g_app;

void app_fan_auto_run(uint8_t nowtemp);

static void app_win_callback(vwm_message_t * pmsg)
{
	switch (pmsg->msg_id) {
		case VWM_INIT_DIALOG:
			g_app.led_timer = vwm_create_timer(pmsg->dest_win_handle, 0, 2000, 1);
			if (g_app.led_timer == NULL) {
				log_e("app create led timer failed");
			} else {
				vwm_start_timer(g_app.led_timer);
			}

			g_app.light_sensor_timer = vwm_create_timer(pmsg->dest_win_handle, 0, 1500, 1);
			if (g_app.light_sensor_timer == NULL) {
				log_e("app create light sensor timer failed");
			} else {
				vwm_start_timer(g_app.light_sensor_timer);
			}

			log_i("app init ok!");
			break;
		
		case VWM_TIMER:
			if (pmsg->data.v == g_app.led_timer) {
				log_i("app led timer expired");
				HAL_GPIO_TogglePin(RUNSTATE_LED_GPIO_Port, RUNSTATE_LED_Pin);


				DHT11_Read_Data(&g_app.temp, &g_app.humi);
				log_i("temp: %d, humi: %d", g_app.temp, g_app.humi);

				
				if (g_app.fan_run_mode == 1) {
				
					SetTextInt32(AUTO_SCREEN_ID, 2, g_app.temp, 0, 0);

				
					SetTextInt32(AUTO_SCREEN_ID, 3, g_app.humi, 0, 0);

				
					app_fan_auto_run(g_app.humi);

				} else {
				
					SetTextInt32(MANUL_SCREEN_ID, 2, g_app.temp, 0, 0);

				
					SetTextInt32(MANUL_SCREEN_ID, 3, g_app.humi, 0, 0);
				}

			} else if (pmsg->data.v == g_app.light_sensor_timer) {
				uint16_t light = 0;
				light = light_get_value();
				log_i("light: %d", light);
			}
		default:
			break;
	}
}


void app_key_callback(key_action_t action, uint8_t key_code)
{
	log_w("key action: %d, key code: %d", action, key_code);
}

uint8_t app_init()
{

	memset(&g_app, 0, sizeof(app_t));

	//初始化数据存储模块
	datastore_init((datastore_data_t *)&g_app.fan_run_mode);

	g_app.win_handle = msgexec_create_module(app_win_callback, 0);

	key_init(app_key_callback);

	g_app.lcd = dclcd__create();
	if (g_app.lcd == NULL) {
		log_e("app create lcd failed");
		return -1;
	} else {
		dclcd__init(g_app.lcd, &huart3, (vscreen_t*)&app_screens[0], SCREEN_COUNT);
	}

	fan_init(&htim2, TIM_CHANNEL_1);

	// g_app.manul_fan_speed = 50;
	if (g_app.fan_run_mode == 0) {
		//如果是手动模式
		SetScreen(MANUL_SCREEN_ID);
		GetScreen(MANUL_SCREEN_ID);
		fan_set_speed(g_app.manul_fan_speed);
	} else {
		//如果是自动模式
		SetScreen(AUTO_SCREEN_ID);
		GetScreen(AUTO_SCREEN_ID);
	}
	
	//根据模式刷新点击的状态
	if (g_app.fan_run_mode == 1) {
		//自动模式
		fan_start();
		app_fan_auto_run(g_app.humi);
	} else {
		//手动模式
		fan_stop();
	}

	return 0;
}


void app_set_manul_fan_speed(uint8_t speed)
{ 
	if (g_app.manul_fan_speed == speed) {
		return;
	}

	g_app.manul_fan_speed = speed;


	//如果当前在手动模式
	//TODO: 修改PWM的值
	fan_set_speed(g_app.manul_fan_speed);
 
	//保存到EEPROM
	datastore_save();
}



void app_set_fan_run_mode(uint8_t mode)
{
	if (g_app.fan_run_mode == mode) {
		return;
	}

	g_app.fan_run_mode = mode;

	if (mode == 1) {
		//自动模式
		fan_start();
		app_fan_auto_run(g_app.humi);
	} else {
		//手动模式
		fan_stop();
	}

	//保存到EEPROM
	datastore_save();

}

//根据当前的温度自动调整风扇的转速
void app_fan_auto_run(uint8_t nowtemp)
{
	//g_app.auto_fan_speed = 40 + (nowtemp-20)*((float)(100-40)/(35-20));
	//湿度40~70
	//转速40~100

	if (nowtemp < 40) {
		g_app.auto_fan_speed = 40;
	} else if (nowtemp > 70) {
		g_app.auto_fan_speed = 100;
	} else {
		g_app.auto_fan_speed = 40 + (nowtemp-40)*((float)(100-40)/(70-40));
	}

	fan_set_speed(g_app.auto_fan_speed);

	dlg_auto__set_fan_speed(g_app.auto_fan_speed);
}