#ifndef __SR04_H
#define __SR04_H

#include "stm32f10x.h"

#define TRIG_PORT   GPIOA
#define TRIG_PIN    (1 << 4)
#define ECHO_PORT   GPIOA
#define ECHO_PIN    (1 << 5)

void SR04_Init(void);
uint16_t SR04_Read(void);  // cm

#endif