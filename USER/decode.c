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

void uart_decode_init(struct UART_DECODE *p)
{
	p->group_id=0;
	p->sensor_id=0;
	p->on_off=OFF;
}

void BUFF_Decode(uchar p[],struct UART_DECODE *p1)
{
	
	if(p[25]=='G'&& p[29]=='-'&& p[30]=='S')
	{
		p1->group_id=(p[26]-'0')*100+(p[27]-'0')*10+(p[28]-'0');
		p1->sensor_id=(p[31]-'0')*100+(p[32]-'0')*10+(p[33]-'0');
		if(p[34]=='5'&& p[35]=='5')
		{
			p1->on_off=ON;
		 }
		if(p[34]=='A'&& p[35]=='A')
		{
			p1->on_off=OFF;
		 }
	 }
 }	
void uart_decode_setup(struct UART_DECODE *p)
{
	p->init=uart_decode_init;
	p->decode=BUFF_Decode;
	
	p->init(p);
	
}
struct UART_DECODE  uart_decode;
 
 