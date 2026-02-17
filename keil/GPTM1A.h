#ifndef GPTM1A_H
#define GPTM1A_H

#include <stdint.h>
void Timer1A_Clear(void);
void SysTick_Init(uint32_t period);
void Timer1A_Init(void);

void Timer1A_Start(void);

void Timer1A_Stop(void);

uint32_t Timer1A_Get(void);



#endif