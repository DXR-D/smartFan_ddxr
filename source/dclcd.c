#include "dclcd.h"
#include "cmd_queue.h"
#include "cmd_process.h"
#include "uart_interface.h"
#include "dyn_mem.h"
#include <string.h>


dclcd_t * dclcd__create()
{
	dclcd_t *result;
	result = (dclcd_t *) dm_alloc(sizeof(dclcd_t));

	memset(result, 0, sizeof(dclcd_t));

	return result;
}

void dclcd__free(dclcd_t*lcd)
{
	if (lcd == NULL) return;

	dm_free(lcd);
	lcd = NULL;
}

//画面切换
void dclcd__notifyscreen(dclcd_t* lcd, uint16 screen_id)
{
	vscreen_t* nowscreen;
	uint8_t i;
	for (i = 0; i <lcd->screen_count; i++) {
		nowscreen = &lcd->_screens[i];
		if (nowscreen->screen_id == screen_id) {
			if (nowscreen->screen_notifyscreen != NULL) {
				nowscreen->screen_notifyscreen(screen_id);
			}			
			break;
		}
	}
	lcd->current_screen_id = screen_id;
}

void dclcd__notifybutton(dclcd_t *lcd, uint16 screen_id, uint16 control_id, uint8  state)
{	
	vscreen_t* nowscreen;
	uint8_t i;

	for (i = 0; i <lcd->screen_count; i++) {
		nowscreen = &lcd->_screens[i];
		if (nowscreen->screen_id == screen_id) {
			if (nowscreen->screen_notifybutton != NULL) {
				nowscreen->screen_notifybutton(screen_id, control_id, state);
			}
			break;
		}
	}
}

static void dclcd__notifytext(dclcd_t *lcd, uint16 screen_id, uint16 control_id, uint8 *str)
{
	vscreen_t* nowscreen;
	uint8_t i;

	for (i = 0; i <lcd->screen_count; i++) {
		nowscreen = &lcd->_screens[i];
		if (nowscreen->screen_id == screen_id) {
			if (nowscreen->screen_notifytext != NULL) {
				nowscreen->screen_notifytext(screen_id, control_id, str);
			}
			break;
		}
	}
}



static void dclcd__notifyslider(dclcd_t *lcd, uint16 screen_id, uint16 control_id, uint32 value)
{
	vscreen_t* nowscreen;
	uint8_t i;

	for (i = 0; i <lcd->screen_count; i++) {
		nowscreen = &lcd->_screens[i];
		if (nowscreen->screen_id == screen_id) {
			if (nowscreen->screen_notifyslider != NULL) {
				nowscreen->screen_notifyslider(screen_id, control_id, value);
			}
			break;
		}
	}
}


/*!
*  \brief  握手通知
*/
void dclcd__notify_handshake(dclcd_t* lcd)
{

}

/*!
*  \brief  消息处理流程
*  \param msg 待处理消息
*  \param size 消息长度
*/
static void dclcd__process_message(dclcd_t* lcd, PCTRL_MSG msg, uint16 size )
{
	uint8 cmd_type = msg->cmd_type;                                                  //指令类型
	uint8 ctrl_msg = msg->ctrl_msg;                                                  //消息的类型
	uint8 control_type = msg->control_type;                                          //控件类型
	uint16 screen_id = PTR2U16(&msg->screen_id);                                     //画面ID
	uint16 control_id = PTR2U16(&msg->control_id);                                   //控件ID
	uint32 value = PTR2U32(msg->param);                                              //数值


	switch(cmd_type) {
	case NOTIFY_TOUCH_PRESS:                                                        //触摸屏按下
	case NOTIFY_TOUCH_RELEASE:                                                      //触摸屏松开
		//NotifyTouchXY(cmd_buffer[1],PTR2U16(cmd_buffer+2),PTR2U16(cmd_buffer+4));
		break;
	case NOTIFY_WRITE_FLASH_OK:                                                     //写FLASH成功
		//NotifyWriteFlash(1);
		break;
	case NOTIFY_WRITE_FLASH_FAILD:                                                  //写FLASH失败
		//NotifyWriteFlash(0);
		break;
	case NOTIFY_READ_FLASH_OK:                                                      //读取FLASH成功
		//NotifyReadFlash(1,cmd_buffer+2,size-6);                                     //去除帧头帧尾
		break;
	case NOTIFY_READ_FLASH_FAILD:                                                   //读取FLASH失败
		//NotifyReadFlash(0,0,0);
		break;
	case NOTIFY_READ_RTC:                                                           //读取RTC时间
		//NotifyReadRTC(cmd_buffer[2],cmd_buffer[3],cmd_buffer[4],cmd_buffer[5],cmd_buffer[6],cmd_buffer[7],cmd_buffer[8]);
		break;
	case NOTIFY_CONTROL: {
		if(ctrl_msg==MSG_GET_CURRENT_SCREEN) {                                  //画面ID变化通知
			dclcd__notifyscreen(lcd, screen_id);                                            //画面切换调动的函数
		}
		else {
			switch(control_type) {
			case kCtrlButton:                                                   //按钮控件
				dclcd__notifybutton(lcd, screen_id, control_id,msg->param[1]);
				break;
			case kCtrlText:                                                     //文本控件
				dclcd__notifytext(lcd, screen_id,control_id,msg->param);
				break;
			case kCtrlProgress:                                                 //进度条控件
				//NotifyProgress(screen_id,control_id,value);
				break;
			case kCtrlSlider:                                                   //滑动条控件
				// NotifySlider(screen_id,control_id,value);
				dclcd__notifyslider(lcd, screen_id,control_id,value);
				break;
			case kCtrlMeter:                                                    //仪表控件
				//NotifyMeter(screen_id,control_id,value);
				break;
			case kCtrlMenu:                                                     //菜单控件
				//NotifyMenu(screen_id,control_id,msg->param[0],msg->param[1]);
				break;
			case kCtrlSelector:                                                 //选择控件
				//NotifySelector(screen_id,control_id,msg->param[0]);
				break;
			case kCtrlRTC:                                                      //倒计时控件
				//NotifyTimer(screen_id,control_id);
				break;
			default:
				break;
			}
		}
		break;
	}
	case NOTIFY_HandShake:                                                          //握手通知
		dclcd__notify_handshake(lcd);
		break;
	default:
		break;
	}
}


static void dclcd__uart_receive_effective_frame_callback(void* revobj, uint8_t *revbuff, uint16_t revlen)
{
    uint16_t i;
	qsize  size = 0;
	dclcd_t *lcd;

	if (revobj == NULL) return;

	lcd = revobj;
		
	for (i = 0; i < revlen; i++) {
		queue_push(revbuff[i]);
		size = queue_find_cmd(lcd->_lcd_cmd_buffer, CMD_MAX_SIZE);                              //从缓冲区中获取一条指令

		if(size>0 && lcd->_lcd_cmd_buffer[1] != 0x07) {            //接收到指令 ，及判断是否为开机提示
			dclcd__process_message(lcd, (PCTRL_MSG)lcd->_lcd_cmd_buffer, size); //指令处理
		}
		else if(size>0 && lcd->_lcd_cmd_buffer[1]==0x07) {  //如果为指令0x07就软重置STM32,液晶屏启动成功了			
			if (lcd->on_start_ok != NULL) {
				lcd->on_start_ok(lcd);
			}
		}

	}
}


uint8_t dclcd__init(dclcd_t* lcd, UART_HandleTypeDef *huart, vscreen_t*screens, uint8_t screencount)
{
	if (lcd == NULL) return 1;
	if (huart == NULL) return 1;

	memset(lcd, 0, sizeof(dclcd_t));

	lcd->_screens = screens;
	lcd->screen_count = screencount;

	uart_interface__init(&lcd->_lcd_uart, huart, 0, NULL, 0);
	


    uart_interface__start_receive(&lcd->_lcd_uart, lcd, dclcd__uart_receive_effective_frame_callback);

	

	return 0;
}





