#include "Led_Interface.h"

static uint16_t*LedAddress;
void LedDriver_Create(uint16_t*Address)
{
    LedAddress=Address;
*Address=0;
}
void LedDriver_Destroy(void)
{

}
void LedDriver_TurnOn(int LedNum)
{
*LedAddress= 1;
}
void  LedDriver_TurnOff(int LedNum)
{
    *LedAddress= 0;
}