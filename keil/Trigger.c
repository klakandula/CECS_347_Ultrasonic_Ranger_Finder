#include "tm4c123gh6pm.h"
#include "Trigger.h"

// TRIG pin PB6
#define TRIG_MASK   0x80
#define TRIG_DATA   GPIO_PORTB_DATA_R
// 10us x 16000000
// 10us @ 16MHz = 160 ticks
#define TRIG_TICKS_10US 160 // 10 micro sec
//#define TRIG_TICKS_10US 4000000UL //.25s for example
#define SW1_MASK 0x10   // PF4


void TriggerTimer0A_Init(void){

  //GPIO PB6
//	SYSCTL_RCGCGPIO_R |= SYSCTL_RCGCGPIO_R1;     	// activate B clock
//		while ((SYSCTL_RCGCGPIO_R&SYSCTL_RCGCGPIO_R1)!=SYSCTL_RCGCGPIO_R1){} // wait for the clock to be ready

//  GPIO_PORTB_DIR_R   |= TRIG_MASK;         // output
//  GPIO_PORTB_DEN_R   |= TRIG_MASK;         // digital enable
//  GPIO_PORTB_AFSEL_R &= ~TRIG_MASK;        // GPIO
//  GPIO_PORTB_AMSEL_R &= ~TRIG_MASK;        // no analog
//  GPIO_PORTB_PCTL_R  &= ~0x0F000000;       // clear PB6 PCTL bits
//  TRIG_DATA          &= ~TRIG_MASK;        // idle LOW

  //Timer0A
  SYSCTL_RCGCTIMER_R |= 0x01;              // enable Timer0 clock
  while((SYSCTL_PRTIMER_R & 0x01) == 0) {}

  TIMER0_CTL_R  &= ~0x01;                  // disable Timer0A
  TIMER0_CFG_R   = 0x04;                   // 16-bit mode
	//TIMER0_CFG_R   = 0x00;                   // 32-bit modefor example purposes
  TIMER0_TAMR_R  = 0x01;                   // one-shot, down-count
  TIMER0_TAPR_R  = 0;                      // prescale 0
  TIMER0_ICR_R   = 0x01;                   // clear timeout
  TIMER0_IMR_R   = 0x01;                   // arm timeout interrupt

  NVIC_PRI4_R = (NVIC_PRI4_R & 0x00FFFFFF) | 0x80000000; // priority
  NVIC_EN0_R |= (1 << 19);                 // enable IRQ 19 (Timer0A)
}

void TriggerPulse_Timer0A(void){

  TIMER0_CTL_R &= ~0x01;                   // stop timer
  TIMER0_ICR_R  = 0x01;                    // clear timeout flag
  TIMER0_TAILR_R = TRIG_TICKS_10US - 1;    // load 10us

  TRIG_DATA |= TRIG_MASK;                  // TRIG HIGH (start pulse)
  TIMER0_CTL_R |= 0x01;                    // start timer
}

// Timer ISR — ends pulse
void Timer0A_Handler(void){
  TIMER0_ICR_R = 0x01;                     // acknowledge timeout
  TRIG_DATA &= ~TRIG_MASK;                 // TRIG LOW (end pulse)
}


