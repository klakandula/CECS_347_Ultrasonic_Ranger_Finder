  

  

Project 1 – UltraSonic Range Finder 

Robert Caranto, Nick Jasperson, Karl  

Lakandula, Adrian Martinez  

CSULB – Computer Engineering  

 CECS 347  

Dr. Min He  

2/18/2026  

 

 

 

​​Table of Contents  

​ 

​ 

​ 

​ 

​ 

​ 

​ 

​ 

​​ 

  

  

  

  

  

  

  

  

  

  

  

  

  

  

  

  

  

  

Introduction  

  

Objective of the project:  

The goal of this project was to design and implement an embedded system using the TM4C123GH6PM microcontroller and the HC-SR04 Ultrasonic Sensor to measure the distance of the closest obstacle. The measured distance is displayed through UART communication to a PC serial terminal and the onboard RGB LED to visually indicate distance range. This project reinforces previously learned concepts such as GPIO, SysTick timer, edge interrupts, and PLL. New topics include General Purpose Timers (GPTM), Ultrasonic sensor interfacing, and UART communication. 

  

Scope of the System:  

The system performs a single distance measurement when Switch 1 (SW1) is pressed. The measured distance is displayed on a PC terminal (in cm).  

Using the onboard RGB LED: 

Distance < 10 cm → Red LED blinking at 2Hz 

10 cm – 70 cm → Green LED ON 

Distance > 70 cm → Blue LED ON 

Out of Range → Message displayed on UART 

The LED and UART output remain unchanged until SW1 is pressed again. 

  

Applications or use cases:  

Collision avoidance 

Fluid level monitoring 

  

  

 

 

 

 

 

 

  

System Design and Architecture  

  

  

Block Diagram of the System:  

 

 

 

 

 

 

 

 

  

  

  

  

System Components:   

TM4C123GH6PM LaunchPad 

HC-SR04 Ultrasonic Sensor 

1kΩ and 2kΩ resistors (voltage divider for Echo pin) 

Onboard RGB LED 

SW1 Push Button 

Breadboard 

Tera Term 

Jumper wires 

 

 

 

 

Hardware:   

 

The HC-SR04 ultrasonic sensor is connected to the microcontroller with one pin configured as output (Trigger) and one pin configured as input (Echo). Since the Echo pin outputs 5V logic and the TM4C123 operates at 3.3V logic, a voltage divider was used to drop the voltage. The onboard RGB LEDs on Port F are used to indicate distance ranges. Switch 1 (PF4) is configured as an input to initiate each measurement. 

  

Hardware-Software Interaction:  

When SW1 is pressed, the software generates a 10µs trigger pulse using a 16-bit general purpose timer in countdown mode. The ultrasonic sensor emits a sound wave and sets the Echo pin high when the wave returns. 

A second timer measures the width of the Echo high pulse using a Periodic timer mode with edge interrupt 

The measured time is converted into distance (cm) and displayed via UART. The SysTick timer is used exclusively to generate the 2Hz blinking for the red LED when distance is less than 10cm. 

 

Functional Description of each module:  

 

LineFollower  

Module  

Functional Description  

main.c 

Integrates modules into the full system  

ModuleTest.c 

Tests modules from the traceability requirements 

Refer to: RQ-01-RQ-11 

LED.c 

Initialize constants for SW1 (PF4) and onboard RGB LEDs (PF1-3), interrupt, and color based on distance in LED_Distance_Logic() 

UART0.c 

Initialize UART0, set baud rate to 57600, enable FIFO, configure PA1-0 for UART 

PLL.c 

Initialize PLL and configure to 16 MHz clock speed 

Ultrasonic_Sensor.c 

Initialize PB6 (echo pin) and PB7 (trigger pin), edge trigger interrupt for a period timer from GPTM1A.c 

Trigger.c 

Initialize 16-bit Timer 0 in one-shot countdown mode to generate trigger pulses (10us) for sensor  

SysTick.c 

Initialize SysTick timer and interrupt to generate blinking Red LED at a frequency of 2Hz 

GPTM1A.c 

Initialize PB6-7 to be echo and trigger pin for Ultrasonic sensor, initializes Timer1A to measure distance from sensor 

 

 

  

  

Development Steps and Task Assignments  

  

Project Planning and Milestones – First we read through the instructions and figured out what our goal was with each module and six step design. We reviewed the requirements and designed the system deciding how and commparing two different solutions. We made sure to align github branches with project phases.

  

Group 20892, Grouped object 

Development Steps – Project was divided into six steps reflected in the github repository branches. Development steps include:  

Requirements and Constraints 

Develop traceability table with project requirements, specifications, and constraints 

System Design   

branch: Step2-SystemDesign /docs 

Hardware designs for GPIO pins, peripherals, external components 

Software design for each module + API 

Data-flow and Call-graph 

Timing and accuracy considerations 

Decision log 

  

Group 20893, Grouped object 

Testing and Debugging Procedures – Additional steps regarding testing and debugging seen below: 

Module Test and Test Assignment 

Feature Implementation and Task Assignment 

Integration and Full System Test 

Demo, Final Submission & Functionality 

Group 20894, Grouped object 

  

  

• 	Task Assignment Table:  

Team Member  

Role / Responsibility  

Assigned Tasks  

Completion Date  

Robert Caranto  

Develop timer to measure trigger 

 

Code for Trigger and GPTM0A 

2/8  

Nick Jasperson  

Set clock speed, timer to measure echo 

 

 

Code for PLL, GPTM1A 

Pull Request  

2/8  

Karl Lakandula  

LaunchPad peripherals and terminal 

 

AI Use Log  

Code for PortF init, UART, SysTick  

2/7  

Adrian Martinez  

Ultrasonic Sensor  

Code for ultrasonic sensor  

2/6  

  

- Collaboration Tools Used: GitHub Classroom  

  

  

Hardware Design  

  

  

  

 	  

Circuit Connection Table:   

Hardware  

Port Pin  

In/Out  

HC-SR04 Trigger 

PB6 

Out 

HC-SR04 Echo 

PB7 

In 

SW1 

PF4 

In  

  

  

 	  

Bill of Materials:   

Quantity  

Part Number  

Description  

Specification  

2  

TM4C123GH6PM  

Microcontroller  

ARM Cortex-M4, 80Mhz,  

3.3V logic  

1  

HC-SR04 Ultrasonic Sensor 

Ultrasonic Sensor 

5V supply, 2cm–400cm range 

 

1 

1k Resistor 

Voltage Divider  

¼ watt  

1 

2k Resistor 

Voltage Divider 

¼ watt  

1  

Solderless-BB400  

Breadboard  

400-tie solderless  

  

 

 	  

Software Design  

 

  

  

  

  

  

  

  

  

Flowchart:  

 

  

  

Pseudocode/Code Structure:  

 When the onboard button is pressed, the Port F interrupt handler uses general purpose timer 0A to send a 10 us pulse to the trigger pin. Then the ultrasonic sensor triggers and sends its echo signal. This triggers the interrupt on Port B, which uses GPTM1A in periodic count down mode to measure the time that the echo pin stays high. It uses this time to calculate and update a global distance variable. This variable is then used by the LED module to change the behavior of the onboard LED. It is also used within the main module to print the appropriate message to the Tera terminal using UART.
 

Key Functions and Modules:  

 

Ultrasonic Ranger Finder 

Module  

Function/Description  

LEDc  

Initializes Port F to control the onboard LEDs and switch. Implements the LED distance display logic that works with the ultrasonic sensor for distance and SysTick for the blinking behavior. 

PLL.c  

Configures the TM4C123 system clock to operate at 50 MHz using the 400 MHz Phase-Locked Loop and system divider, ensuring accurate timing for peripherals and system operations. 

SysTick.c  

Configures the Cortex-M SysTick timer to generate periodic interrupts that toggle the red LED, enabling non-blocking LED blinking control. 

Trigger.c  

Configures Timer0A in one-shot mode to generate an accurate 10µs trigger pulse on PB6 to initiate ultrasonic distance measurement. 

UART0.c  

Initializes and manages serial communication over UART0, enabling transmission and reception of data between the TM4C123 microcontroller and a PC terminal at 57600 baud. 

GPTM1A.c 

 

Initializes and controls a general-purpose hardware timer used to measure time intervals by starting, stopping, and retrieving the current timer count value. 

Ultrasonic_Sensor.c 

Initializes and controls the HC-SR04 ultrasonic sensor with the use of GPIO interrupts and uses timer 1A to measure the echo pulse duration. As a result, it calculates the distance in centimeters from the sensor to an object. 

Demonstration  

  

Video Link:   

 https://youtu.be/6c-5oy1VDLQ 

  

Conclusion  

  

Summary: 

                  In this project, we were able to implement a step-by-step process of designing, testing, and implementing a system that met the requirements for project 1. The goal was to be able to calculate distance using an ultrasonic sensor, with additional features mentioned in the specifications. We broke up the project into figuring out its requirements and constraints in a traceability table, followed by completing a system design. The design included a data flow and call graph, decision and AI use log, and a hardware design for each component. We followed this by figuring out how to translate our RQs into code and developed module tests for each of these requirements from the traceability table. This included testing SysTick to blink a red light at 2Hz, UART0 though terminal display, LEDs working, ultrasonic sensor, and trigger pulse. We then updated traceability with new evidence paths from these tests.  

                For step 4, we incorporated features and assigned tasks to the members. In step 5, we integrated the modules into the full system and ran end-to-end tests. This then expanded into a Claim-Evidence-Reasoning system we used to further elaborate on the results. We had a test matrix that showcased the traceability in a more sensible format (requirements x test method x evidence link) for these tests. This time, we added an AI solution that was rejected as well to our AI use log. Finally, we demonstrated the full system project and created documentation to support everything that we did.  

      	  

Challenges faced/solutions  

Some challenges we faced were trying to understand the requirements in their entirety, because of a difference in specification between the documentation and verbal communication by the professor. One thing specifically was not knowing exactly what was expected for the module tests, as we incorporated things into the tests that were seen as features, and only needed a simpler test. Another instance was confusion on how to test the trigger pulse, where we were required to either use testing hardware that was not mentioned or another unmentioned method through software. In addition, the tests checked by the professor were a little unclear, but we were able to complete the majority of the tests based on the RQs in the traceability table.  

Another challenge we had was integrating the separate module tests into one working full system. Each of the modules would work on their own, but we had issues getting them to work together. Small errors like timer or pin configuration caused the system to spew garbage out, or improper function calls and variable assigning. Through extensive debugging, we were able to narrow down the potential issues to certain segments of code, like our timer1a being initialized improperly, or swapping the pins for echo and trigger accidentally.  

Key learning outcome 

The biggest thing that we learned in this project was how to use UART. This is the first ime in the embedded systems track that we have looked under the hood of a communication protocol. Another outcome was learning how an ultrasonic sensor worked and how to learn how the device worked and then build the program needed to make it work. A new experience that we had to deal with was treating this project as if we we’re engineers in the industry. We had to do various steps of implementation. We had to create a module test
