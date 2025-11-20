#ifndef DHT11_H
#define DHT11_H

#include <xc.h>
#define _XTAL_FREQ 20000000

#define DHT_PIN RD4
#define DHT_TRIS TRISD4

unsigned char DHT11_Start(void);
unsigned char DHT11_Read(void);

#endif
