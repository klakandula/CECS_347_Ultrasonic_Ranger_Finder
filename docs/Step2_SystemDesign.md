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

 

## 3. Timing and Accuracy Considerations 

**REPLACE ME:** Explain how timing is measured, clock sources used, and expected accuracy. 

 

*Example:* “SysTick runs at 16 MHz, providing sub-microsecond resolution but with interrupt latency.” 

 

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

 

## 5. Intended Use 

**REPLACE ME:** State whether this is a candidate design, fallback option, or comparison alternative. 

 

*Example:* “This solution is proposed as an alternative design to be compared against a hardware timer-based approach.” 

 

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

 

## 3. Timing and Accuracy Considerations 

**REPLACE ME:** Explain how timing is measured, clock sources used, and expected accuracy. 

 

*Example:* “SysTick runs at 16 MHz, providing sub-microsecond resolution but with interrupt latency.” 

 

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

 

## 5. Intended Use 

**REPLACE ME:** State whether this is a candidate design, fallback option, or comparison alternative. 

 

*Example:* “This solution is proposed as an alternative design to be compared against a hardware timer-based approach.” 

 

---