
#include "FakeBrakeHardware.h"
uint8_t BreakHardware_Enable_CallCount = 0;
uint8_t BreakHardware_Disable_CallCount = 0;

void FakeBreakHardware_Reset()
{
    BreakHardware_Enable_CallCount = 0;
    BreakHardware_Disable_CallCount = 0;
}
uint8_t FakeBreakHardware_GetCountOfEnableCalls()
{
return BreakHardware_Enable_CallCount ;
}
uint8_t FakeBreakHardware_GetCountOfDisableCalls()
{
return BreakHardware_Disable_CallCount ;
}
void BrakeHardware_Engage()
{
BreakHardware_Enable_CallCount++;
}
void BrakeHardware_Disgage()
{
BreakHardware_Disable_CallCount++;

}