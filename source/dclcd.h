#ifndef DCLCD_H
#define DCLCD_H
#include "uart_interface.h"
#include "hmi_driver.h"
#include <stdint.h>
#include "vconfig.h"

struct dclcd_t;

typedef void (*dclcd__start_ok_callback_t)(struct dclcd_t * lcd);

typedef void (*screen_notifyscreen_t)(uint16_t screen_id);
typedef void (*screen_notifybutton_t)(uint16_t screen_id, uint16_t control_id, uint8_t state);
typedef void (*screen_notifytext_t)(uint16_t screen_id, uint16_t control_id, uint8_t *str);
typedef void (*screen_notifyslider_t)(uint16_t screen_id, uint16_t control_id, uint32_t value);

typedef struct vscreen_t {
	uint16_t 				screen_id;
	screen_notifyscreen_t 	screen_notifyscreen;
	screen_notifybutton_t	screen_notifybutton;
	screen_notifytext_t		screen_notifytext;
	screen_notifyslider_t   screen_notifyslider;
}vscreen_t;

//大彩LCD液晶屏管理对象
typedef struct dclcd_t {
	//公开成员
	uint8_t								screen_count;//系统的页面数，只读
	uint16_t							current_screen_id;//当前显示的画面ID
	//事件
	dclcd__start_ok_callback_t 			on_start_ok; //启动完成事件

	//私有成员
	uart_interface_t                    _lcd_uart;   //lcd的串口
    uint8  						        _lcd_cmd_buffer[CMD_MAX_SIZE];

	vscreen_t*							_screens;
	
	
} dclcd_t;


dclcd_t * dclcd__create();

uint8_t dclcd__init(dclcd_t* lcd, UART_HandleTypeDef *huart, vscreen_t*screens, uint8_t screencount);

void dclcd__free(dclcd_t*lcd);

#endif