#ifndef __DATASTORE_H__
#define __DATASTORE_H__
#include <stdint.h>

#define DATASTORE_SAVE_INTERVAL 500

#define DATASTORE_SAVE_ADDR 0

#pragma pack(1)
typedef struct datastore_data_t {
	//-----------------------------------------------
	//存储到Flash参数部分
	//-----------------------------------------------
	uint8_t 			fan_run_mode;//0 手动  1 自动
	uint8_t 			manul_fan_speed;//0~100

	//-----------------------------------------------
} datastore_data_t;
#pragma pack()

void datastore_init(datastore_data_t *data);
void datastore_save(void);

#endif

