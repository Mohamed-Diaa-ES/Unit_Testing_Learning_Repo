#ifndef FAKE_TRACTION_HARDWARE_H
#define FAKE_TRACTION_HARDWARE_H
#include "../../Src/TractionHardware/TractionHardware.h"
#include <stdint.h>




void FakeTractionHardware_Reset();
uint8_t FakeTractionHardware_GetCountOfEnableCalls();
uint8_t FakeTractionHardware_GetCountOfDisableCalls();

#endif