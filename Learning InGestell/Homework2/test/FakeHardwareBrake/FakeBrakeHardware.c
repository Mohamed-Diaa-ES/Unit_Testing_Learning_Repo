
#include "FakeBrakeHardware.h"
uint8_t BreakHardware_Enable_CallCount = 0;

void FakeBreakHardware_Reset()
{
    BreakHardware_Enable_CallCount = 0;
}
uint8_t FakeBreakHardware_GetCountOfEnableCalls()
{
return BreakHardware_Enable_CallCount ;
}
void BrakeHardware_Engage()
{
BreakHardware_Enable_CallCount++;
}
