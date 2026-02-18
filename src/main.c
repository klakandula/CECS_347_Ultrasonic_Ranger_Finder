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
extern void GPIOPortB_Handler(void);
void PortB_Init(void);
void Delay(void);

volatile bool swPressed = false;
volatile uint32_t pressCounter = 0;

static volatile uint8_t done=0;
static volatile uint32_t distance=0;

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
	
	PortB_Init();
}
	
void GPIOPortF_Handler(void){
	GPIO_PORTF_ICR_R = SW1_MASK;      // acknowledge flag		
	swPressed = true;
	   TriggerPulse_Timer0A();                  // starts pulse, Timer0A ISR ends it

    // debounce
    //for(volatile int i = 0; i < 200000; i++) {}

   // while((GPIO_PORTF_DATA_R & SW1_MASK) == 0) {} // wait release (active low)
  }

void PortB_Init(void){ 
  SYSCTL_RCGC2_R |= SYSCTL_RCGC2_GPIOB;           // 1) activate clock for Port A
	while ((SYSCTL_RCGC2_R&SYSCTL_RCGC2_GPIOB)!=SYSCTL_RCGC2_GPIOB){}; // wait for clock to start
                                    // 2) no need to unlock PA2
  GPIO_PORTB_PCTL_R &= ~0xFF000000; // 3) regular GPIO
  GPIO_PORTB_AMSEL_R &= (uint32_t)~0xC0;      // 4) disable analog function on PA2
  GPIO_PORTB_DIR_R &= ~0x40;        // 5) PB6:echo pin, input
  GPIO_PORTB_DIR_R |= 0x80;         // 5) PB7:trigger pin, output
  GPIO_PORTB_AFSEL_R &= ~0xC0;      // 6) regular port function
  GPIO_PORTB_DEN_R |= 0xC0;         // 7) enable digital port
  GPIO_PORTB_IS_R &= ~0x40;         // PB6 is edge-sensitive
  GPIO_PORTB_IBE_R |= 0x40;         // PB6 is both edges
  GPIO_PORTB_IEV_R &= ~0x40;        // PB6 both edge event
  GPIO_PORTB_ICR_R = 0x40;          // clear flag 6
  GPIO_PORTB_IM_R |= 0x40;          // arm interrupt on PB6
  NVIC_PRI0_R = (NVIC_PRI0_R&0xFFFF1FFF)|0x00006000; // (g) priority 3
  NVIC_EN0_R = 0x00000002;          // (h) enable Port B edge interrupt
}


void GPIOPortB_Handler(void){
	
	if (ECHO_PIN==ECHO_VALUE){  // echo pin rising edge is detected, start timing
		Timer1A_Start();
	}
	else { // echo pin falling edge is detected, end timing and calculate distance.
    // The following code is based on the fact that the HCSR04 ultrasonic sensor 
    // echo pin will always go low after a trigger with bouncing back
    // or after a timeout. The maximum distance can be detected is 400cm.
		// The speed of sound is approximately 340 meters per second,?
		// or ?.0343 c/?S.
    // Distance = (echo pulse width * 0.0343)/2; = ((# of mc)*MC_LEN*SOUND_SPEED)/2
		Timer1A_Stop();
		distance = (uint32_t)(Timer1A_Get()*MC_LEN*SOUND_SPEED)/2;		
		done = 1;
	}
  GPIO_PORTB_ICR_R = 0x40;      // acknowledge flag 6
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
