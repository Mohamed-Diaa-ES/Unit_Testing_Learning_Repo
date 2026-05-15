#include "unity.h"
#include "../src/HAL/LCD/LCD_Interface.h"
#include "Mockmockable_delays.h"
#include "MockDIO_Interface.h"

uint8_t fake_lcd_port = 0x00;
// to mock the port of the lcd without the need to change much in the code

int nibble_step = 0;
// tracks each time the delay_us so that we can tell if the
// upper nibble is sent correctly

uint8_t expected_spy_data = 0x00; // this is done for sending the value to the spy call back function
void setUp()
{
     MockDIO_Interface_Init();
     Mockmockable_delays_Init();

    fake_lcd_port = 0x00;
    nibble_step = 0;
    expected_spy_data = 0;
    _delay_ms_Ignore();
    _delay_us_Ignore();
}

void tearDown()
{
    MockDIO_Interface_Verify();
    MockDIO_Interface_Destroy();
    Mockmockable_delays_Destroy();
}

void helper_Expect_SetInstruction()
{
    DIO_Write_Pin_Expect(GroupB, Pin0, DIO_Low);  // for the RS pin it must be low for the command
    DIO_Write_Pin_Expect(GroupB, Pin1, DIO_High); // make E high for the higher nibble
    DIO_Write_Pin_Expect(GroupB, Pin1, DIO_Low);  // the higher nibbled is pulsed so E must be turned to low
    DIO_Write_Pin_Expect(GroupB, Pin1, DIO_High); // make E high for the lower nibble
    DIO_Write_Pin_Expect(GroupB, Pin1, DIO_Low);  // make the lower nibbled is pulsed so E must be turned to low
}

void helper_Expect_WriteByte() // same as set instruction except for the rs to be high
{
    DIO_Write_Pin_Expect(GroupB, Pin0, DIO_High); // for the RS pin it must be high for writing
    DIO_Write_Pin_Expect(GroupB, Pin1, DIO_High); // make E high for the higher nibble
    DIO_Write_Pin_Expect(GroupB, Pin1, DIO_Low);  // the higher nibbled is pulsed so E must be turned to low
    DIO_Write_Pin_Expect(GroupB, Pin1, DIO_High); // make E high for the lower nibble
    DIO_Write_Pin_Expect(GroupB, Pin1, DIO_Low);  // make the lower nibbled is pulsed so E must be turned to low
}

/**
 * This function is made to check that each part of the function which is by making spy camera
 */

void delay_spy_callback(double microseconds, int NumCalls)
{
    if (microseconds == 50.0)
    { // because the us is called with the arg 50 after changing some nibble
        nibble_step++;

        uint8_t expected_high_nibble = expected_spy_data & 0xF0;       // upper nibble check
        uint8_t expected_low_nibble = (expected_spy_data << 4) & 0xF0; // lower nibble check

        if (nibble_step == 1)
        {
            // check the the value for the upper nibvble
            TEST_ASSERT_EQUAL_HEX8_MESSAGE(expected_high_nibble, fake_lcd_port, "High nibble failas\n");
        }
        else if (nibble_step == 2)
        {
            // Second pulse: Check the Low Nibble
            TEST_ASSERT_EQUAL_HEX8_MESSAGE(expected_low_nibble, fake_lcd_port, "Lower nibble failas\n");
        }
    }
}

void test_hlcd_init_should_initializeCorrectly(void)
{

    DIO_Direction_Pin_Expect(LCD_E_Group, LCD_E_Pin, DIO_Output);
    DIO_Direction_Pin_Expect(LCD_D4_Group, LCD_D4_Pin, DIO_Output);
    DIO_Direction_Pin_Expect(LCD_D5_Group, LCD_D5_Pin, DIO_Output);
    DIO_Direction_Pin_Expect(LCD_D6_Group, LCD_D6_Pin, DIO_Output);
    DIO_Direction_Pin_Expect(LCD_D7_Group, LCD_D7_Pin, DIO_Output);
    DIO_Direction_Pin_Expect(LCD_RS_Group, LCD_RS_Pin, DIO_Output);


    helper_Expect_SetInstruction();
    
    helper_Expect_SetInstruction();
    

    helper_Expect_SetInstruction();
    
    helper_Expect_SetInstruction();
    
    helper_Expect_SetInstruction();
    helper_Expect_SetInstruction();
    

    hLCD_Init();
}
void test_hLCD_WriteByte_should_handle_entire_alphabet()
{
    _delay_us_StubWithCallback(delay_spy_callback); // making C mock call this whenever the delay_us is called inside this test

    for (uint16_t i = 0; i <= 255; i++)
    {
        nibble_step = 0;       // Reset the counter for each letter os that the spy function can test correctly
        expected_spy_data = i; /// having the value to be tested

        helper_Expect_WriteByte(); // Expect the traffic lights
        hLCD_WriteByte(i);         // Send the letter
    }
}

void test_hlcd_MoveCursor_should_calculate_DDRA_Correctly()
{
    _delay_us_StubWithCallback(delay_spy_callback);
    expected_spy_data = 0xC2;
    helper_Expect_SetInstruction();
    hLCD_MoveCursor(SecondLine, 2);
}
void test_hLCD_WriteString_should_handle_NULL_crash()
{

    hLCD_WriteString(NULL);
    TEST_ASSERT_EQUAL_INT_MESSAGE(0, 0, "NULL PTR IS ACCESSED\n");
}


int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_hlcd_init_should_initializeCorrectly);
    RUN_TEST(test_hLCD_WriteByte_should_handle_entire_alphabet);
    RUN_TEST(test_hlcd_MoveCursor_should_calculate_DDRA_Correctly);
    RUN_TEST(test_hLCD_WriteString_should_handle_NULL_crash);
    return UNITY_END();
}