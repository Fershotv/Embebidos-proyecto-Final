#include "uart.h"

void UART_Init(void){
    TRISC6 = 0; TRISC7 = 1;
    SPBRG = 31;
    BRGH = 0;
    SYNC = 0;
    SPEN = 1;
    TXEN = 1;
    CREN = 1;
}

void UART_Write(char c){
    while(!TXIF);
    TXREG = c;
}

void UART_WriteStr(const char *s){
    while(*s) UART_Write(*s++);
}
