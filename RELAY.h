#ifndef __RELAY_H
#define __RELAY_H

#include "stm32f10x.h"

#define RELAY_PORT  GPIOB
#define RELAY_PIN   (1 << 5)  // PB5

void RELAY_Init(void);
void RELAY_ON(void);
void RELAY_OFF(void);
uint8_t RELAY_State(void);

#endif