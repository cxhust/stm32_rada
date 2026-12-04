//sys.h
#ifndef    sys_lamp_h
#define    sys_lamp_h

typedef  struct{
                
	              unsigned char   lamp_sw[6];
	              unsigned char   id;
                unsigned char   group_id;
                unsigned char   sensor_state;	
                unsigned char   sensor_id;
	
               }SYS_DATA_TYPE;


#endif
