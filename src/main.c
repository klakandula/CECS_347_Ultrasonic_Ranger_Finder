//// main.c
//// Course number:
//// Term: 
//// Project number: 
//// Project description:
//// Team #:
//// Team members: 

#include "tm4c123gh6pm.h"
#include "SysTick.h"
#include "LED.h"
#include <stdbool.h>
#include <stdint.h>
#include "GPTM1A.h"
#include "UART0.h"
#include "Trigger.h"
#include "PLL.h"
#include "Ultrasonic_Sensor.h"


#define TRIGGER_PIN 		(*((volatile unsigned long *)0x40005200))  // PB7 is the trigger pin	
#define TRIGGER_VALUE 	0x80   // trigger at bit 7
#define ECHO_PIN 				(*((volatile unsigned long *)0x40005100))  // PB6 is the echo pin	
#define ECHO_VALUE 			0x40   // trigger at bit 6
#define MC_LEN 					0.0625 // length of one machine cycle in microsecond for 16MHz clock
#define SOUND_SPEED 		0.0343 // centimeter per micro-second

#define HALF_S              4000000
// function prototypes
void System_Init(void);
void UART_Display_Measurement(void);

// Function prototypes
// External functions from startup.s
extern void DisableInterrupts(void); // Disable interrupts
extern void EnableInterrupts(void);  // Enable interrupts
extern void WaitForInterrupt(void);  // low power mode

void Delay(void);

volatile bool swPressed = false;
volatile uint32_t pressCounter = 0;

extern volatile uint8_t done;
extern volatile uint32_t distance;

static volatile uint8_t echo_state = 0;////


int main(void){	
  
	DisableInterrupts();
	System_Init();
	EnableInterrupts();
	LED_Distance_Logic(0);
	Timer1A_Init(); 
	TriggerTimer0A_Init();  
	done = 0;
	distance = 0;
	while(1){
		done = 0;
		//distance = 0;
    UART_Display_Measurement();
		while(!done);
}

}


void System_Init(void) {
	PLL_Init();
	Switch_LED_Init();
	SysTick_Init(HALF_S);
	UART0_Init();
	
	Ultrasonic_Init();
}
	
void GPIOPortF_Handler(void){
	GPIO_PORTF_ICR_R = SW1_MASK;      // acknowledge flag		
	swPressed = true;
	   TriggerPulse_Timer0A();                  // starts pulse, Timer0A ISR ends it

    // debounce
    //for(volatile int i = 0; i < 200000; i++) {}

   // while((GPIO_PORTF_DATA_R & SW1_MASK) == 0) {} // wait release (active low)
  }

	
	
	
	// Takes distance from Ultrasonic 
void UART_Display_Measurement(void) {
   // if((GPIO_PORTF_DATA_R & SW1_MASK) == 0){

        // simple debounce
        
     //   for(volatile int i = 0; i < 320000; i++){}		
					
        LED_Distance_Logic(distance);
				
				if(distance < 2 || distance > 400){
				UART0_OutString((uint8_t *)"The current distance is ");
				UART0_OutString((uint8_t *)" OUT OF RANGE");
				UART0_OutCRLF();					
					
				} else {
				UART0_OutString((uint8_t *)"The current distance is ");
				UART0_OutUDec(distance);
				UART0_OutString((uint8_t *)" cm");
				UART0_OutCRLF();
					
        // simple debounce
        for(volatile int i = 0; i < 320000; i++){}					
				}
		}
