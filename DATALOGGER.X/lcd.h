#ifndef LCD_H
#define LCD_H

#include <xc.h>
#define _XTAL_FREQ 20000000

// Pines LCD (PORTB)
#define LCD_RS RB2
#define LCD_EN RB3
#define LCD_D4 RB4
#define LCD_D5 RB5
#define LCD_D6 RB6
#define LCD_D7 RB7

void LCD_Init(void);
void LCD_Cmd(unsigned char cmd);
void LCD_Char(char data);
void LCD_String(const char *str);
void LCD_Set_Cursor(unsigned char r, unsigned char c);

#endif
