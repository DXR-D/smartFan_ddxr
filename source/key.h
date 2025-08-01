#ifndef KEY_HHHHHH
#define KEY_HHHHHH

#include <stdint.h>


#define KEY1_CODE 0x01
#define KEY2_CODE 0x02

#define KEY_QUDOU_TIMELONG 2

typedef enum {
	KEY_ACTION_DOWN = 0,
	KEY_ACTION_UP = 1,
} key_action_t;

typedef void (*key_callback_t)(key_action_t action, uint8_t key_code);

void key_init(key_callback_t callback);


void key_set_key_callbackfunction(key_callback_t callback);

#endif
