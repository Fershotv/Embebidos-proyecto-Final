#include "ds1302.h"

void DS1302_Init(void){
    DS_RST_TRIS = 0;
    DS_CLK_TRIS = 0;
    DS_IO_TRIS  = 0;

    DS_RST = 0;
    DS_CLK = 0;
}

void DS1302_WriteByte(unsigned char cmd, unsigned char data){
    unsigned char i;

    DS_RST = 1;

    for(i=0;i<8;i++){
        DS_IO = (cmd >> i) & 1;
        DS_CLK = 1; __delay_us(2);
        DS_CLK = 0; __delay_us(2);
    }

    for(i=0;i<8;i++){
        DS_IO = (data >> i) & 1;
        DS_CLK = 1; __delay_us(2);
        DS_CLK = 0; __delay_us(2);
    }

    DS_RST = 0;
}

unsigned char DS1302_ReadByte(unsigned char cmd){
    unsigned char i,v=0;

    DS_RST = 1;
    DS_IO_TRIS = 0;

    for(i=0;i<8;i++){
        DS_IO = (cmd >> i)&1;
        DS_CLK=1; __delay_us(2);
        DS_CLK=0; __delay_us(2);
    }

    DS_IO_TRIS = 1;

    for(i=0;i<8;i++){
        if(DS_IO) v |= (1<<i);
        DS_CLK=1; __delay_us(2);
        DS_CLK=0; __delay_us(2);
    }

    DS_RST = 0;
    return v;
}

unsigned char bcd2dec(unsigned char v){
    return ((v>>4)*10)+(v&0x0F);
}
