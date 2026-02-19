// GPTM1A.c
// General Purpose Timer 1A Initialization Module 
// Nick Jasperson
// 2/6/2026
// The purpose of this module is to initialize a period countdown timer 
// to measure echo of the Ultrasonic sensor

#include "tm4c123gh6pm.h"
#include <stdint.h>

#define SYSCLK_HZ     16000000U
#define TIMER1_PRESCALE  ((SYSCLK_HZ / 1000000U) - 1U)

#define TIMER1A_ENABLE 0x01;
#define ZERO 0x0
#define PERIODIC_MODE 0x02
#define LOAD_REG_VALUE 0xFFFFFFFFU

void Timer1A_Init(void){
  SYSCTL_RCGCTIMER_R |= (1U << 1);//enable clock
  while((SYSCTL_RCGCTIMER_R & (1U << 1)) == 0) {}

  TIMER1_CTL_R = ZERO;//disable
  TIMER1_CFG_R = ZERO;//32bit
  TIMER1_TAMR_R = PERIODIC_MODE;//periodic count down
  TIMER1_TAPR_R = (uint32_t)TIMER1_PRESCALE;//
  TIMER1_TAILR_R = LOAD_REG_VALUE;
  TIMER1_TAV_R = TIMER1_TAILR_R; 
 
}

void Timer1A_Start(void){
  TIMER1_TAV_R = TIMER1_TAILR_R;
  TIMER1_CTL_R |= TIMER1A_ENABLE;//enable Timer1A
}

void Timer1A_Stop(void){
  TIMER1_CTL_R &= ~TIMER1A_ENABLE;//disable Timer1A
}

uint32_t Timer1A_Get(void){

  uint32_t cur = TIMER1_TAV_R;
  return (uint32_t)(TIMER1_TAILR_R - cur);
}

void Timer1A_Clear(void){
  TIMER1_TAV_R = TIMER1_TAILR_R;
}