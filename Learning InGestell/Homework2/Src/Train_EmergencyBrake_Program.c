#include "Train_EmergencyBrake_Interface.h"
#include "BrakeHardware/BrakeHardware.h"
#include "TractionHardware/TractionHardware.h"
#include "EmergencySensors/EmergencySensors.h"
static BrakeState_t CurrentState = BRAKE_STATE_UNINITIALIZED;

void temporaryReset()
{
    CurrentState = BRAKE_STATE_UNINITIALIZED;
} // for unit testing

void Train_EmergencyBrake_Init()
{
    BrakeHardware_Engage();
    TractionHardware_Disable();
    CurrentState = BRAKE_STATE_ENGAGED;
}

uint8_t Train_EmergencyBreak_GetState()
{
    return CurrentState;
}
void Train_EmergencyBrake_Release()
{
    if(CurrentState==BRAKE_STATE_UNINITIALIZED)
    {   
        return;
    }
    TractionHardware_Enable();
    BrakeHardware_Disgage();
    CurrentState=BRAKE_STATE_RELEASED;
}

