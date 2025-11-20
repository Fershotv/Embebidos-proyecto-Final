#include <xc.h>
#define _XTAL_FREQ 20000000

#pragma config FOSC = HS
#pragma config WDTE = OFF
#pragma config PWRTE = ON
#pragma config BOREN = ON
#pragma config LVP = OFF
#pragma config CPD = OFF
#pragma config WRT = OFF
#pragma config CP = OFF

#include "lcd.h"
#include "dht11.h"
#include "ds1302.h"
#include "uart.h"

#define MAX_LEC 20

unsigned char temp_buffer[MAX_LEC]={0};
unsigned char idx = 0;

// Función estadística
void calc_stats(unsigned char *arr, unsigned char len,
                unsigned char *prom, unsigned char *min, unsigned char *max) {
    unsigned int sum = 0;
    *min = 255;
    *max = 0;
    for(unsigned char i=0;i<len;i++){
        sum += arr[i];
        if(arr[i] < *min) *min = arr[i];
        if(arr[i] > *max) *max = arr[i];
    }
    *prom = sum / len;
}

void main(void){
    unsigned char sec, min, hour, date, month, year;
    unsigned char RH, T1;
    unsigned char t_prom, t_min, t_max;

    UART_Init();
    LCD_Init();
    DS1302_Init();

    while(1){

        // -------- DHT11 -------------
        if(DHT11_Start()){
            RH = DHT11_Read();
            DHT11_Read(); // decimal humidity (ignorar)
            T1 = DHT11_Read();
            DHT11_Read(); // decimal temp
            DHT11_Read(); // checksum
        } else {
            RH = 0;
            T1 = 0;
        }

        // Guardar temperatura en buffer circular
        temp_buffer[idx] = T1;
        idx++;
        if(idx >= MAX_LEC) idx = 0;

        // Calcular estadísticas de temperatura
        calc_stats(temp_buffer, MAX_LEC, &t_prom, &t_min, &t_max);

        // -------- DS1302 -------------
        sec   = bcd2dec(DS1302_ReadByte(0x81));
        min   = bcd2dec(DS1302_ReadByte(0x83));
        hour  = bcd2dec(DS1302_ReadByte(0x85));
        date  = bcd2dec(DS1302_ReadByte(0x87));
        month = bcd2dec(DS1302_ReadByte(0x89));
        year  = bcd2dec(DS1302_ReadByte(0x8D));

        // -------- LCD Refresh --------
        LCD_Cmd(0x01);
        __delay_ms(2);

        // Línea 1: fecha y hora DD/MM/YY HH:MM:SS
        LCD_Set_Cursor(1,1);
        LCD_Char((date/10)+'0');  LCD_Char((date%10)+'0'); LCD_Char('/');
        LCD_Char((month/10)+'0'); LCD_Char((month%10)+'0'); LCD_Char('/');
        LCD_Char((year/10)+'0');  LCD_Char((year%10)+'0'); LCD_Char(' ');

        LCD_Char((hour/10)+'0'); LCD_Char((hour%10)+'0'); LCD_Char(':');
        LCD_Char((min/10)+'0');  LCD_Char((min%10)+'0');  LCD_Char(':');
        LCD_Char((sec/10)+'0');  LCD_Char((sec%10)+'0');

        // Línea 2: lectura DHT11 T y H
        LCD_Set_Cursor(2,1);
        LCD_String("T:");
        LCD_Char((T1/10)+'0'); LCD_Char((T1%10)+'0'); LCD_String("C ");
        LCD_String("H:");
        LCD_Char((RH/10)+'0'); LCD_Char((RH%10)+'0'); LCD_String("%");

        // Línea 3: temperatura promedio
        LCD_Set_Cursor(3,1);
        LCD_String("T PROM:");
        LCD_Char((t_prom/10)+'0'); LCD_Char((t_prom%10)+'0');

        // Línea 4: temperatura min/max
        LCD_Set_Cursor(4,1);
        LCD_String("T MIN/MAX:");
        LCD_Char((t_min/10)+'0'); LCD_Char((t_min%10)+'0'); LCD_Char('/');
        LCD_Char((t_max/10)+'0'); LCD_Char((t_max%10)+'0');

        // -------- UART CSV -----------
        UART_Write((date/10)+'0'); UART_Write((date%10)+'0'); UART_Write('/');
        UART_Write((month/10)+'0'); UART_Write((month%10)+'0'); UART_Write('/');
        UART_Write((year/10)+'0'); UART_Write((year%10)+'0'); UART_Write(',');

        UART_Write((hour/10)+'0'); UART_Write((hour%10)+'0'); UART_Write(':');
        UART_Write((min/10)+'0');  UART_Write((min%10)+'0'); UART_Write(':');
        UART_Write((sec/10)+'0');  UART_Write((sec%10)+'0'); UART_Write(',');

        UART_Write((T1/10)+'0'); UART_Write((T1%10)+'0'); UART_Write(',');
        UART_Write((RH/10)+'0');  UART_Write((RH%10)+'0'); UART_Write(',');
        UART_Write((t_prom/10)+'0'); UART_Write((t_prom%10)+'0'); UART_Write(',');
        UART_Write((t_min/10)+'0');  UART_Write((t_min%10)+'0'); UART_Write(',');
        UART_Write((t_max/10)+'0');  UART_Write((t_max%10)+'0'); UART_Write('\n');

        __delay_ms(1000);
    }
}
