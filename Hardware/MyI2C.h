/* MyI2C.h */
#ifndef __MYI2C_H
#define __MYI2C_H
#include "main.h"

void MyI2C_Init(void);
void MyI2C_Start(void);
void MyI2C_Stop(void);
uint8_t MyI2C_SendByte(uint8_t Byte);   // 返回 0=收到ACK，1=NACK
uint8_t MyI2C_ReceiveByte(uint8_t Ack); // Ack=1 继续读，0 发 NACK 收尾

#endif
