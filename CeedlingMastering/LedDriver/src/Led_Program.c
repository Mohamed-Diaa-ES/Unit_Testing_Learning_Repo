#include "Led_Interface.h"

uint16_t *LedReg;
void LedDriver_Create(uint16_t *Led)
{
    LedReg = Led;
    *LedReg = 0;
}
void LedDriver_SetOn(uint8_t LedNum)
{
    *LedReg |= 1 << (LedNum - 1);
}
void LedDriver_SetOff(uint8_t LedNum)
{
    *LedReg &= ~(1 << (LedNum - 1));
}
void LedDriver_AllOn()
{
    *LedReg = ~0;
}
void LedDriver_AllOff()
{
    *LedReg=0;
}
uint8_t LedDriver_IsOn(uint8_t ledNum)
{
    return *LedReg>>(ledNum-1)&1;
}
uint8_t LedDriver_Isoff(uint8_t ledNum)
{
    return !(*LedReg>>(ledNum-1)&1);
}