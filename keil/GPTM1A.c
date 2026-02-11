#include "tm4c123gh6pm.h"
#include <stdint.h>



void Timer1A_Init(void){
  SYSCTL_RCGCTIMER_R |= 0x02;   // enable Timer0 clock
  while((SYSCTL_RCGCTIMER_R&0x02)==0){}

  TIMER0_CTL_R = 0;            // disable Timer0A during setup
  TIMER0_CFG_R = 0x04;         // 16-bit timer
  TIMER0_TAMR_R = 0x02;        // periodic mode
  TIMER0_TAPR_R = 15;          // prescaler (NON-ZERO requirement met)
  TIMER0_TAILR_R = 0xFFFF;     // max reload
  TIMER0_TAV_R = 0;            // clear timer
}

void Timer1A_Start(void){
  TIMER0_TAV_R = 0;
  TIMER0_CTL_R |= 0x01;        // enable Timer0A
}

void Timer1A_Stop(void){
  TIMER0_CTL_R &= ~0x01;       // disable Timer0A
}

uint32_t Timer1A_Get(void){
  return TIMER0_TAV_R;
}
