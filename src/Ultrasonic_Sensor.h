#ifndef ULTRASONIC_SENSOR_H
#define ULTRASONIC_SENSOR_H

#include <stdint.h>

void Ultrasonic_Init(void);

// allow main to read results (minimal change version)
extern volatile uint32_t distance;
extern volatile uint8_t done;

#endif
