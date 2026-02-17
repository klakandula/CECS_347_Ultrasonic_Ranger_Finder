#include "tm4c123gh6pm.h"
#include <stdint.h>

#define SYSCLK_HZ     16000000U
#define TIMER1_PRESCALE  ((SYSCLK_HZ / 1000000U) - 1U)

void Timer1A_Init(void){
  SYSCTL_RCGCTIMER_R |= (1U << 1);   // enable Timer1 clock
  while((SYSCTL_RCGCTIMER_R & (1U << 1)) == 0) {}

  TIMER1_CTL_R = 0x0;          // disable Timer1A during setup
  TIMER1_CFG_R = 0x0;          // 32-bit timer
  TIMER1_TAMR_R = 0x02;        // periodic mode (down-count)
  TIMER1_TAPR_R = (uint32_t)TIMER1_PRESCALE; // prescale so timer input = 1 MHz
  TIMER1_TAILR_R = 0xFFFFFFFFU; // large reload for free-running
  TIMER1_TAV_R = TIMER1_TAILR_R; // set current value to reload (elapsed = 0)
  // Leave timer disabled until Start is called
}

void Timer1A_Start(void){
  // reset current to initial value so elapsed begins at 0
  TIMER1_TAV_R = TIMER1_TAILR_R;
  TIMER1_CTL_R |= 0x01;       // enable Timer1A
}

void Timer1A_Stop(void){
  TIMER1_CTL_R &= ~0x01;      // disable Timer1A
}

uint32_t Timer1A_Get(void){
  // Return elapsed microseconds since Timer1A_Start() was called.
  // Timer is configured as down-counter starting at TAILR.
  uint32_t cur = TIMER1_TAV_R;
  return (uint32_t)(TIMER1_TAILR_R - cur);
}

void Timer1A_Clear(void){
  // Reset elapsed to 0 (doesn't disable)
  TIMER1_TAV_R = TIMER1_TAILR_R;
}