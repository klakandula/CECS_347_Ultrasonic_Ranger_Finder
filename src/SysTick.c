// SysTick.c
// SysTick Initialization Module 
// Karl Lakandula
// 2/6/2026
// The purpose of this module is to use the SysTick interrupt to control the 
// blinking of the red LED

#include "tm4c123gh6pm.h"
#include <stdint.h> // C99 data types
#include "LED.h"
#include "SysTick.h"
#include "UART0.h"


#define NVIC_PRIx_P_FIELD_MASK  0x1FFFFFFF                                              // SysTick priority field mask
#define NVIC_PRIx_P_PRI3_2      0x40000000                                              // priority level 2 



extern volatile uint8_t blinkRed;


void SysTick_Init(uint32_t period){
	NVIC_ST_CTRL_R    = 0;                                                                 // disable SysTick during setup
  NVIC_ST_RELOAD_R  = period-1;												        													 // reload value: if period = 4
  NVIC_ST_CURRENT_R = 0;                                                                 // any write to current clears it
  NVIC_SYS_PRI3_R   = (NVIC_SYS_PRI3_R&NVIC_PRIx_P_FIELD_MASK)|NVIC_PRIx_P_PRI3_2;       // priority 2
  NVIC_ST_CTRL_R   |= NVIC_ST_CTRL_CLK_SRC|NVIC_ST_CTRL_INTEN|NVIC_ST_CTRL_ENABLE;       // enable SysTick with core clock and interrupts
}

// SysTick ISR
void SysTick_Handler(void){
	if(blinkRed){
	LED ^= RED;
	}
}

