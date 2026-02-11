#include "tm4c123gh6pm.h"

#include <stdint.h> // C99 data types
#include "Trigger.h"

#define PF2 (*((volatile unsigned long *)0x40025010))

void Trigger_Init(unsigned short period, unsigned char prescale){
  SYSCTL_RCGCTIMER_R |= 0x01;     // enable Timer0 clock
  SYSCTL_RCGCGPIO_R  |= 0x20;     // enable Port F clock
  while((SYSCTL_RCGCGPIO_R & 0x20) == 0){}

  GPIO_PORTF_DIR_R |= 0x04;       // PF2 output
  GPIO_PORTF_AFSEL_R &= ~0x04;
  GPIO_PORTF_DEN_R |= 0x04;
  GPIO_PORTF_AMSEL_R = 0;
  GPIO_PORTF_PCTL_R &= ~0x00000F00;

  TIMER0_CTL_R = 0;               // disable Timer0A
  TIMER0_CFG_R = 0x04;            // 16-bit mode
  TIMER0_TAMR_R = 0x02;           // periodic down-count
  TIMER0_TAILR_R = period - 1;    // reload value
  TIMER0_TAPR_R  = prescale;      // prescaler
  TIMER0_ICR_R = 0x01;            // clear timeout flag
  TIMER0_IMR_R = 0x01;            // enable timeout interrupt

  NVIC_PRI4_R = (NVIC_PRI4_R & 0x00FFFFFF) | 0x80000000;
  NVIC_EN0_R  = 1 << 19;          // enable IRQ 19 (Timer0A)

  TIMER0_CTL_R = 0x01;            // enable Timer0A
}

void Timer0A_Handler(void){
  TIMER0_ICR_R = 0x01;            // acknowledge interrupt
  PF2 ^= 0x04;                    // toggle PF2
}
