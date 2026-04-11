#include "unity.h"
#include "Injector.h"

#define INPUT ""


void test_simple_input(void){
    int index = 0;
    InputState state = {
        input : "abc",
        index : 0,
        last_char: 'X'
    };

    state = *inputToKeys(&state);
    TEST_ASSERT_EQUAL_HEX8(state.keys[0], 0x04);
    TEST_ASSERT_EQUAL_INT(1, state.index);
    TEST_ASSERT_EQUAL_CHAR('a', state.last_char);

    state = *inputToKeys(&state);
    TEST_ASSERT_EQUAL_INT(2, state.index);
    TEST_ASSERT_EQUAL_HEX8(state.keys[0], 0x05);
    TEST_ASSERT_EQUAL_CHAR('b', state.last_char);

    state = *inputToKeys(&state);
    TEST_ASSERT_EQUAL_INT(3, state.index);
    TEST_ASSERT_EQUAL_HEX8(state.keys[0], 0x06);
    TEST_ASSERT_EQUAL_CHAR('c', state.last_char);

    state = *inputToKeys(&state);
    TEST_ASSERT_EQUAL_INT(3, state.index);
    TEST_ASSERT_EQUAL_HEX8(state.keys[0], 0);
    TEST_ASSERT_EQUAL_CHAR('c', state.last_char);
}

void test_multikey_input(void)
{
    int index = 0;
    InputState state = {
        input : "aQbcQd",
        index : 0,
        last_char : 0
    };

    // First char 
    state = *inputToKeys(&state);
    TEST_ASSERT_EQUAL_HEX8(state.keys[0], 0x04);
    TEST_ASSERT_EQUAL_INT(1, state.index);
    TEST_ASSERT_EQUAL_CHAR('a', state.last_char);

    // Multikey
    state = *inputToKeys(&state);
    TEST_ASSERT_EQUAL_INT(5, state.index);
    uint8_t expected_keys[] = {0x05, 0x06, 0, 0, 0, 0};
    TEST_ASSERT_EQUAL_MEMORY(expected_keys, state.keys, 6);
    TEST_ASSERT_EQUAL_CHAR('Q', state.last_char);

    // Last char
    state = *inputToKeys(&state);
    TEST_ASSERT_EQUAL_INT(6, state.index);
    TEST_ASSERT_EQUAL_HEX8(state.keys[0], 0x07);
    TEST_ASSERT_EQUAL_CHAR('d', state.last_char);

    // calling again should do nothing
    state = *inputToKeys(&state);
    TEST_ASSERT_EQUAL_HEX8(state.keys[0], 0);
}

int main(void){
    UNITY_BEGIN();
    RUN_TEST(test_simple_input);
    RUN_TEST(test_multikey_input);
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