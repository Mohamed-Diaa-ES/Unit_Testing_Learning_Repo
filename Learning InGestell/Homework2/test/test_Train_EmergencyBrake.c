#include "../Unity/unity.h"
#include "../Src/Train_EmergencyBrake_Interface.h"
#include "FakeHardwareBrake/FakeBrakeHardware.h"
#include "FakeTractionHardware/FakeTractionHardware.h"
void setUp()
{
        FakeTractionHardware_Reset();
}

void tearDown()
{

}

void test_TractionHardware_Enable_ShouldIncreaseCount()
{
    TractionHardware_Enable();

    TEST_ASSERT_EQUAL_UINT16(1,FakeTractionHardware_GetCountOfEnableCalls());
    TEST_ASSERT_EQUAL_UINT16(0,FakeTractionHardware_GetCountOfDisableCalls());
}
void test_TractionHardware_Disable_ShouldIncreaseCount()
{
    TractionHardware_Disable();

    TEST_ASSERT_EQUAL_UINT16(0,FakeTractionHardware_GetCountOfEnableCalls());
    TEST_ASSERT_EQUAL_UINT16(1,FakeTractionHardware_GetCountOfDisableCalls());
}
void test_FakeTractionHardware_Reset()
{

    TEST_ASSERT_EQUAL_UINT16(0,FakeTractionHardware_GetCountOfEnableCalls());
    TEST_ASSERT_EQUAL_UINT16(0,FakeTractionHardware_GetCountOfDisableCalls());
}



int main()
{
    RUN_TEST(test_FakeTractionHardware_Reset);
    RUN_TEST(test_TractionHardware_Enable_ShouldIncreaseCount);
    RUN_TEST(test_TractionHardware_Disable_ShouldIncreaseCount);
    UNITY_BEGIN();
}