#ifndef GROUP_ID_READ
#define GROUP_ID_READ
#include "stm32f10x.h"
extern void SW5_Init(void);
extern uint8_t SW5_ReadCode(void);
extern uint8_t SW5_ReadRaw(void);
#endif
