#include <stdint.h>

void LedDriver_Create(uint16_t *Led);
void LedDriver_SetOn(uint8_t LedNum);
void LedDriver_SetOff(uint8_t LedNum);
void LedDriver_AllOn();
void LedDriver_AllOff();
uint8_t LedDriver_IsOn(uint8_t ledNum);
uint8_t LedDriver_Isoff(uint8_t ledNum);
