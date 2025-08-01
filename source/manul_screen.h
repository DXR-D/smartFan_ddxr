#ifndef __MANUL_SCREEN_H__
#define __MANUL_SCREEN_H__

#include "dclcd.h"

#define MANUL_SCREEN_ID 0x0000

void dlg_manul__notifyscreen(uint16_t screen_id);
void dlg_manul__notifybutton(uint16_t screen_id, uint16_t control_id, uint8_t  state);
void dlg_manul__notifytext(uint16_t screen_id, uint16_t control_id, uint8_t *str);
void dlg_manul__notifyslider(uint16_t screen_id, uint16_t control_id, uint32_t value);

#endif
