#include "key.h"
#include "stm32f1xx_hal.h"
#include <string.h>
#include "main.h"
#include "vmsgexec.h"
#include "elog.h"

#define KEY_COUNT 2

typedef struct key_item_t {
	GPIO_TypeDef *	GPIOx;
	uint16_t 		pin;
	uint8_t 		key_code;
	GPIO_PinState 	now_state; // 0 1
	uint8_t  		key_state_count;//稳定状态的计数
}key_item_t;

typedef struct key_t
{
	key_item_t 		keys[KEY_COUNT];
	key_callback_t 	key_action_callback;
	vwm_win_handle_t 	win_handle;
	vwm_timer_handle_t	scan_timer; 
}key_t;

key_t g_key_scan = {0};

static void key_scan(void);

static void key_win_callback(vwm_message_t * pmsg)
{
	switch (pmsg->msg_id) {
		case VWM_INIT_DIALOG:
			g_key_scan.scan_timer = vwm_create_timer(pmsg->dest_win_handle, 0, 10, 1);
			if (g_key_scan.scan_timer == NULL) {
				log_e("key create scan timer failed");
			} else {
				vwm_start_timer(g_key_scan.scan_timer);
			}
			
			log_i("key init ok!");
			break;
		
		case VWM_TIMER:
			if (pmsg->data.v == g_key_scan.scan_timer) {
				key_scan();
			}
		default:
			break;
	}
}

void key_init(key_callback_t callback)
{
	memset(&g_key_scan, 0, sizeof(key_t));

	g_key_scan.keys[0].GPIOx = KEY1_GPIO_Port;
	g_key_scan.keys[0].pin = KEY1_Pin;
	g_key_scan.keys[0].key_code = KEY1_CODE;
	g_key_scan.keys[0].now_state = 
		HAL_GPIO_ReadPin(g_key_scan.keys[0].GPIOx, g_key_scan.keys[0].pin);
	g_key_scan.keys[0].key_state_count = 0;

	g_key_scan.keys[1].GPIOx = KEY2_GPIO_Port;
	g_key_scan.keys[1].pin = KEY2_Pin;
	g_key_scan.keys[1].key_code = KEY2_CODE;
	g_key_scan.keys[1].now_state = 
		HAL_GPIO_ReadPin(g_key_scan.keys[1].GPIOx, g_key_scan.keys[1].pin);
	g_key_scan.keys[1].key_state_count = 0;

	//保存回调函数
	g_key_scan.key_action_callback = callback;

	g_key_scan.win_handle = msgexec_create_module(key_win_callback, 0);
	
}

static void key_scan(void)
{
	GPIO_PinState tmpstate;
	for (uint8_t i = 0; i < KEY_COUNT; i++) {
		key_item_t *key = &g_key_scan.keys[i];
		tmpstate = HAL_GPIO_ReadPin(key->GPIOx, key->pin);
		if (key->now_state == tmpstate) {
			key->key_state_count = 0;
		} else {
			key->key_state_count++;
			if (key->key_state_count >= KEY_QUDOU_TIMELONG) {
				key->now_state = tmpstate;

				//按键处理
				if (tmpstate == GPIO_PIN_RESET) {
					//被按下
					if (g_key_scan.key_action_callback != NULL) {
						g_key_scan.key_action_callback(KEY_ACTION_DOWN, key->key_code);
					}

				} else {
					//按键松开
					if (g_key_scan.key_action_callback != NULL) {
						g_key_scan.key_action_callback(KEY_ACTION_UP, key->key_code);
					}

				}
			}
		}
	}

}

void key_set_key_callbackfunction(key_callback_t callback)
{
	g_key_scan.key_action_callback = callback;
}
