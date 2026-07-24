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