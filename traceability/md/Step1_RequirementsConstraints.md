# Step 1 – Requirements & Constraints

| Req ID | Type | Requirement | Spec reference | Implementation (file:function) | Verification (TC IDs) | Evidence path(s) | Status |
|---|---|---|---|---|---|---|---|
| RQ-01 | Functional | Display distance as integer in cm on PC serial terminal | Project 1 spec: distance output requirement |  | SYS-TC-01 |  | Not started |
| RQ-02 | Functional | If distance < 10cm, blink red LED at 2Hz (0.25s on/0.25s off) | Project 1 spec: LED behavior requirement |  | SYS-TC-02 |  | Not started |
| RQ-03 | Functional | If 10cm < distance < 70cm, turn on green LED | Project 1 spec: LED behavior requirement |  | SYS-TC-03 |  | Not started |
| RQ-04 | Functional | If distance > 70cm, turn on blue LED | Project 1 spec: LED behavior requirement |  | SYS-TC-04 |  | Not started |
| RQ-05 | Functional | Each measurement is triggered by SW1 press (one measurement per press) | Project 1 spec: SW1 trigger requirement |  | IT-TC-01 |  | Not started |
| RQ-06 | Functional | Hold last measurement/output until next SW1-triggered measurement | Project 1 spec: hold behavior requirement |  | IT-TC-02 |  | Not started |
| RQ-07 | Functional | UART output supports OUT OF RANGE message | Project 1 spec: UART output examples |  | TC-PRINT-01 |  | Not started |
| RQ-08 | Design | Use PLL to generate 16 MHz system clock | Project 1 spec: PLL 16MHz requirement |  | TC-CLK-01 |  | Not started |
| RQ-09 | Design | Use one GPTM timer in 16-bit countdown mode to generate trigger pulses | Project 1 spec: trigger timer requirement |  | TC-TRIG-01 |  | Not started |
| RQ-10 | Design | Use SysTick with interrupts to control red LED blinking | Project 1 spec: SysTick requirement |  | TC-SYST-01 |  | Not started |
| RQ-11 | Design | Use one GPTM timer with non-zero prescale for echo measurement; implement two solutions and compare performance | Project 1 spec: echo measurement & comparison requirement |  | TC-ECHO-A; TC-ECHO-B; COMP-01 |  | Not started |
| RQ-12 | Design | Design hardware interface between MCU and HC-SR04 (incl. any needed level shifting/voltage divider) | Project 1 spec: hardware interface requirement |  | HW-TC-01 |  | Not started |
| RQ-13 | Design | Use UART0 at 57600 baud | Project 1 spec: UART0 57600 requirement |  | TC-UART-01 |  | Not started |
| CN-01 | Constraint | Do NOT use SysTick to measure echo high pulse | Project 1 spec: prohibited approach |  | CR-01 |  | Not started |
| CN-02 | Constraint | Timer0A 32-bit periodic mode is not allowed | Project 1 spec: prohibited timer mode |  | CR-02 |  | Not started |
| CN-03 | Constraint | Timer1 16-bit periodic mode is not allowed | Project 1 spec: prohibited timer mode |  | CR-03 |  | Not started |
