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

 

- `ultrasonic_gpio.c / .h`   

  `int Ultra_ReadDistanceCM(void);` — Triggers sensor and computes distance 

- `pll.c / .h`   

  `void PLL_Init(void);` — Sets system clock to 16 Mhz 

- `gpio.c / .h`   

  `void GPIO_Init(void);` — Intialize GPIO pins and interrupt settings 

- `ultrasonic_gpio.c / .h`   

  `int Ultra_ReadDistanceCM(void);` — Triggers sensor and computes distance 

 

 

 

 

--- 

 

### Data Flow 

**REPLACE ME:** Show how data moves through the system from input to output. ASCII diagrams are acceptable. 

 

*Example:* 

``` 

Refer to CECS347 Lecture 1 - Embedded Software Design and Devlopment Process.pptx 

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

**REPLACE ME:** List strengths of this solution. 

 

*Example:* 

- Simpler peripheral configuration 

- Easier to debug 

 

### Tradeoffs 

**REPLACE ME:** List limitations or risks. 

 

*Example:* 

- Less precise timing than hardware capture 

- Higher CPU overhead 

 

--- 

 

## 5. Intended Use  NICK 

Candidate Design  

This solution is proposed as our candidate design and will be our first choice for executing this project 

 

--- 

 

## Solution B — [REPLACE ME: Solution name] 

**REPLACE ME (High-level description):**   

Describe the core idea of this solution in 2–3 sentences. Explain *how* distance is measured and what makes this approach distinct. 

 

*Example:* “This solution measures the ultrasonic echo pulse using GPIO edge interrupts and software timing instead of a hardware capture timer.” 

 

--- 

 

## 1. Hardware Design 

 

### GPIO Pin Assignment 

**REPLACE ME:** List all pins used by the system. Include TRIGGER, ECHO, LEDs, and buttons. State if they are input, output, or interrupt 

 

*Example:* 

- TRIGGER: PB2 (GPIO output) 

 

 

--- 

 

### Peripherals Used 

**REPLACE ME:** Identify MCU peripherals required and briefly state their role. 

 

*Example:* 

- UART0 (distance output) 

 

--- 

 

### External Components 

**REPLACE ME:** List all external hardware connected to the MCU. 

 

*Example:* 

- Voltage divider on ECHO pin 

 

--- 

 

## 2. Software Architecture 

 

### Modules and Interfaces(API) 

**REPLACE ME:** List each software module, its purpose, and at least one public function. 

 

*Example:* 

- `ultrasonic_gpio.c / .h`   

  `int Ultra_ReadDistanceCM(void);` — Triggers sensor and computes distance 

 

--- 

 

### Data Flow 

**REPLACE ME:** Show how data moves through the system from input to output. ASCII diagrams are acceptable. 

 

*Example:* 

``` 

Refer to CECS347 Lecture 1 - Embedded Software Design and Devlopment Process.pptx 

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

Input Edge Time Mode 

Use TAR reg to record exact moment edge edge event occurs 

Timer runs at 16 MHz. Using it with 8 bit prescaler makes it a 24 bit timer. More precise but it is our fallback because option A is what is required for the project. 

--- 

 

## 4. Advantages and Tradeoffs 

 

### Advantages 

**REPLACE ME:** List strengths of this solution. 

 

*Example:* 

- Simpler peripheral configuration 

- Easier to debug 

 

### Tradeoffs 

**REPLACE ME:** List limitations or risks. 

 

*Example:* 

- Less precise timing than hardware capture 

- Higher CPU overhead 

 

--- 

 

## 5. Intended Use NICK 

Fallback option 

 

This solution is proposed as a fallback option in case Option A does not work. 

 

--- 