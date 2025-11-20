#ifndef UART_H
#define UART_H

#include <xc.h>
#define _XTAL_FREQ 20000000

void UART_Init(void);
void UART_Write(char c);
void UART_WriteStr(const char *s);

#endif
