#ifndef __UART_RX_H
#define __UART_RX_H

#define TRUE   1
#define FALSE  0

#define RX_BUFFER_SIZE  256

/* 前向声明：类的类型名 */
typedef struct UartRx UartRx;

/* 类结构体：数据成员 + 成员函数指针 */
struct UartRx
{
    /* ---------- 数据成员 ---------- */
    unsigned char          buf[RX_BUFFER_SIZE];  /* 接收缓冲区       */
    unsigned int  index;                /* 写入位置         */
    unsigned char complete;             /* 接收完成标志     */
    unsigned char overflow;             /* 溢出标志         */

    /* ---------- 成员函数（函数指针） ---------- */
    void  (*init)  (UartRx *self);              /* 构造/初始化 */
    void  (*handler)(UartRx *self, char data);  /* 接收一个字节 */
    char *(*getString)(UartRx *self);           /* 取字符串     */
    void  (*reset) (UartRx *self);              /* 复位         */
};

/* 构造函数：返回一个初始化好的对象 */
void UartRx_Create(UartRx *self);

extern UartRx uart1;                    /* 相当于“声明一个对象” */

extern int uart_class_test(void);

#endif