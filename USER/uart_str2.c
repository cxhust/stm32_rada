#include "uart_str.h"
#include <string.h>
//#include "uart_rx.h"

/* ---------- 成员函数实现 ---------- */

static void UartRx_init(UartRx *self)
{
    memset(self->buf, 0, sizeof(self->buf));
    self->index    = 0;
    self->complete = FALSE;
    self->overflow = FALSE;
}

static void UartRx_handler(UartRx *self, char data)
{
    if (self->complete)                 /* 上一帧未处理 */
    {
        return;
    }

    if (data == '\n')                   /* 换行 → 一帧结束 */
    {
        self->buf[self->index] = '\0';
        self->complete = TRUE;
        return;
    }

    if (data == '\r')                   /* 忽略回车 */
    {
        return;
    }

    if (self->index < (RX_BUFFER_SIZE - 1))
    {
        self->buf[self->index++] = data;
    }
    else
    {
        self->overflow = TRUE;
        self->index    = 0;
    }
}

static char *UartRx_getString(UartRx *self)
{
    return self->buf;
}

static void UartRx_reset(UartRx *self)
{
    self->index    = 0;
    self->complete = FALSE;
    self->overflow = FALSE;
    memset(self->buf, 0, sizeof(self->buf));
}

/* ---------- 构造函数：绑定成员函数 ---------- */
void UartRx_Create(UartRx *self)
{
    self->init      = UartRx_init;
    self->handler   = UartRx_handler;
    self->getString = UartRx_getString;
    self->reset     = UartRx_reset;

    self->init(self);           /* 调用初始化 */
}

UartRx uart1;                    /* 相当于“声明一个对象” */

//#include <stdio.h>
//#include "uart_rx.h"

int uart_class_test(void)
{
    //UartRx uart1;                    /* 相当于“声明一个对象” */
     char *test = "Hello\r\n";
     char *p = test;
    	
	   UartRx_Create(&uart1);           /* 相当于“构造对象” */ 

    while (*p)
    {
        uart1.handler(&uart1, *p++); /* 调用“成员函数”，显式传 self */

        if (uart1.complete == TRUE)
        {
           // printf("收到一帧: %s\n", uart1.getString(&uart1));
            uart1.reset(&uart1);
        }
    }
    return 0;
}


