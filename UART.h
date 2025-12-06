// UART.h
/*
#ifndef __UART_H
#define __UART_H

#include "stm32f10x.h"

void UART1_Init(void);
void UART1_SendChar(char c);
void UART1_SendString(const char* str);

#endif 

*/
#ifndef __UART_H
#define __UART_H

#include "stm32f10x.h"

#define UART_BUFFER_SIZE 32

void UART1_Init(void);
void UART1_SendChar(char c);
void UART1_SendString(const char* str);
uint8_t UART1_ReadChar(void);           // Ð?c 1 ký t? (blocking)
uint8_t UART1_Available(void);          // Ki?m tra có d? li?u
void UART1_ReadString(char* buf, uint8_t max_len);  // Ð?c chu?i

#endif 