#include "../Unity/unity.h"
#include "../Src/Train_EmergencyBrake_Interface.h"
#include "../Src/EmergencySensors/EmergencySensors.h"
#include "FakeHardwareBrake/FakeBrakeHardware.h"
#include "FakeTractionHardware/FakeTractionHardware.h"
#include "FakeEmergencySensors/FakeEmergencySensors.h"
#include <stdio.h>
#include <string.h>
/**========================START-TESTING THE FAKES================================= */

void setUp()
{
    FakeTractionHardware_Reset();
    FakeEmergencyHardware_Reset();
    FakeBreakHardware_Reset();
    temporaryReset();
}

void tearDown()
{
}

void test_TractionHardware_Enable_ShouldIncreaseCount()
{
    TractionHardware_Enable();

    TEST_ASSERT_EQUAL_UINT8(1, FakeTractionHardware_GetCountOfEnableCalls());
    TEST_ASSERT_EQUAL_UINT8(0, FakeTractionHardware_GetCountOfDisableCalls());
}
void test_TractionHardware_Disable_ShouldIncreaseCount()
{
    TractionHardware_Disable();

    TEST_ASSERT_EQUAL_UINT8(0, FakeTractionHardware_GetCountOfEnableCalls());
    TEST_ASSERT_EQUAL_UINT8(1, FakeTractionHardware_GetCountOfDisableCalls());
}
void test_FakeTractionHardware_Reset()
{

    TEST_ASSERT_EQUAL_UINT8(0, FakeTractionHardware_GetCountOfEnableCalls());
    TEST_ASSERT_EQUAL_UINT8(0, FakeTractionHardware_GetCountOfDisableCalls());
}

void test_BreakHardwareEngage_shouldIncreaseCountOnce()
{

    BrakeHardware_Engage();
    TEST_ASSERT_EQUAL_UINT8(1, FakeBreakHardware_GetCountOfEnableCalls());
}
void test_BreakHardwareDisgage_shouldIncreaseCountOnce()
{

    BrakeHardware_Disgage();
    TEST_ASSERT_EQUAL_UINT8(1, FakeBreakHardware_GetCountOfDisableCalls());
}
void test_FakeBreakHardware_Reset_shouldResetToZero()
{

    TEST_ASSERT_EQUAL_UINT8(0, FakeBreakHardware_GetCountOfEnableCalls());
}
void test_FakeEmergencyHardware_Reset_shouldResetToZero()
{

    TEST_ASSERT_EQUAL_UINT8(0, EmergencySensors_IsPassengerButtonPressed());
    TEST_ASSERT_EQUAL_UINT8(0, EmergencySensors_IsOverspeedDetected());
}
void test_FakeEmergencyHardware_Reset_shouldResetToZero()
{

    TEST_ASSERT_EQUAL_UINT8(0, EmergencySensors_IsPassengerButtonPressed());
    TEST_ASSERT_EQUAL_UINT8(0, EmergencySensors_IsOverspeedDetected());
}

/**========================END-TESTING THE FAKES================================= */

/**========================Start-TESTING THE Module================================= */

void test_Train_EmergencyBrake_Init_Should_callTheTractionHardware_Disable()
{
    Train_EmergencyBrake_Init();

    TEST_ASSERT_EQUAL_UINT8(0, FakeTractionHardware_GetCountOfEnableCalls());
    TEST_ASSERT_EQUAL_UINT8(1, FakeTractionHardware_GetCountOfDisableCalls());
}
void test_Train_EmergencyBrake_Init_Should_callTheBreakHardware_Engage()
{
    Train_EmergencyBrake_Init();

    TEST_ASSERT_EQUAL_UINT8(1, FakeBreakHardware_GetCountOfEnableCalls());
}
void test_Train_EmergencyBreak_GetState_ShouldReturnUninitializedStateAtNoInit()
{
    BrakeState_t CurrentState = Train_EmergencyBreak_GetState();
    TEST_ASSERT_EQUAL_UINT8(BRAKE_STATE_UNINITIALIZED, CurrentState);
}
void test_Train_EmergencyBreak_GetState_ShouldReturnEngagedStateAtInit()
{
    Train_EmergencyBrake_Init();

    BrakeState_t CurrentState = Train_EmergencyBreak_GetState();
    TEST_ASSERT_EQUAL_UINT8(BRAKE_STATE_ENGAGED, CurrentState);
}
void test_Train_EmergencyBreak_GetState_ShouldReturnRELEASEDStateAtInitAndRelease()
{
    Train_EmergencyBrake_Init();
    Train_EmergencyBrake_Release();

    BrakeState_t CurrentState = Train_EmergencyBreak_GetState();
    TEST_ASSERT_EQUAL_UINT8(BRAKE_STATE_RELEASED, CurrentState);
}
void test_Train_EmergencyBreak_GetState_ShouldTractionEnable()
{
    Train_EmergencyBrake_Init();
    Train_EmergencyBrake_Release();
    
    TEST_ASSERT_EQUAL_UINT8(1,FakeTractionHardware_GetCountOfEnableCalls());
    
}
void test_Train_EmergencyBreak_GetState_ShouldBrakeEnable()
{
    Train_EmergencyBrake_Init();
    Train_EmergencyBrake_Release();
    
    TEST_ASSERT_EQUAL_UINT8(1,FakeBreakHardware_GetCountOfDisableCalls());
    
}
void test_Train_EmergencyBreak_Release_ShouldBeIgnoredWhenNotInit()
{
    Train_EmergencyBrake_Release();

    BrakeState_t CurrentState = Train_EmergencyBreak_GetState();
    TEST_ASSERT_EQUAL_UINT8(BRAKE_STATE_UNINITIALIZED, CurrentState);
}

void test_Train_EmergencyBreak_Release_ShouldChangeStateToRelaeasedAtInit()
{
    Train_EmergencyBrake_Init();
    Train_EmergencyBrake_Release();

    BrakeState_t CurrentState = Train_EmergencyBreak_GetState();
    TEST_ASSERT_EQUAL_UINT8(BRAKE_STATE_RELEASED, CurrentState);
}

//else emergency sensors are active
//should return and does not change any thing



/**========================END-TESTING THE Module================================= */

int main()
{


    UNITY_BEGIN();
    RUN_TEST(test_FakeTractionHardware_Reset);

    RUN_TEST(test_TractionHardware_Enable_ShouldIncreaseCount);

    RUN_TEST(test_BreakHardwareDisgage_shouldIncreaseCountOnce);

    RUN_TEST(test_TractionHardware_Disable_ShouldIncreaseCount);

    RUN_TEST(test_BreakHardwareEngage_shouldIncreaseCountOnce);

    RUN_TEST(test_FakeBreakHardware_Reset_shouldResetToZero);

    RUN_TEST(test_Train_EmergencyBreak_GetState_ShouldReturnUninitializedStateAtNoInit);

    RUN_TEST(test_Train_EmergencyBreak_GetState_ShouldReturnEngagedStateAtInit);

    RUN_TEST(test_Train_EmergencyBreak_GetState_ShouldReturnRELEASEDStateAtInitAndRelease);

    RUN_TEST(test_Train_EmergencyBreak_Release_ShouldBeIgnoredWhenNotInit);

    RUN_TEST(test_Train_EmergencyBrake_Init_Should_callTheTractionHardware_Disable);

    RUN_TEST(test_Train_EmergencyBrake_Init_Should_callTheBreakHardware_Engage);

    RUN_TEST(test_Train_EmergencyBreak_Release_ShouldChangeStateToRelaeasedAtInit);

    RUN_TEST(test_Train_EmergencyBreak_GetState_ShouldTractionEnable);
    RUN_TEST(test_Train_EmergencyBreak_GetState_ShouldBrakeEnable);

    RUN_TEST(test_FakeEmergencyHardware_Reset_shouldResetToZero);

    
UnityEnd();
}
