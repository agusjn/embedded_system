#include "SR04.h"
#include "OLED.h"

void SR04_Init(void) {
    RCC->APB2ENR |= (1 << 2);
    GPIOA->CRL &= ~(0xF << 16);
    GPIOA->CRL |=  (0x1 << 16);
    GPIOA->CRL &= ~(0xF << 20);
    GPIOA->CRL |=  (0x4 << 20);

    RCC->APB1ENR |= (1 << 0);  //enable clock TIM2
    TIM2->PSC = 71;  	//prescale to 
    TIM2->ARR = 0xFFFF; //
    TIM2->CR1 |= (1 << 0);
}

uint16_t SR04_Read(void) {
    TRIG_PORT->BSRR = TRIG_PIN;
    delay_us(10);
    TRIG_PORT->BRR = TRIG_PIN;

    uint32_t timeout = 30000;
    while (!(ECHO_PORT->IDR & ECHO_PIN) && timeout--);
    if (timeout == 0) return 999;

    TIM2->CNT = 0;

    timeout = 30000;
    while ((ECHO_PORT->IDR & ECHO_PIN) && timeout--);
    if (timeout == 0) return 999;

    uint32_t duration = TIM2->CNT;
    uint16_t distance = (uint16_t)(duration / 58);
    return (distance > 400) ? 400 : distance;
}