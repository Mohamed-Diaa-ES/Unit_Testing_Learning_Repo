#include "unity.h"
#include "calculator.h"
#include "Mockdisplay.h" // Include the generated mock!

void setUp(void) {
    Mockdisplay_Init(); // Initialize CMock
}

void tearDown(void) {
    Mockdisplay_Verify(); // Verify all Expects were met
    Mockdisplay_Destroy();
}

void test_add_and_display_should_call_display_with_correct_sum(void) {
    // 1. EXPECT: Tell the fake display to expect the number '5'
    display_print_Expect(5);
    
    // 2. ACT: Run the calculator code
    int result = add_and_display(2, 3);
    
    // 3. ASSERT: Check the math is still correct
    TEST_ASSERT_EQUAL_INT(5, result);
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_add_and_display_should_call_display_with_correct_sum);
    return UNITY_END();
}
