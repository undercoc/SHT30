#include "OLED.h"
#include "Delay.h"

#define OLED_SCK_H()   HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_SET)
#define OLED_SCK_L()   HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET)

#define OLED_MOSI_H()  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_SET)
#define OLED_MOSI_L()  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_RESET)

#define OLED_CS_H()    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_SET)
#define OLED_CS_L()    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_RESET)

#define OLED_DC_H()    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_3, GPIO_PIN_SET)
#define OLED_DC_L()    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_3, GPIO_PIN_RESET)

#define OLED_RES_H()   HAL_GPIO_WritePin(GPIOA, GPIO_PIN_2, GPIO_PIN_SET)
#define OLED_RES_L()   HAL_GPIO_WritePin(GPIOA, GPIO_PIN_2, GPIO_PIN_RESET)

static void OLED_SPI_WriteByte(uint8_t b)   // 模式0：高位先行，SCK上升沿采样
{
    for (uint8_t i = 0; i < 8; i++) {
        (b & 0x80) ? OLED_MOSI_H() : OLED_MOSI_L();
        b <<= 1;
        OLED_SCK_L(); Delay_us(5);
        OLED_SCK_H(); Delay_us(5);
    }
}

static void OLED_WriteCmd(uint8_t c)   { OLED_DC_L(); OLED_CS_L(); OLED_SPI_WriteByte(c); OLED_CS_H(); }
static void OLED_WriteData(uint8_t d)  { OLED_DC_H(); OLED_CS_L(); OLED_SPI_WriteByte(d); OLED_CS_H(); }

void OLED_Init(void)
{
    OLED_RES_L(); Delay_ms(10);        // 复位脉冲，不可省
    OLED_RES_H(); Delay_ms(20);

    OLED_WriteCmd(0xAE);
    OLED_WriteCmd(0xD5); OLED_WriteCmd(0x80);
    OLED_WriteCmd(0xA8); OLED_WriteCmd(0x3F);
    OLED_WriteCmd(0xD3); OLED_WriteCmd(0x00);
    OLED_WriteCmd(0x40);
    OLED_WriteCmd(0x8D); OLED_WriteCmd(0x14);   // ⚠️ 电荷泵，在 App Note 不在正文，漏了永远不亮
    OLED_WriteCmd(0x20); OLED_WriteCmd(0x00);  // 水平寻址
    OLED_WriteCmd(0xA1); OLED_WriteCmd(0xC8);
    OLED_WriteCmd(0xDA); OLED_WriteCmd(0x12);
    OLED_WriteCmd(0x81); OLED_WriteCmd(0xCF);
    OLED_WriteCmd(0xA4); OLED_WriteCmd(0xA6);
    OLED_WriteCmd(0xAF);
}

void OLED_Fill(uint8_t byte)           // 设置窗口后连续写1024字节
{
    OLED_WriteCmd(0x21); OLED_WriteCmd(0); OLED_WriteCmd(127);
    OLED_WriteCmd(0x22); OLED_WriteCmd(0); OLED_WriteCmd(7);
    OLED_DC_H(); OLED_CS_L();
    for (uint16_t i = 0; i < 1024; i++) OLED_SPI_WriteByte(byte);
    OLED_CS_H();
}

void OLED_Clear(void)
{
    OLED_Fill(0x00);
}

static uint8_t OLED_GRAM[8][128];   // 8 页 x 128 列 = 1024 字节

void OLED_ShowPixel(uint8_t x, uint8_t y, uint8_t on)
{
    if (x >= 128 || y >= 64) return;
    uint8_t page = y / 8;
    uint8_t bit  = y % 8;          // D0=顶行，所以 bit 就是 y%8，不用翻转
    if (on) OLED_GRAM[page][x] |=  (1 << bit);
    else    OLED_GRAM[page][x] &= ~(1 << bit);
}

void OLED_Refresh(void)
{
    OLED_WriteCmd(0x21); OLED_WriteCmd(0); OLED_WriteCmd(127);
    OLED_WriteCmd(0x22); OLED_WriteCmd(0); OLED_WriteCmd(7);
    OLED_DC_H(); OLED_CS_L();
    for (uint8_t page = 0; page < 8; page++)
        for (uint8_t x = 0; x < 128; x++)
            OLED_SPI_WriteByte(OLED_GRAM[page][x]);
    OLED_CS_H();
}
