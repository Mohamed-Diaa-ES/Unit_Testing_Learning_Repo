#ifndef FAKE_Emergency_HARDWARE_H
#define FAKE_Emergency_HARDWARE_H
#include "../../Src/EmergencySensors/EmergencySensors.h"
#include <stdint.h>

void FakeEmergencyHardware_Reset();
uint8_t FakeEmergencyHardware_returnFalse();
uint8_t FakeEmergencyHardware_returntrue();

#endif