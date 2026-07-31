#include "unity.h"
#include "../src/Led_Interface.h"
#include <stdint.h>
TEST_SOURCE_FILE("Led_Program.c");
uint16_t Virtual_Leds;

void setUp()
{
    Virtual_Leds = 0xFFFF;
    LedDriver_Create(&Virtual_Leds);
}
void tearDown()
{
}
void test_LedCreate_Should_Make_register_eq_zero()
{

    TEST_ASSERT_EQUAL_HEX16(0, Virtual_Leds);
}
void test_LedTurnOn_should_Set_One_Bit_eq_1()
{

    LedDriver_TurnOn(1);
    TEST_ASSERT_EQUAL_HEX16(1, Virtual_Leds);
}
void test_LedTurnOff_should_Set_One_Bit_eq_1()
{

    LedDriver_TurnOn(1);
    LedDriver_TurnOff(1);
    TEST_ASSERT_EQUAL_HEX16(0, Virtual_Leds);
}

void test_LedDriver_TurnOn_Should_TurnOn_multipleLeds()
{
    LedDriver_TurnOn(8);
    LedDriver_TurnOn(9);
    TEST_ASSERT_EQUAL_HEX16(0x180, Virtual_Leds);
}
void test_LedDriver_TurnOff_Should_Turnoff_multipleLeds()
{
    LedDriver_TurnAllOn();
    LedDriver_TurnOff(8);
    LedDriver_TurnOff(9);
    TEST_ASSERT_EQUAL_HEX16(~(0x0180), Virtual_Leds); // 0x180 toggling all the bits
}
void test_LedDriver_TurnAllOn_Should_TurnOnAllLeds()
{
    LedDriver_TurnAllOff();
    LedDriver_TurnAllOn();
    TEST_ASSERT_EQUAL_HEX16(ALL_Leds_On, Virtual_Leds); // 0x180 toggling all the bits
}
void test_LedDriver_TurnAllOff_Should_TurnOffAllLeds()
{
    Virtual_Leds = ALL_Leds_On;
    LedDriver_TurnAllOff();
    TEST_ASSERT_EQUAL_HEX16(0, Virtual_Leds); // 0x180 toggling all the bits
}

void test_LedMemoryReading()
{
    Virtual_Leds = ALL_Leds_On;
    LedDriver_TurnOn(8);
    TEST_ASSERT_EQUAL_HEX16(0x80, Virtual_Leds);
}

void test_LedDriver_TurnOn_OutOfBoundsCheck_ShouldBeSame()
{

    LedDriver_TurnOn(1);
    LedDriver_TurnOn(-1);
    LedDriver_TurnOn(128);
    LedDriver_TurnOn(31310234);
    TEST_ASSERT_EQUAL_HEX16(1, Virtual_Leds);
}
void test_LedDriver_TurnOff_OutOfBoundsCheck_ShouldBeSame()
{
    LedDriver_TurnAllOn();
    LedDriver_TurnOff(1);
    LedDriver_TurnOff(-1);
    LedDriver_TurnOff(128);
    LedDriver_TurnOff(31310234);
    TEST_ASSERT_EQUAL_HEX16(0XFFFE, Virtual_Leds);
}

void test_LedDriver_IsOn_Should_ReturnValueOfSomeLed()
{
    LedDriver_TurnAllOn(1);
    uint8_t val = LedDriver_IsOn(1); // returns led'svalue

    TEST_ASSERT_EQUAL_HEX8(1, val);
    LedDriver_TurnOff(16);
    val = LedDriver_IsOn(16); // returns led'svalue

    TEST_ASSERT_EQUAL_HEX8(0, val);
    LedDriver_TurnOff(8);
    val = LedDriver_IsOn(8); // returns led'svalue

    TEST_ASSERT_EQUAL_HEX8(0, val);
}
void test_LedDriver_IsOn_OutofBoundsCheck_Should_ReturnFalseForOutOfBounds()
{
   TEST_ASSERT_EQUAL_HEX8(0,LedDriver_IsOn(0));
   TEST_ASSERT_EQUAL_HEX8(0,LedDriver_IsOn(17));
}
void test_LedDriver_IsOFF_OutofBoundsCheck_Should_ReturnTrueForOutOfBounds()
{
   TEST_ASSERT_EQUAL_HEX8(1,LedDriver_IsOff(0));
   TEST_ASSERT_EQUAL_HEX8(1,LedDriver_IsOff(17));
}
void test_LedDriver_IsOFFAndIsON_OutofBoundsCheck_Should_ReturnTrueForOutOfBounds()
{
       TEST_ASSERT_EQUAL_HEX8(0,LedDriver_IsOn(0));
   TEST_ASSERT_EQUAL_HEX8(0,LedDriver_IsOn(17));
   TEST_ASSERT_EQUAL_HEX8(1,LedDriver_IsOff(0));
   TEST_ASSERT_EQUAL_HEX8(1,LedDriver_IsOff(17));
}
