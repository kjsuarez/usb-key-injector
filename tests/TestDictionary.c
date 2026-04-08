#include "unity.h"
#include "Dictionary.h"

void test_Dictionary(char input, uint8_t output){
    TEST_ASSERT_EQUAL_HEX8(output, keyDictionary(input));
}

void test_a()
{
    test_Dictionary('a', 0x04);
}
void test_up()
{
    test_Dictionary('W', 0x52);
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_a);
    RUN_TEST(test_up);
    return UNITY_END();
}

void setUp(void)
{
    // Run before every test
}

void tearDown(void)
{
    // Run after every test
}