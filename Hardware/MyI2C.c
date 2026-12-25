/* MyI2C.c  软件I2C：PA0=SCL, PA1=SDA，开漏 */
#include "MyI2C.h"
#include "Delay.h"

#define MyI2C_W_SCL(v)  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_0, (v) ? GPIO_PIN_SET : GPIO_PIN_RESET)
#define MyI2C_W_SDA(v)  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1, (v) ? GPIO_PIN_SET : GPIO_PIN_RESET)
#define MyI2C_R_SDA()   HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_1)

/* SHT30 手册 Table 21：100kHz 要求 tLOW>=4.7us，取 5us */
#define I2C_DELAY()  Delay_us(5)

void MyI2C_Init(void)
{
    MyI2C_W_SDA(1);   // 释放总线
    MyI2C_W_SCL(1);
}

void MyI2C_Start(void)
{
    MyI2C_W_SDA(1); MyI2C_W_SCL(1); I2C_DELAY();
    MyI2C_W_SDA(0);                 I2C_DELAY();   // SCL高时SDA下降沿
    MyI2C_W_SCL(0);                 I2C_DELAY();
}

void MyI2C_Stop(void)
{
    MyI2C_W_SDA(0); MyI2C_W_SCL(0); I2C_DELAY();
    MyI2C_W_SCL(1);                 I2C_DELAY();
    MyI2C_W_SDA(1);                 I2C_DELAY();   // SCL高时SDA上升沿
}

uint8_t MyI2C_SendByte(uint8_t Byte)
{
    for (uint8_t i = 0; i < 8; i++)
    {
        MyI2C_W_SDA(Byte & 0x80);      // SCL低时改变 SDA
        Byte <<= 1;
        I2C_DELAY();
        MyI2C_W_SCL(1); I2C_DELAY();   // 从机在 SCL 高采样
        MyI2C_W_SCL(0); I2C_DELAY();
    }
    MyI2C_W_SDA(1);                    // 释放 SDA，交出第 9 个时钟
    MyI2C_W_SCL(1); I2C_DELAY();
    uint8_t ack = MyI2C_R_SDA();       // 0=传感器拉低=ACK
    MyI2C_W_SCL(0); I2C_DELAY();
    return ack;
}

uint8_t MyI2C_ReceiveByte(uint8_t Ack)
{
    uint8_t Byte = 0;

    MyI2C_W_SDA(1);                    // 全程释放，从机驱动 SDA
    for (uint8_t i = 0; i < 8; i++)
    {
        MyI2C_W_SCL(1); I2C_DELAY();
        Byte <<= 1;
        if (MyI2C_R_SDA()) Byte |= 0x01;
        MyI2C_W_SCL(0); I2C_DELAY();
    }
    MyI2C_W_SDA(!Ack);                 // 第 9 个时钟：ACK 或 NACK
    I2C_DELAY();
    MyI2C_W_SCL(1); I2C_DELAY();
    MyI2C_W_SCL(0); I2C_DELAY();
    MyI2C_W_SDA(1);
    return Byte;
}
