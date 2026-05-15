#include "unity.h"
#include "../src/MCAL/ADC/ADC_Interface.h"

uint8_t Fake_ADMUX_Reg = 0;
uint8_t Fake_ADCSRA_Reg = 0;
uint8_t Fake_SFIOR_Reg = 0;
uint16_t Fake_ADCData_Reg = 0;

void setUp()
{
    Fake_ADMUX_Reg = 0;

    Fake_ADCSRA_Reg = 0;

    Fake_SFIOR_Reg = 0;

    Fake_ADCData_Reg = 0;
}

void tearDown()
{
    // nothing to clear for now
}

void test_mADC_Init_should_configureforInisialization()
{

    mADC_Init();
    TEST_ASSERT_BITS_LOW(0x3F, Fake_ADMUX_Reg);
    // it will fail here because the initialization has a problem 3shan kan fe nas btrag3 s7 ya bashmohands@EngHesaham
    TEST_ASSERT_EQUAL_HEX8(ADC_REF_AVCC, (Fake_ADMUX_Reg & 0b11000000) >> 6);
    // prescalar bits
    TEST_ASSERT_EQUAL_HEX8(0x02, Fake_ADCSRA_Reg & 0x07); // test the prescalar to be 4 represented 0x02
    TEST_ASSERT_BIT_HIGH(ADEN_Bit, Fake_ADCSRA_Reg);     // check the enabling the adc
}

void test_mADC_SingleConversionFunction_should_return_correct_value()
{
    // Arrange
    uint8_t Channel = 0;
    uint16_t expected_value = 512;
    Fake_ADCData_Reg = expected_value; // faking the data
    // Act
    // Need to make the ADIF flag up so that the while exits always
    Fake_ADCSRA_Reg |= 1 << ADIF_Bit;
    // now calling the function
    uint16_t actualval = mADC_SingleModeConversion(Channel);

    // ASSERT
    TEST_ASSERT_EQUAL_UINT8(Channel, (Fake_ADMUX_Reg & 0x07));

    TEST_ASSERT_EQUAL_UINT16(expected_value, actualval);
    // it should be high from the function
    TEST_ASSERT_BIT_HIGH(ADSC_Bit, Fake_ADCSRA_Reg);

}

void test_mADC_ReadValue_should_Return_TheaValueOfTheRegister()
{
    uint16_t expected_value = 512;
    Fake_ADCData_Reg = expected_value; // faking the data
    uint16_t result;
    result =mADC_ReadValue();

    TEST_ASSERT_EQUAL_UINT16(expected_value,result);
}


void test_mADC_Disable_should_make_ADEN_BIT_LOW()
{
    SetBit(Fake_ADCSRA_Reg,ADEN_Bit);
    mADC_Disable();
    TEST_ASSERT_BIT_LOW(ADEN_Bit,ADCSRA_Reg);
}

void test_mADC_Enable_should_make_ADEN_BIT_HIGH()
{
    ClearBit(Fake_ADCSRA_Reg,ADEN_Bit);
    mADC_Enable();
    TEST_ASSERT_BIT_HIGH(ADEN_Bit,ADCSRA_Reg);
}

int main()
{
    UNITY_BEGIN();
    RUN_TEST(test_mADC_Init_should_configureforInisialization);
    RUN_TEST(test_mADC_SingleConversionFunction_should_return_correct_value);
    RUN_TEST(test_mADC_ReadValue_should_Return_TheaValueOfTheRegister);
    RUN_TEST(test_mADC_Disable_should_make_ADEN_BIT_LOW);
    RUN_TEST(test_mADC_Enable_should_make_ADEN_BIT_HIGH);
    return UNITY_END();
}