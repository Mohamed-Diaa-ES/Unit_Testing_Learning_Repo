#ifndef FAKE_Emergency_HARDWARE_H
#define FAKE_Emergency_HARDWARE_H
#include "../../Src/EmergencySensors/EmergencySensors.h"
#include <stdint.h>

void FakeEmergencyHardware_Reset();
void FakeEmergencyHardware_SetStatePressed();
void FakeEmergencyHardware_SetStateNotPressed();
void FakeEmergencyHardware_SetStateSpeedHigh();

void FakeEmergencyHardware_SetStateNotSpeedLow();

#endif