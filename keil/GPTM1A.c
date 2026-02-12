#include "tm4c123gh6pm.h"
#include <stdint.h>



void Timer1A_Init(void){
  SYSCTL_RCGCTIMER_R |= 0x02;   // enable Timer0 clock
  while((SYSCTL_RCGCTIMER_R&0x02)==0){}

  TIMER1_CTL_R = 0;            // disable Timer0A during setup
  TIMER1_CFG_R = 0x04;         // 16-bit timer
  TIMER1_TAMR_R = 0x02;        // periodic mode
  TIMER1_TAPR_R = 15;          // prescaler (NON-ZERO requirement met)
  TIMER1_TAILR_R = 0xFFFF;     // max reload
  TIMER1_TAV_R = 0;            // clear timer
}

void Timer1A_Start(void){
  TIMER1_TAV_R = 0;
  TIMER1_CTL_R |= 0x01;        // enable Timer0A
}

void Timer1A_Stop(void){
  TIMER1_CTL_R &= ~0x01;       // disable Timer0A
}

uint32_t Timer1A_Get(void){
  return TIMER1_TAV_R;
}
