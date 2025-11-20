#include "dht11.h"

unsigned char DHT11_Start(void){
    unsigned char resp = 0;
    DHT_TRIS = 0; DHT_PIN = 0;
    __delay_ms(18);
    DHT_PIN = 1; 
    __delay_us(30);
    DHT_TRIS = 1;

    if(!DHT_PIN){
        __delay_us(80);
        if(DHT_PIN) resp = 1;
        while(DHT_PIN);
    }
    return resp;
}

unsigned char DHT11_Read(void){
    unsigned char i,j,val=0;

    for(j=0;j<8;j++){
        while(!DHT_PIN);
        __delay_us(35);
        if(DHT_PIN) val |= (1<<(7-j));
        while(DHT_PIN);
    }
    return val;
}
