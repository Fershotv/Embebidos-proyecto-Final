#include "lcd.h"

void LCD_Pulse(void) {
    LCD_EN = 1;
    __delay_us(5);
    LCD_EN = 0;
    __delay_us(50);
}

void LCD_Send4(unsigned char data) {
    LCD_D4 = (data >> 0) & 1;
    LCD_D5 = (data >> 1) & 1;
    LCD_D6 = (data >> 2) & 1;
    LCD_D7 = (data >> 3) & 1;
    LCD_Pulse();
}

void LCD_Cmd(unsigned char cmd) {
    LCD_RS = 0;
    LCD_Send4(cmd >> 4);
    LCD_Send4(cmd & 0x0F);
    __delay_ms(2);
}

void LCD_Char(char data) {
    LCD_RS = 1;
    LCD_Send4(data >> 4);
    LCD_Send4(data & 0x0F);
}

void LCD_String(const char *str) {
    while(*str) LCD_Char(*str++);
}

void LCD_Set_Cursor(unsigned char r, unsigned char c) {
    const unsigned char pos[4]={0x80,0xC0,0x94,0xD4};
    LCD_Cmd(pos[r-1] + (c-1));
}

void LCD_Init(void) {
    TRISB &= 0b00000011; // RB2..RB7 salidas
    __delay_ms(20);
    LCD_Cmd(0x02);
    LCD_Cmd(0x28);
    LCD_Cmd(0x0C);
    LCD_Cmd(0x06);
    LCD_Cmd(0x01);
    __delay_ms(2);
}
