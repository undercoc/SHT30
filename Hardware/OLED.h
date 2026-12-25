#ifndef __OLED_H
#define __OLED_H
#include "main.h"
#include <stdint.h>

void OLED_Init(void);
void OLED_Fill(uint8_t byte);
void OLED_Clear(void);

void OLED_ShowPixel(uint8_t x, uint8_t y, uint8_t on);
void OLED_Refresh(void);

#endif
