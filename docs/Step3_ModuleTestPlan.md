# Step 3 – Module-by-Module Test Plan

## Project
CECS 347 – Project 1: Ultrasonic Range Finder

## Purpose
This document defines the independent test plan for each software module in the Ultrasonic Range Finder project. Each module is tested in isolation using ModuleTest.c prior to full system integration, with a focus on timing accuracy,
sensor robustness, and correct user feedback via LEDs and UART.

---

## Module Overview

| Module Name | Description |
|------------|-------------|
| GPIO_Switch | SW input to trigger distance measurement |
| Ultrasonic_Sensor |  Interfaces with the HC-SR04 ultrasonic sensor to perform distance measurements |
|            |                                |
|             |                              |

---

## Test Environment
- Hardware: TM4C123 LaunchPad
- Clock: __________ MHz
- Tools: Keil, Visual Studio Code
- Observation: Logic Analyzer

---

## Module Test Cases (Add on with same format as needed)

### Module: UART
Only one example module is provided below. Teams are responsible for identifying and testing all other relevant modules in their design.

| Test ID | Input | Expected Output |
|-------|-------|-----------------|
| UART-01 | Distance = 12 cm | "The current distance is 12cm." |


Edge cases:
- UART disabled → no output
- Invalid data → safe formatting

Owner: ________  
Reviewer: ________  
Acceptance: Correct format at 57600 baud

---

## Evidence
Evidence for each module test (logs, screenshots, short videos) is stored in the /evidence folder and named according to the corresponding test ID (e.g., TC-MOD-001_uart_output.txt).

---

