#include "manul_screen.h"

#define LOG_TAG "MAN_SCREEN"
#include "elog.h"
#include "app.h"
#include <stdlib.h>
#include "fan.h"

void dlg_manul__notifyscreen(uint16_t screen_id)
{
	if (screen_id != MANUL_SCREEN_ID) {
		return;
	}

	app_set_fan_run_mode(0);

	
	SetTextInt32(MANUL_SCREEN_ID, 4, g_app.manul_fan_speed, 0, 0);
	SetSliderValue(MANUL_SCREEN_ID, 7, g_app.manul_fan_speed);

	if (g_fan.run_state == 1) {
	
		SetTextValue(MANUL_SCREEN_ID, 6, "����");
		// SetTextValue(MANUL_SCREEN_ID, 6, "R");
	} else {
		
		SetTextValue(MANUL_SCREEN_ID, 6, "ֹͣ");
		// SetTextValue(MANUL_SCREEN_ID, 6, "S");
	}
}

void dlg_manul__notifybutton(uint16_t screen_id, uint16_t control_id, uint8_t  state)
{
	if (screen_id != MANUL_SCREEN_ID) {
		return;
	}

	if (control_id == 5) {
		if (state == 1) {
			log_i("dlg_manul button:%d pressed", control_id);

			
			fan_start();
			fan_set_speed(g_app.manul_fan_speed);
			SetTextValue(MANUL_SCREEN_ID, 6, "����");


		} else {
			log_i("dlg_manul button:%d released", control_id);

			
			fan_stop();
			SetTextValue(MANUL_SCREEN_ID, 6, "ֹͣ");
		}
	}

}
void dlg_manul__notifytext(uint16_t screen_id, uint16_t control_id, uint8_t *str)
{
	if (screen_id != MANUL_SCREEN_ID) {
		return;
	}

	
	log_i("dlg_manul__notifytext:%s", str);
	

	int speed = atoi(str);
	if (speed < 0) {
		speed = 0;
	} else if (speed > 100) {
		speed = 100;
	}

	app_set_manul_fan_speed(speed);

}


void dlg_manul__notifyslider(uint16_t screen_id, uint16_t control_id, uint32_t value)
{
	if (screen_id != MANUL_SCREEN_ID) {
		return;
	}

	if (control_id == 7) {
		app_set_manul_fan_speed(value);

		
		SetTextInt32(MANUL_SCREEN_ID, 4, value, 0, 0);	
	}

}

