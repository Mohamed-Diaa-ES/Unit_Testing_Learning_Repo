#include "FakeEmergencySensors.h"

static uint8_t PressingState=0;
static uint8_t SpeedState=0;

void FakeEmergencyHardware_Reset()
{
PressingState=0;
SpeedState=0;
}
void FakeEmergencyHardware_SetStatePressed()
{
    
    PressingState=1;
}
void FakeEmergencyHardware_SetStateNotPressed()
{
    PressingState=0;

}
void FakeEmergencyHardware_SetStateSpeedHigh()
{
    
    SpeedState=1;
}
void FakeEmergencyHardware_SetStateNotSpeedLow()
{
    SpeedState=0;

}

uint8_t EmergencySensors_IsPassengerButtonPressed()
{
    return PressingState;
}
uint8_t EmergencySensors_IsOverspeedDetected()
{
return SpeedState;
}
