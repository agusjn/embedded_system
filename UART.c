#include "UART.h"
#include <string.h>

static char rx_buffer[UART_BUFFER_SIZE];
static uint8_t rx_index = 0;

void UART1_Init(void) {
    // B?t clock
    RCC->APB2ENR |= (1 << 2) | (1 << 14);  // GPIOA, USART1

    // PA9: TX - AF push-pull 50MHz
    GPIOA->CRH &= ~(0xF << 4);
    GPIOA->CRH |=  (0xB << 4);  // 1011

    // PA10: RX - Input floating
    GPIOA->CRH &= ~(0xF << 8);
    GPIOA->CRH |=  (0x4 << 8);  // 0100

     /*=== TÍNH BRR CHO 9600 BAUD @ 72MHz ===
       Công th?c: BRR = f_CK / (16 * Baud)
       BRR = 72,000,000 / (16 * 9600) = 72,000,000 / 153,600 = 468.75
       Phan nguyên: 468 = 0x1D4
       Phan thap phân: 0.75 ? 0.75 * 16 = 12 ? 0xC
       BRR = 0x1D4C
	*/
    
    USART1->BRR = 0x1D4C;  // 9600 baud

    // Enable TX, RX, UART
    USART1->CR1 = (1 << 13) | (1 << 3) | (1 << 2);  // UE, TE, RE
}

void UART1_SendChar(char c) {
    while (!(USART1->SR & (1 << 7)));  // Ð?i TXE
    USART1->DR = c;
}

void UART1_SendString(const char* str) {
    while (*str) UART1_SendChar(*str++);
}

uint8_t UART1_Available(void) {
    return (USART1->SR & (1 << 5));  // RXNE
}

uint8_t UART1_ReadChar(void) {
    while (!UART1_Available());      // Ð?i có d? li?u
    return (uint8_t)USART1->DR;
}

void UART1_ReadString(char* buf, uint8_t max_len) {
    uint8_t i = 0;
    char c;

    while (i < max_len - 1) {
        c = UART1_ReadChar();
        if (c == '\n' || c == '\r') break;
        buf[i++] = c;
    }
    buf[i] = '\0';
} 