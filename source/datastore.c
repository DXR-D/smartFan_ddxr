#include "datastore.h"
#include <stdint.h>
#include <string.h>
#include "vmsgexec.h"
#include "w25q16.h"

#define LOG_TAG "DATASTORE"
#include "elog.h"
#include "bsp.h"


typedef struct datastore_t {
	vwm_win_handle_t 	win_handle;
	vwm_timer_handle_t	savedata_timer; 

	datastore_data_t* 	config_data;
}datastore_t;


datastore_t g_datastore = {0};

static void datastore_save_real(void);

static void datastore_win_callback(vwm_message_t * pmsg)
{
	switch (pmsg->msg_id) {
		case VWM_INIT_DIALOG:
			g_datastore.savedata_timer = vwm_create_timer(pmsg->dest_win_handle, 
				0, DATASTORE_SAVE_INTERVAL, 0);
			if (g_datastore.savedata_timer == NULL) {
				log_e("datastore create savedata timer failed");
			}

			break;
		case VWM_TIMER:
			if (pmsg->data.v == g_datastore.savedata_timer) {
				datastore_save_real();
			}

		default:
			break;
	}
}



void datastore_init(datastore_data_t *data)
{
	memset((void*)&g_datastore, 0, sizeof(datastore_t));

	g_datastore.config_data = data;
	g_datastore.win_handle = msgexec_create_module(datastore_win_callback, 0);

	//从Flash中去读数据
	if (data != NULL) {
		//初始化W25Q16
		W25Q16_Init(&hspi1);

		W25Q16_Read(DATASTORE_SAVE_ADDR, (uint8_t*)data, sizeof(datastore_data_t));

		//校验数据
		if (data->fan_run_mode != 0 && data->fan_run_mode != 1) {
			data->fan_run_mode = 0; //默认手动模式
		}
		if (data->manul_fan_speed > 100) {
			data->manul_fan_speed = 100;
		}

		//把数据打印到日志
		log_i("datastore init data: fan_run_mode: %d, manul_fan_speed: %d", 
			data->fan_run_mode, data->manul_fan_speed);
	}

}


void datastore_save(void)
{
	if (g_datastore.savedata_timer != NULL) {
		//重启定时器
		vwm_restart_timer(g_datastore.savedata_timer, DATASTORE_SAVE_INTERVAL);
	}
}



static void datastore_save_real(void)
{
	if (g_datastore.config_data != NULL) {
		//先擦除
		W25Q16_SectorErase(DATASTORE_SAVE_ADDR);
		W25Q16_PageWrite(DATASTORE_SAVE_ADDR, (uint8_t*)g_datastore.config_data,
			sizeof(datastore_data_t));
		
		//打印日志
		log_i("datastore save data: fan_run_mode: %d, manul_fan_speed: %d", 
			g_datastore.config_data->fan_run_mode, g_datastore.config_data->manul_fan_speed);
	}
}


