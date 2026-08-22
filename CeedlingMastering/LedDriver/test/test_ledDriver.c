#include "unity.h"
#include "../src/Led_Interface.h"
#include <stdint.h>
TEST_SOURCE_FILE("Led_Program.c");
uint16_t VirtualLed;
void setUp()
{

    LedDriver_Create(&VirtualLed);
}
void tearDown()
{
}

void test_LedDriver_Create_shouldBeAllOff()
{

    TEST_ASSERT_EQUAL_HEX16(0, VirtualLed);
}
void test_LedDriver_SetOn_should_Turn_SingleLed_ON()
{
    LedDriver_SetOn(1);
    TEST_ASSERT_EQUAL_HEX16(1, VirtualLed);
}
void test_LedDriver_SetOff_should_Turn_SingleLed_OFF()
{
    LedDriver_SetOn(1);
    LedDriver_SetOff(1);
    TEST_ASSERT_EQUAL_HEX16(0, VirtualLed);
}
void test_LedDriver_SetOn_should_Turn_multipleLedsOn()
{
    uint16_t res = (1 << 0 | 1 << 1 | 1 << 2);
    LedDriver_SetOn(1);
    LedDriver_SetOn(2);
    LedDriver_SetOn(3);

    TEST_ASSERT_EQUAL_HEX16(res, VirtualLed);
}
void test_LedDriver_SetOff_should_Turn_multipleLedsOff()
{

    LedDriver_SetOn(1);
    LedDriver_SetOn(3);
    LedDriver_SetOff(3);

    TEST_ASSERT_EQUAL_HEX16(1, VirtualLed);
}
void test_LedDriver_AllOn_should_Turn_ALLOn()
{

    LedDriver_AllOn();

    TEST_ASSERT_EQUAL_HEX16(~0, VirtualLed);
}
void test_LedDriver_AllOff_should_Turn_ALLOff()
{
    LedDriver_AllOn();
    LedDriver_AllOff();

    TEST_ASSERT_EQUAL_HEX16(0, VirtualLed);
}

void test_LedDriver_IsOn_Should_ReturnIfstateIsOnOrNot()
{
    uint8_t state1 = 0;
    uint8_t state2 = 0;
    LedDriver_SetOn(2);
    LedDriver_SetOff(1);
    state1 = LedDriver_IsOn(2);
    state2 = LedDriver_IsOn(1);

    TEST_ASSERT_EQUAL_HEX16(1, state1);
    TEST_ASSERT_EQUAL_HEX16(0, state2);

}
void test_LedDriver_IsOff_Should_ReturnIfstateIsOffOrNot()
{
    uint8_t state1 = 0;
    uint8_t state2 = 0;
    LedDriver_SetOn(2);
    LedDriver_SetOff(1);
    state1 = LedDriver_Isoff(2);
    state2 = LedDriver_Isoff(1);

    TEST_ASSERT_EQUAL_HEX16(0, state1);
    TEST_ASSERT_EQUAL_HEX16(1, state2);

}

void test_BoundaryConditions_ShouldPreventViolations()
{
    
}