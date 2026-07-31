#include "Led_Interface.h"

static uint16_t *LedAddress;
static uint16_t LedsImage;

static void updateHardware()
{
    *LedAddress = LedsImage;
}
void LedDriver_Create(uint16_t *Address)
{
    LedAddress = Address;
    LedsImage = ALL_LEDS_OFF;
    updateHardware();
}
void LedDriver_Destroy(void)
{
}
void LedDriver_TurnOn(int LedNum)
{
    if (LedNum < 1 || LedNum > 16)
        return;
    LedsImage |= convertLedNumberToBit(LedNum);
    updateHardware();
}
void LedDriver_TurnOff(int LedNum)
{
    if (LedNum < 1 || LedNum > 16)
        return;
    LedsImage &= ~(convertLedNumberToBit(LedNum));
    updateHardware();
}
void LedDriver_TurnAllOn()
{
    LedsImage = ALL_Leds_On;
    updateHardware();
}
void LedDriver_TurnAllOff()
{
    LedsImage = ALL_LEDS_OFF;
    updateHardware();
}

uint8_t LedDriver_IsOn(int LedNum)
{
    if (LedNum < 1 || LedNum > 16)
        return 0;
    return ((LedsImage) >> (LedNum - 1)) & 1;
}
uint8_t LedDriver_IsOff(int LedNum)
{

    return !LedDriver_IsOn(LedNum);
}