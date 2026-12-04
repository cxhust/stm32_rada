#ifndef  _DECODE_H
#define  _DECODE_H
#define uchar   unsigned char
#define ON    0xff
#define OFF   0x00

struct UART_DECODE{
uchar group_id;
uchar sensor_id;
uchar on_off;
void (*decode)(uchar p[],struct UART_DECODE *p1);
void (*init)(struct UART_DECODE *p);
};
void uart_decode_setup(struct UART_DECODE *p);//¹¹Ôìº¯Êý
extern struct UART_DECODE  uart_decode;

#endif