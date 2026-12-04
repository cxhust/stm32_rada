#include <string.h>
#include "stdio.h"
#define  uchar   unsigned char
#define N   100
struct ID_SET
{
	uchar id_set;
	char cmd_addr_read[N];
  char cmd_addr_set[N];
  char cmd_zb_reset[N];	
};

void id_set_init(struct ID_SET *p)
{
	p->id_set=001;
	//memset(p->cmd_addr_read, 0, sizeof(p->cmd_addr_read));
	//memset(p->cmd_addr_set, 0, sizeof(p->cmd_addr_set));
	//memset(p->cmd_zb_reset, 0, sizeof(p->cmd_zb_reset));
	//p->cmd_addr_read="ok";
	sprintf(p->cmd_addr_read,"AT+ADDR?\r\n");
	sprintf(p->cmd_addr_set,"AT+ADDR=001000000000\r\n");
	
 }
void id_set_read(struct ID_SET *p)
{
	
 }
