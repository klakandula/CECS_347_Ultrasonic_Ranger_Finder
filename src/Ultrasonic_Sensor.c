#include "ultrasonic_sensor.h"
#include "tm4c123gh6pm.h"
#include <stdint.h>
#include <stdbool.h>

static volatile uint32_t echoStart;
static volatile uint32_t echoEnd;
static volatile uint8_t echoDone;



#define TRIGGER_MASK 0x80  // PB7
#define ECHO_MASK    0x40  // PB6

void Ultrasonic_Init(void){

    SYSCTL_RCGCGPIO_R |= SYSCTL_RCGCGPIO_R1;
    while((SYSCTL_PRGPIO_R & SYSCTL_PRGPIO_R1) == 0) {}

    GPIO_PORTB_DIR_R |= TRIGGER_MASK;
    GPIO_PORTB_DIR_R &= ~ECHO_MASK;

    GPIO_PORTB_AFSEL_R &= ~(TRIGGER_MASK | ECHO_MASK);
    GPIO_PORTB_AMSEL_R &= ~(TRIGGER_MASK | ECHO_MASK);

    GPIO_PORTB_DEN_R |= (TRIGGER_MASK | ECHO_MASK);

    GPIO_PORTB_IS_R  &= ~ECHO_MASK;   // edge-sensitive
    GPIO_PORTB_IBE_R |=  ECHO_MASK;   // both edges
    GPIO_PORTB_ICR_R  =  ECHO_MASK;   // clear flag
    GPIO_PORTB_IM_R  &= ~ECHO_MASK;   // start DISABLED (arm later)

    NVIC_EN0_R |= (1 << 1);
}



