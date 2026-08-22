#ifndef TRAIN_EMERGENCYBRAKE_H
#define TRAIN_EMERGENCYBRAKE_H

#include <stdint.h>

typedef enum
{
    BRAKE_STATE_UNINITIALIZED,
    BRAKE_STATE_ENGAGED,
    BRAKE_STATE_RELEASED
} BrakeState_t;

void Train_EmergencyBrake_Init();
uint8_t Train_EmergencyBreak_GetState();
void Train_EmergencyBrake_Release();
void temporaryReset(); //for test only

#endif /* TRAIN_EMERGENCYBRAKE_H */