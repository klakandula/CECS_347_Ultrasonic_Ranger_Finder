# Step 2 — System Design  

 

**Project:** CECS 347 – [Project 1]  

 

**Purpose:** Template for documenting Solution A+B. Replace all sections marked **REPLACE ME** with your own design details. Short examples are provided to show expected depth and format. 

 

--- 

 

## Solution A — [Periodic timer mode together with edge interrupt] 

This solution measures the ultrasonic echo pulse using GPIO edge interrupts and software timing instead of a hardware capture timer. The timer value is recorded on the rising edge of the echo signal and again on the falling edge. Thus the difference between these two values are used to calculate the distance.  

 

--- 

 

## 1. Hardware Design 

 

### GPIO Pin Assignment 

- TRIGGER: PB2 (GPIO output) 

- ECHO: PB3 (GPIO input, interrupt) 

- SW1: PF4 (GPIO input, interrupt) 

- RED LED: PF1 (GPIO output) 

- BLUE LED: PF2 (GPIO output) 

- GREEN LED: PF3 (GPIO output) 

 

 

 

--- 

 

### Peripherals Used 

- UART0 (Distance output) 

- PLL (System clock) 

- GPTM (Periodic timer mode) 

- SysTick (Control LED blink) 

- GPIO Interrupts (Detect sw1 press) 

 

 

 

 

 

--- 

 

### External Components 

- Voltage divider on ECHO pin 

- HC-SR04 Ultrasonic Sensor 

 

 

 

--- 

 

-Karl 

## 2. Software Architecture 

 

### Modules and Interfaces(API) 

**REPLACE ME:** List each software module, its purpose, and at least one public function. 

 
- `ultrasonic.c�/ .h`�- ultrasonic sensor interface�
� `uint32_t�int�ReadDistanceCM(void);`�� Triggers sensor and computes distance�
- `pll.c�/ .h`�- Configure system clock�
� `void�PLL_Init(void);`���Sets system clock to 16�Mhz�
- `gpio.c�/ .h`��-�Configure�gpio�pins for LEDs, switches, trigger, echo,�intpts�
� `void�GPIO_Init(void);`���Intialize�GPIO pins�and interrupt settings�
- `timer_trigger.c�/ .h`�- generate trigger pulse�
� `void�trigger_pulse(void);`���drive trigger pin high�
- `timer_echo.c�/ .h`�- measure echo pulse�
� `uint32_t_t�echo_pulsewidth(void);` ��return measured echo high pulse�
- `systick.c�/ .h`�- control blinking of�ledontrol��
� `void systick_init(void);`���intialize�systick�with interrupts�
- `uart.c�/ .h`�- generate trigger pulse�
� `void�uart_string(void);`�� send string to pc serial terminal�

 

 

--- 

 

### Data Flow 

Sw1 Press -> Trigger Pulse Generation -> HC-SR04 Sensor -> ECHO high pulse -> GPIO�Rising edge interrupt -> GPIO falling edge interrupt -> Pulse Width calculations�-> Distance Calculation -> LED control logic -> UART0 Output�
``` 

 

--- 

 

### Call Graph 

**REPLACE ME:** Show function-level control flow. Focus on major calls and ISRs. 

 

*Example:* 

``` 

Refer to CECS347 Lecture 1 - Embedded Software Design and Devlopment Process.pptx 

``` 

 

--- 

 

## 3. Timing and Accuracy Considerations NICK 

Edge triggered interupt and period hardware timer 

When the echo pin rises, the interupt captures the current timer value and when it falls, a second interrupt captures the new value. 

Timer runs at 16 MHz, providing sub-microsecond resolution but with interrupt latency. Prescaler can be used to further refine if necessary. 

--- 

 

## 4. Advantages and Tradeoffs 

 

### Advantages 

Easier to understand and debug 

Doesn’t rely on specialized timer capture features 

Periodic over capture mode for timer configuration 

Meets constraints 

 

### Tradeoffs 

Timing accuracy is reduced  

Multiple interrupts can delay handling 

For both rising and falling edge there are two GPIO interrupts 

Complex software 

 

*Example:* 

- Less precise timing than hardware capture 

- Higher CPU overhead 

 

--- 

 

## 5. Intended Use  NICK 

Candidate Design  

This solution is proposed as our candidate design and will be our first choice for executing this project 

 

--- 

 

## Solution B — [Input Edge Time Capture]
This solution measures the ultrasonic echo pulse width using a general purpose timer configured in input edge time capture mode. The hardware automatically stores timestamps on both rising and falling edge of the echo signal


 

--- 

 

## 1. Hardware Design 

 

### GPIO Pin Assignment 
- TRIGGER: PB2 (GPIO output)�
- ECHO: PB3 (GPIO input)�
- SW1: PF4 (GPIO input, interrupt)�
- RED LED: PF1 (GPIO output)�
- BLUE LED: PF2 (GPIO output)�
- GREEN LED: PF3 (GPIO output)�

 

 

--- 

 

### Peripherals Used 

- UART0 (Distance output)�
- PLL (System clock)�
- GPTM (Periodic countdown�timer )�
- GPTM (Edge time capture)�
-�SysTick�(Control LED blink)�
- GPIO Interrupts (Detect sw1 press)�

--- 

 

### External Components 

- Voltage divider on ECHO pin�
- HC-SR04 Ultrasonic Sensor�

--- 

 

## 2. Software Architecture 

 

### Modules and Interfaces(API) 

�
- `ultrasonic.c / .h`�- ultrasonic sensor interface�
� `uint32_t int ReadDistanceCM(void);` � Triggers sensor and computes distance�
- `pll.c / .h`�- Configure system clock�
� `void PLL_Init(void);` � Sets system clock to 16 Mhz�
- `gpio.c / .h`��- Configure gpio pins for LEDs, switches, trigger, echo, intpts�
� `void GPIO_Init(void);` � Intialize GPIO pins and interrupt settings�
- `timer_trigger.c / .h`�- generate trigger pulse�
� `void trigger_pulse(void);` � drive trigger pin high�
- `timer_capture.c / .h`�-input edge time capture�
� `uint32_t_t�capture_pulsewidth(void);` � return measured echo pulse�width�
- `systick.c / .h`�- control blinking of ledontrol��
� `void�systick_init(void);`���intialize�systick�with interrupts�
- `uart.c / .h`�- generate trigger pulse�
� `void uart_string(void);` � send string to pc serial terminal�


--- 

 

### Data Flow 
Sw1 Press -> Trigger Pulse Generation -> HC-SR04 Sensor -> ECHO high pulse -> Time Capture Hardware -> Timestamp�DIfference�-> Distance Calculation -> LED control logic -> UART0 Output�
 

--- 

 

### Call Graph 

**REPLACE ME:** Show function-level control flow. Focus on major calls and ISRs. 

 

*Example:* 

``` 

Refer to CECS347 Lecture 1 - Embedded Software Design and Devlopment Process.pptx 

``` 

 

--- 

 

## 3. Timing and Accuracy Considerations NICK 

Input Edge Time Mode 

Use TAR reg to record exact moment edge edge event occurs 

Timer runs at 16 MHz. Using it with 8 bit prescaler makes it a 24 bit timer. More precise but it is our fallback because option A is what is required for the project. 

--- 

 

## 4. Advantages and Tradeoffs 

 

### Advantages 

Higher accuracy, hardware directly captures timestamps 

Both edges do not need interrupts 

Measurement accuracy remains stable 

Less logging and less shared variables 

Continuous measurements 

 

 

### Tradeoffs 

Input edge time mode requires deeper understanding 

Portability is decreased 

Channels may be needed in multiple locations 

Errors may be harder to detect 

Required deeper understanding with timer hardware

 

*Example:* 

- Less precise timing than hardware capture 

- Higher CPU overhead 

 

--- 

 

## 5. Intended Use NICK 

Fallback option 

 

This solution is proposed as a fallback option in case Option A does not work. 

 

--- 
