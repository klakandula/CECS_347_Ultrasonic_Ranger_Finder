#include "ultrasonic_sensor.h"
#include "tm4c123gh6pm.h"
#include <stdint.h>
#include <stdbool.h>

static volatile uint32_t echoStart;
static volatile uint32_t echoEnd;
static volatile uint8_t echoDone;

/* Echo pin interrupt handler */
//void GPIOPortB_Handler(void){
//    GPIO_PORTB_IBE_R &= ~0x10;
//		GPIO_PORTB_IEV_R |= 0x10; 

//    if(GPIO_PORTB_DATA_R & 0x10){
//        echoStart = TIMER3_TAR_R;
//    } else {
//        echoEnd = TIMER3_TAR_R;
//        echoDone = 1;
//    }
//}

void Ultrasonic_Init(void){
    SYSCTL_RCGCGPIO_R |= 0x02;
    SYSCTL_RCGCTIMER_R |= 0x0C;

    GPIO_PORTB_DIR_R |= 0x08;
    GPIO_PORTB_DIR_R &= ~0x10;

    GPIO_PORTB_DEN_R |= 0x18;
    GPIO_PORTB_AFSEL_R &= ~0x18;

    GPIO_PORTB_IS_R &= ~0x10;
    GPIO_PORTB_IBE_R |= 0x10;
    GPIO_PORTB_IM_R |= 0x10;

    NVIC_EN0_R |= (1 << 1);

    TIMER3_CTL_R = 0;
    TIMER3_CFG_R = 0x04;
    TIMER3_TAMR_R = 0x02;
    TIMER3_TAPR_R = 8;
    TIMER3_CTL_R |= 0x01;
}

uint32_t Ultrasonic_Measure(void){
    uint32_t timeout = 1600000;

    echoDone = 0;

    GPIO_PORTB_DATA_R &= ~0x08;
    for(int i = 0; i < 10; i++);
    GPIO_PORTB_DATA_R |= 0x08;
    for(int i = 0; i < 160; i++);
    GPIO_PORTB_DATA_R &= ~0x08;

    while(!echoDone && timeout--);

    if(timeout == 0){
        return ULTRASONIC_OUT_OF_RANGE;
    }

    return echoStart - echoEnd;
}
