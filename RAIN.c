#include "RAIN.h"

void RAIN_Init(void) {
    RCC->APB2ENR |= (1 << 2);
    GPIOA->CRL &= ~(0xF << 0);
    GPIOA->CRL |=  (0x8 << 0);
    GPIOA->ODR |=  (1 << 0);
}

uint8_t RAIN_Read(void) {
    return ((GPIOA->IDR & RAIN_PIN) == 0) ? 1 : 0;
}