#ifndef __AUTO_SCREEN_H__
#define __AUTO_SCREEN_H__

#include "dclcd.h"

#define AUTO_SCREEN_ID 0x0001

void dlg_auto__notifyscreen(uint16_t screen_id);
void dlg_auto__notifybutton(uint16_t screen_id, uint16_t control_id, uint8_t  state);
void dlg_auto__notifytext(uint16_t screen_id, uint16_t control_id, uint8_t *str);

void dlg_auto__set_fan_speed(uint8_t speed);

#endif
