#ifndef FAKE_Break_HARDWARE_H
#define FAKE_Break_HARDWARE_H
#include "../../Src/BrakeHardware/BrakeHardware.h"
#include <stdint.h>

void FakeBreakHardware_Reset();
uint8_t FakeBreakHardware_GetCountOfEnableCalls();
uint8_t FakeBreakHardware_GetCountOfDisableCalls();

#endif