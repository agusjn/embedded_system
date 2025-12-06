#include "RELAY.h"

void RELAY_Init(void) {
    RCC->APB2ENR |= (1 << 3);           
    GPIOB->CRL &= ~(0xF << 20);         
    GPIOB->CRL |=  (0x3 << 20);         
    RELAY_OFF();                        
}

void RELAY_ON(void) {
    GPIOB->ODR |= RELAY_PIN;            
}

void RELAY_OFF(void) {
    GPIOB->ODR &= ~RELAY_PIN;           
}

uint8_t RELAY_State(void) {
    return (GPIOB->ODR & RELAY_PIN) ? 1 : 0;
}