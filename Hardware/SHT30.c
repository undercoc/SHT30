/* SHT30.c */
#include "SHT30.h"
#include "MyI2C.h"
#include "Delay.h"
#include "i2c.h"

#define SHT30_ADDR   0x44        // ADDR 接 GND；接 VDD 改 0x45
#define SHT30_CMD    0x2400      // 单次转换，高重复性，无时钟延展

/* 1 = 硬件 I2C1，0 = 软件 MyI2C；两套底层一套上层 */
#define SHT30_USE_HARD_I2C   0

/* CRC-8：poly 0x31 init 0xFF；验证 CRC(0xBE,0xEF) 必须等于 0x92 */
static uint8_t SHT30_CalcCRC(uint8_t *Data, uint8_t Len)
{
    uint8_t crc = 0xFF;
    for (uint8_t i = 0; i < Len; i++)
    {
        crc ^= Data[i];
        for (uint8_t j = 0; j < 8; j++)
            crc = (crc & 0x80) ? (crc << 1) ^ 0x31 : (crc << 1);
    }
    return crc;
}

void SHT30_BusUnlock(void)
{
#if SHT30_USE_HARD_I2C
    GPIO_InitTypeDef g = {0};
    __HAL_RCC_GPIOB_CLK_ENABLE();

    HAL_I2C_DeInit(&hi2c1);                       // 外设复位

    g.Pin = GPIO_PIN_6 | GPIO_PIN_7;              // 9 个 SCL 脉冲
    g.Mode = GPIO_MODE_OUTPUT_OD;
    g.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOB, &g);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6 | GPIO_PIN_7, GPIO_PIN_SET);
    for (uint8_t i = 0; i < 9; i++)
    {
        HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_6);
        Delay_us(5);
    }
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6 | GPIO_PIN_7, GPIO_PIN_SET);
    HAL_Delay(1);

    HAL_I2C_Init(&hi2c1);                         // 重新初始化
#endif
}

uint8_t SHT30_ReadData(float *Temp, float *Humi)
{
    uint8_t buf[6];

#if SHT30_USE_HARD_I2C
    uint8_t cmd[2] = { SHT30_CMD >> 8, SHT30_CMD & 0xFF };

    if (HAL_I2C_Master_Transmit(&hi2c1, SHT30_ADDR << 1, cmd, 2, 100) != HAL_OK)
        return 1;
    Delay_ms(15);                                  // 高重复性最多 15ms
    if (HAL_I2C_Master_Receive(&hi2c1, SHT30_ADDR << 1, buf, 6, 100) != HAL_OK)
        return 2;
#else
    MyI2C_Start();
    if (MyI2C_SendByte(SHT30_ADDR << 1))        return 1;
    MyI2C_SendByte(SHT30_CMD >> 8);
    MyI2C_SendByte(SHT30_CMD & 0xFF);
    MyI2C_Stop();

    Delay_ms(15);

    MyI2C_Start();
    if (MyI2C_SendByte((SHT30_ADDR << 1) | 1))  return 2;
    for (uint8_t i = 0; i < 6; i++)
        buf[i] = MyI2C_ReceiveByte(i < 5 ? 1 : 0);   // 最后一字节 NACK
    MyI2C_Stop();
#endif

    if (SHT30_CalcCRC(&buf[0], 2) != buf[2]) return 3;
    if (SHT30_CalcCRC(&buf[3], 2) != buf[5]) return 3;

    *Temp = -45.0f + 175.0f * ((buf[0] << 8) | buf[1]) / 65535.0f;
    *Humi = 100.0f * ((buf[3] << 8) | buf[4]) / 65535.0f;
    return 0;
}
