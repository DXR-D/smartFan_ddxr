#ifndef _DHT11_H__
#define _DHT11_H__

#include <stdint.h>

//@retval 1 失败 0 成功
uint8_t DHT11_Read_Data(uint8_t *temp,uint8_t *humi);

#endif

