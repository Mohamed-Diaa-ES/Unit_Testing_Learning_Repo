#include <stdint.h>

void LedDriver_Create(uint16_t*Address);
void LedDriver_Destroy(void);
void LedDriver_TurnOn(int LedNum);
void  LedDriver_TurnOff(int LedNum);