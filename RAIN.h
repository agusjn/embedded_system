#ifndef __RAIN_H
#define __RAIN_H

#include "stm32f10x.h"

#define RAIN_PIN    (1 << 0)  // PA0

void RAIN_Init(void);
uint8_t RAIN_Read(void);  

#endif