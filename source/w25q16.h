#ifndef __W25Q16_H
#define __W25Q16_H
#include "stm32f1xx_hal.h"
#include "main.h"
// 设备ID定义（制造商ID 0xEF + 设备ID 0x14）
#define W25Q16_ID  0xEF14

// 指令集
#define W25X_WriteEnable    0x06
#define W25X_ReadStatusReg  0x05
#define W25X_PageProgram    0x02
#define W25X_SectorErase    0x20
#define W25X_ReadData       0x03
#define W25X_DeviceID       0x9F

// 片选控制宏（使用PB12引脚）
#define W25Q_CS_ENABLE()   HAL_GPIO_WritePin(W25Q_CS_GPIO_Port, W25Q_CS_Pin, GPIO_PIN_RESET)
#define W25Q_CS_DISABLE()  HAL_GPIO_WritePin(W25Q_CS_GPIO_Port,W25Q_CS_Pin, GPIO_PIN_SET)

// 函数声明
void W25Q16_Init(SPI_HandleTypeDef *hspi);
uint16_t W25Q16_ReadID(void);
void W25Q16_WriteEnable(void);
uint8_t W25Q16_ReadStatus(void);
void W25Q16_WaitBusy(void);
void W25Q16_SectorErase(uint32_t addr);
void W25Q16_PageWrite(uint32_t addr, uint8_t *data, uint16_t len);
void W25Q16_Read(uint32_t addr, uint8_t *buf, uint32_t len);
#endif
