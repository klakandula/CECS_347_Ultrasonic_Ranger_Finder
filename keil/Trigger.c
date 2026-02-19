// Trigger.c
// Timer0A Initialization Module 
// Robert Caranto
// 2/6/2026
// The purpose of this module is to initialize Timer0A in 16-bit countdown mode to  
// generate 10us pulse for Ultrasonic sensor


#include "tm4c123gh6pm.h"
#include "Trigger.h"


#define TRIG_MASK   0x80   //PB 6
#define TRIG_DATA   GPIO_PORTB_DATA_R
// 10us x 16000000
// 10us @ 16MHz = 160 ticks
#define TRIG_TICKS_10US 160 // 10 micro sec
#define TIMER0A_EN 0x01
#define ZERO 0x00
#define SIXTEEN 0x04
#define IRQ_EN 0x00080000
#define PRI 0x80000000
#define CLR 0x00FFFFFF



void TriggerTimer0A_Init(void){

  //Timer0A
  SYSCTL_RCGCTIMER_R |= TIMER0A_EN;        // enable Timer0 clock
  while((SYSCTL_PRTIMER_R & TIMER0A_EN) == ZERO) {}

  TIMER0_CTL_R  &= ~TIMER0A_EN;            // disable Timer0A
  TIMER0_CFG_R   = SIXTEEN;                // 16-bit mode
  TIMER0_TAMR_R  = TIMER0A_EN;             // one-shot, down-count
  TIMER0_TAPR_R  = ZERO;                   // prescale 0
  TIMER0_ICR_R   = TIMER0A_EN;             // clear timeout
  TIMER0_IMR_R   = TIMER0A_EN;             // arm timeout interrupt

  NVIC_PRI4_R = (NVIC_PRI4_R & CLR) | PRI; // priority
  NVIC_EN0_R |= (IRQ_EN);                  // enable IRQ 19 (Timer0A)
}

void TriggerPulse_Timer0A(void){

  TIMER0_CTL_R &= ~TIMER0A_EN;             // stop timer
  TIMER0_ICR_R  = TIMER0A_EN;              // clear timeout flag
  TIMER0_TAILR_R = TRIG_TICKS_10US - 1;    // load 10us

  TRIG_DATA |= TRIG_MASK;                  // TRIG HIGH (start pulse)
  TIMER0_CTL_R |= TIMER0A_EN;              // start timer
}

// Timer ISR — ends pulse
void Timer0A_Handler(void){
  TIMER0_ICR_R = TIMER0A_EN;               // acknowledge timeout
  TRIG_DATA &= ~TRIG_MASK;                 // TRIG LOW (end pulse)
}


