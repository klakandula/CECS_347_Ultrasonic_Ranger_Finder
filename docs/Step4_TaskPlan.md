---
name: Step 4 – Feature Plan & Task Assignment
about: Issues + roles
labels: step
---

## Deliverables
- [ ] `docs/Step4_TaskPlan.md` committed
- [ ] GitHub Issues created for modules/features

## Checklist
- [ ] Features decomposed into trackable Issues with acceptance criteria
- [ ] Each Issue has an owner + reviewer
- [ ] Integration order defined
- [ ] Decision log started (in doc or separate file)
- [ ] AI-use log started (what used + what verified)

## Links
- Doc link:
- Issue list / board link:

# Step 4 – Feature Plan & Task Assignment

## Feature Checklist

| Feature                | Owner        | Reviewer | GitHub Issue                                                                        |
| ---------------------- | -----        | -------- | ------------                                                                        |
| Systick/PLL            | Nick         | Karl     | https://github.com/CSULB-CECS-Embedded-Systems/cecs347-project-1-team_1/issues/6    |
| UART                   | Karl         | Nick     | https://github.com/CSULB-CECS-Embedded-Systems/cecs347-project-1-team_1/issues/7    |
| LED                    | Karl         | Robert   | https://github.com/CSULB-CECS-Embedded-Systems/cecs347-project-1-team_1/issues/8    |
| GPTM Compare           | Nick/Robert  | Adrian   | https://github.com/CSULB-CECS-Embedded-Systems/cecs347-project-1-team_1/issues/9    |
| Trigger                | Nick/Robert  | Karl     | https://github.com/CSULB-CECS-Embedded-Systems/cecs347-project-1-team_1/issues/10   |
| Ultrasonic Sensor      | Adrian       | Nick     | https://github.com/CSULB-CECS-Embedded-Systems/cecs347-project-1-team_1/issues/12   |

## Integration Order

1. PLL
2. GPIM compare
3. Trigger
4. LED 
5. UART
6. Ultrasonic

## Decision Log

* Using register-level programming for timers and GPIO
* Following reference projects from class materials
* Comparing two timer methods for echo measurement

