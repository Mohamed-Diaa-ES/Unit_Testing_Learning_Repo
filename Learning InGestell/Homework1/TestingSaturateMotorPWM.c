#include <stdio.h>

#include <stdint.h>

#define PWM_MAX_LIMIT 255
#define PWM_MIN_LIMIT 0
// function to be tested
uint8_t SaturateMotorPWM(float raw_input)
{
    if (raw_input >= PWM_MAX_LIMIT)
    {
        return (uint8_t)PWM_MAX_LIMIT;
    }

    if (raw_input <= PWM_MIN_LIMIT)
    {
        return (uint8_t)PWM_MIN_LIMIT;
    }

    return (uint8_t)raw_input;
}

void test_SaturateMotorPWM_Should_Return_RawInput_inBoundaryinputGiven()
{
    float rawInput = 50;
    uint8_t ReturnedValue = SaturateMotorPWM(rawInput);
    if (ReturnedValue == rawInput)
    {
        printf("\ntest_SaturateMotorPWM_Should_Return_RawInput_inBoundaryinputGiven:"
               "TEST PASSED!\n");
        return;
    }
    printf("test_SaturateMotorPWM_Should_Return_RawInput_inBoundaryinputGiven:"
           "TEST Failed!\n"
           "    The Test is expected to be: %d and Actual: %d\n",
           rawInput,ReturnedValue);
}
void test_SaturateMotorPWM_Should_Return_MaxLimit_RegulatingTheInput()
{
    float rawInput = 3000;
    uint8_t ReturnedValue = SaturateMotorPWM(rawInput);
    if (ReturnedValue == PWM_MAX_LIMIT)
    {
        printf("\ntest_SaturateMotorPWM_Should_Return_MaxLimit_RegulatingTheInput:"
               "TEST PASSED!\n");
        return;
    }
    printf("test_SaturateMotorPWM_Should_Return_MaxLimit_RegulatingTheInput:"
           "    TEST Failed!\n"
           "The Test is expected to be: %d and Actual: %d\n",
           rawInput,ReturnedValue);
}
void test_SaturateMotorPWM_Should_Return_MINLimit_RegulatingTheInput()
{
    float rawInput = -50;
    uint8_t ReturnedValue = SaturateMotorPWM(rawInput);
    if (ReturnedValue == PWM_MIN_LIMIT)
    {
        printf("\ntest_SaturateMotorPWM_Should_Return_MINLimit_RegulatingTheInput:"
               "TEST PASSED!\n");
        return;
    }
    printf("test_SaturateMotorPWM_Should_Return_MINLimit_RegulatingTheInput:"
           "    TEST Failed!\n"
           "The Test is expected to be: %d and Actual: %d\n",
           rawInput,ReturnedValue);
}
void test_SaturateMotorPWM_Should_Return_MaxLimit_ForBoundaryConditions()
{
    float rawInput = 255;
    uint8_t ReturnedValue = SaturateMotorPWM(rawInput);
    if (ReturnedValue == rawInput)
    {
        printf("\ntest_SaturateMotorPWM_Should_Return_MaxLimit_ForBoundaryConditions:"
               "TEST PASSED!\n");
        return;
    }
    printf("test_SaturateMotorPWM_Should_Return_MaxLimit_ForBoundaryConditions:"
           "    TEST Failed!\n"
           "The Test is expected to be: %d and Actual: %d\n",
           rawInput,ReturnedValue);
}
void test_SaturateMotorPWM_Should_Return_MINLimit_ForBoundaryConditions()
{
    float rawInput = 00;
    uint8_t ReturnedValue = SaturateMotorPWM(rawInput);
    if (ReturnedValue == rawInput)
    {
        printf("\ntest_SaturateMotorPWM_Should_Return_MINLimit_ForBoundaryConditions:"
               "TEST PASSED!\n");
        return;
    }
    printf("test_SaturateMotorPWM_Should_Return_MINLimit_ForBoundaryConditions:"
           "    TEST Failed!\n"
           "The Test is expected to be: %d and Actual: %d\n",
           rawInput,ReturnedValue);
}

int main()
{
    test_SaturateMotorPWM_Should_Return_RawInput_inBoundaryinputGiven();
    test_SaturateMotorPWM_Should_Return_MaxLimit_RegulatingTheInput();
    test_SaturateMotorPWM_Should_Return_MINLimit_RegulatingTheInput();
    test_SaturateMotorPWM_Should_Return_MINLimit_ForBoundaryConditions();
    test_SaturateMotorPWM_Should_Return_MaxLimit_ForBoundaryConditions();
}