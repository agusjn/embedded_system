#include "stm32f10x.h"
#include "OLED.h"
#include "SR04.h"
#include "RAIN.h"
#include "UART.h"
#include "RELAY.h"
#include <stdio.h>
#include <string.h>

char rx_cmd[32];


int main(void) {
    OLED_GPIO_Config();
    OLED_Init();
    SR04_Init();
    RAIN_Init();
    UART1_Init();
    RELAY_Init();

    OLED_Clear();
    OLED_DrawString(15, 1, "FLOOD WARNING");
    OLED_DrawString(20, 3, "NHOM 17");
    OLED_Update();
    delay_ms(2000);

    char buf[50];
    uint16_t distance;
    uint8_t is_raining;
    uint8_t danger = 0;

    while (1) {
        distance = SR04_Read();
        is_raining = RAIN_Read();

        
        if (UART1_Available()) {
            UART1_ReadString(rx_cmd, sizeof(rx_cmd));
            if (strcmp(rx_cmd, "RELAY_ON") == 0) {
                RELAY_ON();
               
            } else if (strcmp(rx_cmd, "RELAY_OFF") == 0) {
                RELAY_OFF();
                
            }
        }

        if (distance < 30 && is_raining) {
            RELAY_ON();         
            danger = 1;
        } else if (distance >= 40) {
            danger = 0;
            RELAY_OFF();   
        }

        
        sprintf(buf, "DIST:%d\n", (distance >= 400) ? 999 : distance);
        UART1_SendString(buf);
        sprintf(buf, "RAIN:%s\n", is_raining ? "YES" : "NO");
        UART1_SendString(buf);
        sprintf(buf, "RELAY:%s\n", RELAY_State() ? "ON" : "OFF");
        UART1_SendString(buf);

        
        OLED_Clear();
        OLED_DrawString(10, 0, "FLOOD WARNING");
        sprintf(buf, "DIST: %3d cm", (distance >= 400) ? 999 : distance);
        OLED_DrawString(10, 2, buf);
        OLED_DrawString(10, 3, is_raining ? "RAIN: YES" : "RAIN: NO ");

        if (danger) {
            OLED_DrawString(15, 5, "!! NGAP LUT !!");
            OLED_DrawString(20, 6, "RELAY AUTO ON");
        } else {
            OLED_DrawString(10, 5, "RELAY: ");
            OLED_DrawString(60, 5, RELAY_State() ? "ON " : "OFF");
        }

        OLED_Update();
        delay_ms(500);
    }
}
