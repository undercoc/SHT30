#include "OLED.h"
#include "Delay.h"

/* ---------- 引脚 ---------- */
#define OLED_W_SCK(v)  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, (v) ? GPIO_PIN_SET : GPIO_PIN_RESET)
#define OLED_W_MOSI(v) HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, (v) ? GPIO_PIN_SET : GPIO_PIN_RESET)
#define OLED_W_CS(v)   HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, (v) ? GPIO_PIN_SET : GPIO_PIN_RESET)
#define OLED_W_DC(v)   HAL_GPIO_WritePin(GPIOA, GPIO_PIN_3, (v) ? GPIO_PIN_SET : GPIO_PIN_RESET)
#define OLED_W_RES(v)  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_2, (v) ? GPIO_PIN_SET : GPIO_PIN_RESET)

/* ---------- 字节传输：SPI 模式 0，MSB first ---------- */
static void OLED_SendByte(uint8_t Byte)
{
    for (uint8_t i = 0; i < 8; i++)
    {
        OLED_W_MOSI(Byte & 0x80);
        Byte <<= 1;
        OLED_W_SCK(0); Delay_us(10);
        OLED_W_SCK(1); Delay_us(10);
    }
}

static void OLED_WriteCommand(uint8_t Command)
{
    OLED_W_DC(0); OLED_W_CS(0);
    OLED_SendByte(Command);
    OLED_W_CS(1);
}

static void OLED_WriteData(uint8_t Data)
{
    OLED_W_DC(1); OLED_W_CS(0);
    OLED_SendByte(Data);
    OLED_W_CS(1);
}

/* ---------- 初始化（页寻址模式，命令表驱动） ---------- */
void OLED_Init(void)
{
    const uint8_t InitCmd[] = {
        0xAE,
        0xD5, 0x80,
        0xA8, 0x3F,
        0xD3, 0x00,
        0x40,
        0xA1, 0xC8,
        0xDA, 0x12,
        0x81, 0xCF,
        0xD9, 0xF1,
        0x8D, 0x14,        // 电荷泵，不可删
        0x20, 0x02,        // 页寻址模式（字符显示需要）
        0xA4, 0xA6,
        0xAF
    };

    OLED_W_RES(0); Delay_ms(20);
    OLED_W_RES(1); Delay_ms(20);

    for (uint8_t i = 0; i < sizeof(InitCmd); i++)
        OLED_WriteCommand(InitCmd[i]);
}

/* ---------- 光标：页 + 列 ---------- */
void OLED_SetCursor(uint8_t Page, uint8_t X)
{
    OLED_WriteCommand(0xB0 | Page);
    OLED_WriteCommand(0x10 | ((X & 0xF0) >> 4));
    OLED_WriteCommand(0x00 | (X & 0x0F));
}

/* ---------- 整屏填充（页寻址版：逐页连写128字节） ---------- */
void OLED_Fill(uint8_t byte)
{
    for (uint8_t page = 0; page < 8; page++)
    {
        OLED_SetCursor(page, 0);
        OLED_W_DC(1); OLED_W_CS(0);
        for (uint16_t i = 0; i < 128; i++) OLED_SendByte(byte);
        OLED_W_CS(1);
    }
}

void OLED_Clear(void)
{
    OLED_Fill(0x00);
}

/* ---------- 字符与数字（Column 为字符序号 1~16） ---------- */
extern const uint8_t OLED_F8x16[][16];

void OLED_ShowChar(uint8_t Line, uint8_t Column, char Char)
{
    const uint8_t *p = OLED_F8x16[Char - ' '];

    OLED_SetCursor((Line - 1) * 2,     (Column - 1) * 8);
    for (uint8_t i = 0; i < 8; i++)
        OLED_WriteData(p[i * 2]);        // 偶索引=各列高字节=上半页，直接用

    OLED_SetCursor((Line - 1) * 2 + 1, (Column - 1) * 8);
    for (uint8_t i = 0; i < 8; i++)
        OLED_WriteData(p[i * 2 + 1]);    // 奇索引=各列低字节=下半页
}

void OLED_ShowString(uint8_t Line, uint8_t Column, char *String)
{
    while (*String)
    {
        OLED_ShowChar(Line, Column, *String++);
        Column++;
    }
}

void OLED_ShowNum(uint8_t Line, uint8_t Column, uint32_t Number, uint8_t Length)
{
    uint32_t divisor = 1;
    for (uint8_t i = 1; i < Length; i++) divisor *= 10;

    while (Length--)
    {
        OLED_ShowChar(Line, Column++, '0' + (Number / divisor) % 10);
        divisor /= 10;
    }
}
