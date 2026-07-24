#include "unity.h"
#include "../src/Led_Interface.h"
#include <stdint.h>
TEST_SOURCE_FILE("Led_Program.c") ;
uint16_t Virtual_Leds;

void setUp()
{
}
void tearDown()
{

}
void test_LedCreate_Should_Make_register_eq_zero()
{
    Virtual_Leds=0xFF;
    LedDriver_Create(&Virtual_Leds);
    TEST_ASSERT_EQUAL_HEX16(0,Virtual_Leds);

}