#include "Delay.h"

// 脱机行为与 Debug 一致，不依赖调试器使能任何内核资源
void Delay_us(uint32_t us)
{
    for (volatile uint32_t i = 0; i < us * 8U; i++) { }
}

void Delay_ms(uint32_t ms)
{
    HAL_Delay(ms);
}
