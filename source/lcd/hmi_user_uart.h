#ifndef _USER_UART__
#define _USER_UART__

#define uchar    unsigned char
#define uint8    unsigned char
#define uint16   unsigned short int
#define uint32   unsigned long
#define int16    short int
#define int32    long


void UartInit(uint32 Baudrate);


void  SendChar(uchar t);


#endif
