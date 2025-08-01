#include "w25q16.h"
SPI_HandleTypeDef *hspi_w25q; // SPI句柄指针

void W25Q16_Init(SPI_HandleTypeDef *hspi) {
    hspi_w25q = hspi;
    W25Q_CS_DISABLE(); // 初始化时取消片选
}

// 写使能函数实现
void W25Q16_WriteEnable(void) {
    W25Q_CS_ENABLE();               // 片选使能（拉低CS）
    HAL_SPI_Transmit(hspi_w25q, (uint8_t[]){0x06}, 1, 100); // 发送0x06指令
    W25Q_CS_DISABLE();              // 片选禁用（拉高CS）
}

// 读取设备ID（返回0xEF14表示成功）
uint16_t W25Q16_ReadID(void) {
    uint8_t txBuf[4] = {W25X_DeviceID, 0x00, 0x00, 0x00};
    uint8_t rxBuf[4] = {0};
    W25Q_CS_ENABLE();
    HAL_SPI_TransmitReceive(hspi_w25q, txBuf, rxBuf, 4, 100);
    W25Q_CS_DISABLE();
    return (rxBuf[1] << 8) | rxBuf[2]; // 制造商ID在rxBuf[1]，设备ID在rxBuf[2]
}

// 等待操作完成（检查状态寄存器BUSY位）
void W25Q16_WaitBusy(void) {
    uint8_t status;
    do {
        W25Q_CS_ENABLE();
        HAL_SPI_Transmit(hspi_w25q, (uint8_t[]){W25X_ReadStatusReg}, 1, 10);
        HAL_SPI_Receive(hspi_w25q, &status, 1, 10);
        W25Q_CS_DISABLE();
    } while (status & 0x01); // BIT0为1表示忙
}

// 扇区擦除（4KB）
void W25Q16_SectorErase(uint32_t addr) {
    W25Q16_WriteEnable();
    uint8_t cmd[4] = {
        W25X_SectorErase,
        (addr >> 16) & 0xFF, // 地址高字节
        (addr >> 8) & 0xFF,  // 地址中字节
        addr & 0xFF          // 地址低字节
    };
    W25Q_CS_ENABLE();
    HAL_SPI_Transmit(hspi_w25q, cmd, 4, 100);
    W25Q_CS_DISABLE();
    W25Q16_WaitBusy(); // 等待擦除完成（约100ms）
}

// 页写入（最大256字节，不可跨页）
void W25Q16_PageWrite(uint32_t addr, uint8_t *data, uint16_t len) {
    W25Q16_WriteEnable();
    uint8_t cmd[4] = {
        W25X_PageProgram,
        (addr >> 16) & 0xFF,
        (addr >> 8) & 0xFF,
        addr & 0xFF
    };
    W25Q_CS_ENABLE();
    HAL_SPI_Transmit(hspi_w25q, cmd, 4, 10);
    HAL_SPI_Transmit(hspi_w25q, data, len, 100);
    W25Q_CS_DISABLE();
    W25Q16_WaitBusy();
}

// 读取数据（长度无限制）
void W25Q16_Read(uint32_t addr, uint8_t *buf, uint32_t len) {
    uint8_t cmd[4] = {
        W25X_ReadData,
        (addr >> 16) & 0xFF,
        (addr >> 8) & 0xFF,
        addr & 0xFF
    };
    W25Q_CS_ENABLE();
    HAL_SPI_Transmit(hspi_w25q, cmd, 4, 10);
    HAL_SPI_Receive(hspi_w25q, buf, len, 1000);
    W25Q_CS_DISABLE();
}