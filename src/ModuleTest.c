// ModuleTest.c
// Course number:       CECS 347
// Term:                Spring 2026
// Project number:      1
// Project description: Ultrasonic Ranger Finder
// Team #:              1
// Team members:        Karl Lakandula, Robert Caranto, Nick Jasperson, Adrian Martinez
#include "tm4c123gh6pm.h"
#include "SysTick.h"
#include "LED.h"
#include "UART0.h"
#include "Ultrasonic_Sensor.h"
#include <stdbool.h>
#include "PLL.h"
#include "Trigger.h"


// Function Prototypes (external functions from startup.s)
extern void DisableInterrupts(void); // Disable interrupts
extern void EnableInterrupts(void);  // Enable interrupts
extern void WaitForInterrupt(void);  // Go to low power mode while waiting for the next interrupt
void PLL_Module_Test(void);
#define HALF_S              4000000
volatile bool swPressed = false;
volatile uint32_t pressCounter = 0;

// preprocessor directives for module name
// Example:
//#define LED_MODULE_TEST
//#define SW_MODULE_TEST
//#define ULTRASONIC_MODULE_TEST
//#define PLL_MODULE_TEST
#define TRIGGER_MODULE_TEST

// SW Test function
static uint32_t fakeDistance(void)
{
    static uint8_t idx = 0;
    const uint32_t testVals[] = {0, 45, 85}; // red, green, blue

    uint32_t d = testVals[idx];
    idx = (idx + 1) % 3;

    return d;
}


// functions prototypes
void System_Init(void);

// Example:
#if defined(LED_MODULE_TEST)
void LED_Module_Test(void);
#endif

#if defined(SW_MODULE_TEST)
void SW_Module_Test(void);
#endif

#if defined(ULTRASONIC_MODULE_TEST)
void Ultrasonic_Module_Test(void);
#endif

#if defined(TRIGGER_MODULE_TEST)
void Trigger_Module_Test(void);
#endif

//int main(void){
//	System_Init();
//	
//	while(1){
//		// Example:
//		#if defined(LED_MODULE_TEST)
//		LED_Module_Test();
//		#endif
//		//////////////
//		#if defined(SW_MODULE_TEST)
//		SW_Module_Test();
//		#endif
//		///////////////
//		#if defined(ULTRASONIC_MODULE_TEST)
//    Ultrasonic_Module_Test();
//		#endif
//		#if defined(PLL_MODULE_TEST)
//		PLL_Module_Test();
//		#endif
//    		#if defined(TRIGGER_MODULE_TEST)
//    		Trigger_Module_Test();
//    		#endif
//	}
//}

void System_Init(void){
// Example:
	#if defined(LED_MODULE_TEST)
	Switch_LED_Init();
	SysTick_Init(HALF_S);
	#endif
	
	
	//-------------------------------------------------------------------//
	
	#if defined(SW_MODULE_TEST)
	Switch_LED_Init();
	SysTick_Init(HALF_S);
	UART0_Init();
	#endif
	
	//-------------------------------------------------------------------//
	
	#if defined(ULTRASONIC_MODULE_TEST)
  DisableInterrupts();
  Switch_LED_Init();      // RGB LEDs
  SysTick_Init(HALF_S);   // Red LED blinking
  UART0_Init();           // PC terminal output
  Ultrasonic_Init();      // HC-SR04 hardware
  EnableInterrupts();
	#endif
	
	//-------------------------------------------------------------------//
	
	#if defined(PLL_MODULE_TEST)
  #endif
	
  //-------------------------------------------------------------------//
	
	#if defined(TRIGGER_MODULE_TEST)
	TriggerTimer0A_Init();   // sets up PB6 and Timer0A one-shot to end pulse
  EnableInterrupts();
  #endif
	
}

//-------------------------------------------------------------------//
// Example:
#if defined(LED_MODULE_TEST)

void LED_Module_Test(void){
	LED_Distance_Logic(0);   // red blink
  for(int i = 0; i < 1280000; i++){}

  LED_Distance_Logic(45);  // green
  for(int i = 0; i < 1280000; i++){}

  LED_Distance_Logic(85);  // blue
  for(int i = 0; i < 1280000; i++){}
}
#endif

//-------------------------------------------------------------------//
#if defined(SW_MODULE_TEST)

void SW_Module_Test(void) {
    if((GPIO_PORTF_DATA_R & SW1_MASK) == 0){

        // simple debounce
        
        for(volatile int i = 0; i < 320000; i++){}		
					
        uint32_t distance = fakeDistance();
        LED_Distance_Logic(distance);
			
				UART0_OutString((uint8_t *)"The current distance is ");
				UART0_OutUDec(distance);
				UART0_OutString((uint8_t *)" cm");
				UART0_OutCRLF();
					
        // simple debounce
        for(volatile int i = 0; i < 320000; i++){}					
				}
		}
	
#endif

//-------------------------------------------------------------------//		
		
#if defined(ULTRASONIC_MODULE_TEST)

void Ultrasonic_Module_Test(void){
    uint32_t ticks;

    if((GPIO_PORTF_DATA_R & SW1_MASK) == 0){

        for(volatile int i = 0; i < 320000; i++); // debounce

        ticks = Ultrasonic_Measure();

					if(ticks == ULTRASONIC_OUT_OF_RANGE){
							UART0_OutString((uint8_t*)"OUT OF RANGE");
					} else {
							UART0_OutString((uint8_t*)"Echo ticks = ");
							UART0_OutUDec(ticks);
					}
        UART0_OutCRLF();

        for(volatile int i = 0; i < 320000; i++); // debounce
    }
}
#endif

//-------------------------------------------------------------------//

#if defined(TRIGGER_MODULE_TEST)
void Trigger_Module_Test(void){
  if((GPIO_PORTF_DATA_R & SW1_MASK) == 0){

    TriggerPulse_Timer0A();                  // starts pulse, Timer0A ISR ends it

    // debounce
    for(volatile int i = 0; i < 200000; i++) {}

    while((GPIO_PORTF_DATA_R & SW1_MASK) == 0) {} // wait release
  }
}
#endif

//-------------------------------------------------------------------//

#if defined(PLL_MODULE_TEST)
void PLL_Module_Test(void)
{
  PLL_Init();
  Switch_LED_Init();

  while(1){
    LED ^= RED; // toggle LED red
    Delay1s_SysTick(16000000);
  }
}
#endif

//-------------------------------------------------------------------//

void GPIOPortF_Handler(void){
	
	GPIO_PORTF_ICR_R = SW1_MASK;      // acknowledge flag		
	swPressed = true;
	
}
