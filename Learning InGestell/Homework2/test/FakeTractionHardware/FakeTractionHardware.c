#include "FakeTractionHardware.h"

uint8_t TractionHardware_Enable_CallCount = 0;
uint8_t TractionHardware_Disable_CallCount = 0;

void FakeTractionHardware_Reset()
{
    TractionHardware_Disable_CallCount = 0;
    TractionHardware_Enable_CallCount = 0;
}
uint8_t FakeTractionHardware_GetCountOfEnableCalls()
{
    return TractionHardware_Enable_CallCount;
}
uint8_t FakeTractionHardware_GetCountOfDisableCalls()
{
    return TractionHardware_Disable_CallCount;
}
void TractionHardware_Enable(void)
{
    TractionHardware_Enable_CallCount++;
}
void TractionHardware_Disable(void)
{
    TractionHardware_Disable_CallCount++;
}