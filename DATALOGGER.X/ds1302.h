#ifndef DS1302_H
#define DS1302_H

#include <xc.h>
#define _XTAL_FREQ 20000000

#define DS_RST RD3
#define DS_IO  RC4
#define DS_CLK RC5

#define DS_RST_TRIS TRISD3
#define DS_IO_TRIS  TRISC4
#define DS_CLK_TRIS TRISC5

void DS1302_Init(void);
void DS1302_WriteByte(unsigned char cmd, unsigned char data);
unsigned char DS1302_ReadByte(unsigned char cmd);
unsigned char bcd2dec(unsigned char v);

#endif
