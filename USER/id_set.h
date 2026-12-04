#ifndef  _ID_SET_H
#define  _ID_SET_H
#define N   100
#define  uchar   unsigned char
struct ID_SET
{
	uchar id_set;
	char cmd_addr_read[N];
  char cmd_addr_set[N];
  char cmd_zb_reset[N];	
};
void id_set_init(struct ID_SET *p);
#endif
