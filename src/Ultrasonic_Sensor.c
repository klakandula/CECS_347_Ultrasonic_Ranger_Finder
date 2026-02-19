// Ultrasonic_Sensor.c
// Ultrasonic Sensor Initialization Module 
// Adrian Martinez, Nick Jasperson
// 2/3/2026
// The purpose of this module is to use the initialize Ultrasonic sensor to measure the 
// distance of an object using trigger and echo pin



#include "ultrasonic_sensor.h"
#include "GPTM1A.h"
#include "tm4c123gh6pm.h"
#include <stdint.h>
#include <stdbool.h>

#define TRIGGER_MASK 0x80  // PB7
#define ECHO_MASK    0x40  // PB6

#define MC_LEN       0.0625
#define SOUND_SPEED  0.0343

volatile uint32_t distance = 0;
volatile uint8_t done = 0;

void Ultrasonic_Init(void){ 
  SYSCTL_RCGC2_R |= SYSCTL_RCGC2_GPIOB;           
  while ((SYSCTL_RCGC2_R & SYSCTL_RCGC2_GPIOB) != SYSCTL_RCGC2_GPIOB){}

  GPIO_PORTB_PCTL_R &= ~0xFF000000;  
  GPIO_PORTB_AMSEL_R &= ~0xC0;      
  GPIO_PORTB_DIR_R &= ~ECHO_MASK;        // PB6 input
  GPIO_PORTB_DIR_R |= TRIGGER_MASK;      // PB7 output
  GPIO_PORTB_AFSEL_R &= ~0xC0;      
  GPIO_PORTB_DEN_R |= 0xC0;         

  GPIO_PORTB_IS_R &= ~ECHO_MASK;         
  GPIO_PORTB_IBE_R |= ECHO_MASK;         
  GPIO_PORTB_IEV_R &= ~ECHO_MASK;        
  GPIO_PORTB_ICR_R = ECHO_MASK;          
  GPIO_PORTB_IM_R |= ECHO_MASK;          

  NVIC_PRI0_R = (NVIC_PRI0_R & 0xFFFF1FFF) | 0x00006000; 
  NVIC_EN0_R |= 0x00000002;              
}

void GPIOPortB_Handler(void){
	
  if(GPIO_PORTB_DATA_R & ECHO_MASK){  
    Timer1A_Start();
  }
  else { 
    Timer1A_Stop();
    distance = (uint32_t)(Timer1A_Get() * MC_LEN * SOUND_SPEED) / 2;		
    done = 1;
  }

  GPIO_PORTB_ICR_R = ECHO_MASK;      
}


