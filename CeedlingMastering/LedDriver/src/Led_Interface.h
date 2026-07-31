#include <stdint.h>

void LedDriver_Create(uint16_t*Address);
void LedDriver_Destroy(void);
void LedDriver_TurnOn(int LedNum);
void  LedDriver_TurnOff(int LedNum);
void LedDriver_TurnAllOn();
void LedDriver_TurnAllOff();
uint8_t LedDriver_IsOn(int LedNum);
uint8_t LedDriver_IsOff(int LedNum);
#define convertLedNumberToBit(Lednumber)   (1<<(Lednumber-1))

#define ALL_Leds_On     ~0
#define ALL_LEDS_OFF    0