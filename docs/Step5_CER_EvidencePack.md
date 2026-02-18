# Step 5 – Integration & End-to-End Testing (CER)

## Overview
All modules were integrated into the full system and validated using end-to-end tests.  
Evidence files are stored in `/evidence/` and linked below.

---

## Claim–Evidence–Reasoning (CER) [Expand As needed]

### Claim 1 (R1)
**Claim:** The system processes valid input end-to-end. Processes a valid measurement request end-to-end (SW1 -> distance → LED + UART output).  
**Evidence:** `/evidence/FullSystem_BLUE_LED.png` 
              `/evidence/FullSystem_RED_LED.png`    
              `/evidence/FullSystem_GREEN_LED.png`    
              `/evidence/FullSystem_Working.mp4`    
**Reasoning:** Logs show successful data flow through all integrated modules. The UART log shows correctly formatted strings (“The current distance is Xcm.” or “OUT OF RANGE.”) after SW1 presses, and the video demonstrates that the displayed LED state remains unchanged between measurements

### Claim 2 (R2)
**Claim:** The system meets response-time requirements from SW1 press to final output update.
**Evidence:** `/evidence/FullSystem_Working.mp4`     
**Reasoning:** Measured latency is below the specified threshold. (SW1 interrupt -> trigger -> echo timing -> computation -> UART print + LED update) appears to be below 0.2 sec and appears as instant. 

### Claim 3 (R3)
**Claim:** The system safely handles out-of-range and invalid echo cases without crashing or producing unsafe LED behavior.
**Evidence:** `/evidence/OutOfRange.mov` 
**Reasoning:** When no valid echo pulse is detected within the defined timeout window, the firmware does not block indefinitely. Instead it returns a safe state and prints “OUT OF RANGE.” This demonstrates robustness and satisfies the requirement that unsafe failures are prevented.

### Claim 4 (R4)
**Claim:** Echo timing method implementation (two solutions) works and is comparable
**Evidence:** `/evidence/filename`  
**Reasoning:** 

---

## Test Matrix (expand as needed)

| Requirement | Test Method | Evidence |
|------------|------------|----------|
| R1 | End-to-end test  | `/evidence/FullSystem_BLUE_LED.png`, |                                                         `/evidence/FullSystem_RED_LED.png`   |  
                          `/evidence/FullSystem_GREEN_LED.png` |   
                          `/evidence/FullSystem_Working.mp4`   |
| R2 | Performance test | `/evidence/FullSystem_Working.mp4`   |
| R3 | Performance test | `/evidence/FullSystem_Working.mp4`   |
| R4 |  | |


---

## Rejected AI Suggestion
**Suggestion:** Remove input validation / timeout handling to improve performance. 
**Reason Rejected:** Removing validation caused unsafe failures (infinite wait when echo is missing, incorrect distance when pulse is noisy), and violated R3 robustness. Evidence logs show the system can hang or output misleading distances without the timeout/validation checks.

---

## Logs Updated
- Decision log updated with rejected optimization.
- AI-use log updated with accepted and rejected suggestions.

---
