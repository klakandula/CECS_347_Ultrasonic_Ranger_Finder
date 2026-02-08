#include "tm4c123gh6pm.h"
#include <stdint.h>
#include <stdbool.h>
#include "Ultrasonic_Sensor.h"

/* ---------------- Pin Configuration ---------------- */
/* HC-SR04 connected to Port B */
#define TRIG_PIN    (1U << 6)   // PB6
#define ECHO_PIN    (1U << 7)   // PB7

/* ---------------- Timer Selection ---------------- */
/* Timer2A -> Trigger pulse (16-bit periodic countdown)
   Timer3A -> Echo timing (periodic + GPIO edge interrupt)
*/
#define TRIGGER_TIMER_RELOAD  160   // ~10 us @ 16 MHz

/* ---------------- Globals ---------------- */
static volatile uint32_t echoStart = 0;
static volatile uint32_t echoEnd   = 0;
static volatile bool echoDone      = false;

/* ---------------- Initialization ---------------- */
void Ultrasonic_Init(void)
{
    /* Enable clocks */
    SYSCTL_RCGCGPIO_R |= SYSCTL_RCGCGPIO_R1;   // Port B
    SYSCTL_RCGCTIMER_R |= (1U << 2) | (1U << 3); // Timer2, Timer3

    while((SYSCTL_PRGPIO_R & SYSCTL_PRGPIO_R1) == 0){}

    /* -------- GPIO -------- */
    GPIO_PORTB_DIR_R |= TRIG_PIN;      // TRIG output
    GPIO_PORTB_DIR_R &= ~ECHO_PIN;     // ECHO input

    GPIO_PORTB_DEN_R |= (TRIG_PIN | ECHO_PIN);
    GPIO_PORTB_AFSEL_R &= ~(TRIG_PIN | ECHO_PIN);
    GPIO_PORTB_AMSEL_R &= ~(TRIG_PIN | ECHO_PIN);

    /* -------- Trigger Timer (Timer2A) -------- */
    TIMER2_CTL_R = 0;
    TIMER2_CFG_R = 0x04;               // 16-bit timer
    TIMER2_TAMR_R = 0x02;              // periodic, countdown
    TIMER2_TAILR_R = TRIGGER_TIMER_RELOAD;
    TIMER2_CTL_R |= TIMER_CTL_TAEN;

    /* -------- Echo Timer (Timer3A) -------- */
    TIMER3_CTL_R = 0;
    TIMER3_CFG_R = 0x04;               // 16-bit
    TIMER3_TAMR_R = 0x02;              // periodic
    TIMER3_TAPR_R = 8;                 // prescaler (non-zero ?)
    TIMER3_TAILR_R = 0xFFFF;

    TIMER3_CTL_R |= TIMER_CTL_TAEN;

    /* -------- GPIO Interrupt on ECHO (PB7) -------- */
    GPIO_PORTB_IS_R &= ~ECHO_PIN;      // edge sensitive
    GPIO_PORTB_IBE_R &= ~ECHO_PIN;     // single edge
    GPIO_PORTB_IEV_R |= ECHO_PIN;      // rising edge first
    GPIO_PORTB_ICR_R = ECHO_PIN;
    GPIO_PORTB_IM_R |= ECHO_PIN;

    NVIC_EN0_R |= (1U << 1);            // Port B interrupt
}

/* ---------------- Measurement ---------------- */
uint32_t Ultrasonic_Measure(void)
{
    echoDone = false;

    /* Send trigger pulse */
    GPIO_PORTB_DATA_R |= TRIG_PIN;
    TIMER2_ICR_R = TIMER_ICR_TATOCINT;

    while((TIMER2_RIS_R & TIMER_RIS_TATORIS) == 0){}
    GPIO_PORTB_DATA_R &= ~TRIG_PIN;

    /* Wait for echo (timeout protection) */
    uint32_t timeout = 1000000;
    while(!echoDone && timeout--) {}

    if(timeout == 0){
        return ULTRASONIC_OUT_OF_RANGE;
    }

    uint32_t pulseTicks = echoStart - echoEnd;

    /* Convert ticks to microseconds
       prescaler = 8 ? 1 tick = 0.5 us
    */
    uint32_t pulse_us = pulseTicks / 2;

    /* Distance in cm */
    uint32_t distance_cm = pulse_us / 58;

    return distance_cm;
}

/* ---------------- GPIO Port B ISR ---------------- */
void GPIOPortB_Handler(void)
{
    GPIO_PORTB_ICR_R = ECHO_PIN;

    if((GPIO_PORTB_DATA_R & ECHO_PIN) != 0){
        /* Rising edge */
        echoStart = TIMER3_TAR_R;
        GPIO_PORTB_IEV_R &= ~ECHO_PIN;  // switch to falling edge
    } else {
        /* Falling edge */
        echoEnd = TIMER3_TAR_R;
        echoDone = true;
        GPIO_PORTB_IEV_R |= ECHO_PIN;   // restore rising edge
    }
}