/* SHT30.h */
#ifndef __SHT30_H
#define __SHT30_H

#include "main.h"

uint8_t SHT30_ReadData(float *Temp, float *Humi);
/* 返回：0 成功；1 写地址无 ACK；2 读地址无 ACK；3 CRC 错 */
/* 上电先调用一次 SHT30_BusUnlock() 清总线（硬 I2C 用） */
void SHT30_BusUnlock(void);

#endif
