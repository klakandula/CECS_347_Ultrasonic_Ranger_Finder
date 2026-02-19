// LED.c
// Led Initialization Module 
// Karl Lakandula
// 2/6/2026
// The purpose of this module is to show distance information through the onboard LEDs 
// on the LaunchPad. PF1-4

#include "tm4c123gh6pm.h"
#include <stdint.h> // C99 Data Types
#include "LED.h"
#include "SysTick.h"
#include "UART0.h"

// define bit addresses for three onboard LEDs connected to PORTF

#define PORTF_PRI_BITS      0x00E00000
#define PORTF_INT_PRI       5U
#define SYSCTL_RCGC2_F      0x00000020


#define NVIC_EN0_PORTF		  0x40000000  // bit position for PORTF interrupt in NVIC_EN0_R register.



volatile uint8_t blinkRed = 0;

void LED_Distance_Logic(uint32_t distance){
		if(distance < 10){
			blinkRed = 1;
			LED = 0;
		}
		else if(distance <= 70) {
			blinkRed = 0;
			LED = GREEN;
		}
		else {
			blinkRed = 0;
			LED = BLUE;
		}
}



void Switch_LED_Init(void) {
  SYSCTL_RCGC2_R |= SYSCTL_RCGC2_F;     	                                // activate F clock
	while ((SYSCTL_RCGC2_R&SYSCTL_RCGC2_F)!=SYSCTL_RCGC2_F){}               // wait for the clock to be ready
	GPIO_PORTF_LOCK_R   = 0x4C4F434B;
  GPIO_PORTF_DIR_R   &= ~SW1_MASK;                                        // make PF0 in (built-in button)
	GPIO_PORTF_DIR_R   |=(RED|BLUE|GREEN);                                  // RGB are OUTPUTs, DIR = 1
  GPIO_PORTF_AFSEL_R &= ~(SW1_MASK|RED|BLUE|GREEN);                       // disable alt funct on PF1-4
  GPIO_PORTF_DEN_R   |= (SW1_MASK|RED|BLUE|GREEN);                        // enable digital I/O on PF1-4   
	GPIO_PORTF_PUR_R   |= SW1_MASK;
  GPIO_PORTF_PCTL_R  &= ~SW1_PCTL;                                        // configure PF0 as GPIO
  GPIO_PORTF_AMSEL_R &= ~(SW1_MASK|RED|BLUE|GREEN);                       // disable analog functionality on PF
		
	// Switch Interrupt Init
	GPIO_PORTF_IS_R    &= ~SW1_MASK;                                        // is edge-sensitive
  GPIO_PORTF_IBE_R   &= ~SW1_MASK;                                        // is  not both edges
	GPIO_PORTF_IEV_R   &= ~SW1_MASK;                                        // falling edges
  GPIO_PORTF_ICR_R    = SW1_MASK;                                         // clear flag
  GPIO_PORTF_IM_R    |= SW1_MASK;                                         // arm interrupt on 
	NVIC_PRI7_R         = (NVIC_PRI7_R&~PORTF_PRI_BITS)|PORTF_INT_PRI<<21; 
  NVIC_EN0_R         |= NVIC_EN0_PORTF;    
	}

