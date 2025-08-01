#include "auto_screen.h"
#include "app.h"	
#include "fan.h"


void dlg_auto__set_fan_speed(uint8_t speed)
{

	SetTextInt32(AUTO_SCREEN_ID, 4, speed, 0, 0);
}

void dlg_auto__notifyscreen(uint16_t screen_id)
{
	if (screen_id != AUTO_SCREEN_ID) {
		return;
	}

	app_set_fan_run_mode(1);


	SetTextInt32(AUTO_SCREEN_ID, 4, g_app.auto_fan_speed, 0, 0);
	
	if (g_fan.run_state == 1) {
		SetTextValue(AUTO_SCREEN_ID, 6, "����");

	} else {
		
		SetTextValue(AUTO_SCREEN_ID, 6, "ֹͣ");
	}


}
void dlg_auto__notifybutton(uint16_t screen_id, uint16_t control_id, uint8_t  state)
{

}
void dlg_auto__notifytext(uint16_t screen_id, uint16_t control_id, uint8_t *str)
{
	
}
