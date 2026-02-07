// LED.h
// Header file for the interrupt triggered LED
// Karl Lakandula
// 2/6/2026
// CECS 347 Project 1
// Project description: Ultrasonic Ranger Finder
// Team # 1
// Team Members: Karl Lakandula, Robert Caranto, Nick Jasperson, Adrian Martinez

#ifndef LED_H_
#define LED_H_

#define LED            (*((volatile uint32_t *)0x40025038))
#define SW1            (*((volatile uint32_t *)0x40025040))
	
// functions 
void LED_Distance_Logic(uint32_t distance);
void Switch_LED_Init(void);

// define three LED bit positions
#define RED                 0x02
#define BLUE                0x04
#define GREEN               0x08
#define SW1_MASK            0x10
#define SW1_PCTL            0x000F0000


#include <stdint.h>
#include <stdbool.h>

#endif // LED_H_