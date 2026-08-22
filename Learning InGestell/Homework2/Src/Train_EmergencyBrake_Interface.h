// #ifndef TRAIN_EMERGENCYBRAKE_H
// #define TRAIN_EMERGENCYBRAKE_H

// #include <stdbool.h>

// /* Exposed state for testing and system monitoring */
typedef enum {
    BRAKE_STATE_UNINITIALIZED,
    BRAKE_STATE_ENGAGED,
    BRAKE_STATE_RELEASED
} BrakeState_t;

// void Train_EmergencyBrake_Init(void);
// void Train_EmergencyBrake_Release(void);
// void Train_EmergencyBrake_Update(void);       /* Polled periodically by the OS/Superloop */
// void Train_EmergencyBrake_ResetSystem(void);  /* Driver's manual reset after emergency */

// BrakeState_t Train_EmergencyBrake_GetState(void);

// #endif /* TRAIN_EMERGENCYBRAKE_H */