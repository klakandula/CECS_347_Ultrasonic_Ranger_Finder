#include "tm4c123gh6pm.h"
#include "Trigger.h"

void DisableInterrupts(void);
void EnableInterrupts(void);
void WaitForInterrupt(void);

int main(void){
  Trigger_Init(50000, 79);        // visible LED blink

  EnableInterrupts();

  while(1){
    WaitForInterrupt();
  }
}
