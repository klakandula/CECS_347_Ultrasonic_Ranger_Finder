#ifndef ULTRASONIC_SENSOR_H
#define ULTRASONIC_SENSOR_H

#include <stdint.h>

#define ULTRASONIC_OUT_OF_RANGE   0xFFFFFFFF

void Ultrasonic_Init(void);
uint32_t Ultrasonic_Measure(void);

#endif