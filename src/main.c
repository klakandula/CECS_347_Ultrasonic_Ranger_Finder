//// main.c
//// Course number:
//// Term: 
//// Project number: 
//// Project description:
//// Team #:
//// Team members: 

//#include "tm4c123gh6pm.h"
//#include "SysTick.h"
//#include "LED.h"
//#include <stdbool.h>
//#include "Ultrasonic_Sensor.h"


//#define HALF_S              4000000
//// function prototypes
//void System_Init(void);

//// Function prototypes
//// External functions from startup.s
//extern void DisableInterrupts(void); // Disable interrupts
//extern void EnableInterrupts(void);  // Enable interrupts
//extern void WaitForInterrupt(void);  // low power mode

//volatile bool swPressed = false;
//volatile uint32_t pressCounter = 0;

//int main(void){	
//  
//	DisableInterrupts();
//	System_Init();
//	EnableInterrupts();
//	LED_Distance_Logic(0);
//  while(1){
//		    if(swPressed){
//        swPressed = false;
//				
//        //busy-wait debounce					
//				for(volatile int i = 0; i < 320000; i++){}
//					
//				pressCounter += 5;
//					if(pressCounter > 80) pressCounter = 0;   // keep 0–80
//						LED_Distance_Logic(pressCounter);
//					}
//	}
//}


//void System_Init(void) {
//	Switch_LED_Init();
//	SysTick_Init(HALF_S);
//}
//	
//void GPIOPortF_Handler(void){
//	GPIO_PORTF_ICR_R = SW1_MASK;      // acknowledge flag		
//	swPressed = true;
//	}


