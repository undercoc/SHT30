#ifndef __OLED_H
#define __OLED_H

#include "main.h"
#include <stdint.h>

void OLED_Init(void);
void OLED_Clear(void);
void OLED_SetCursor(uint8_t Page, uint8_t X);            // 页0~7，列0~127
void OLED_ShowChar(uint8_t Line, uint8_t Column, char Char);      // 行1~4，列1~16，8x16
void OLED_ShowString(uint8_t Line, uint8_t Column, char *String);
void OLED_ShowNum(uint8_t Line, uint8_t Column, uint32_t Number, uint8_t Length);

#endif
