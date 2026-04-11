#include "Injector.h"
extern uint8_t keys[6] = {0};
extern int input_index = 0;
extern char input_char = 0;
extern uint8_t last_char = 0;

// INPUT is hard to test.
// Make these functions take a pointer to an array instead

InputState* muliKeyPress(InputState *state)
{
    memset(state->keys, 0, sizeof(state->keys));
    uint8_t i = 0;
    while (state->input[state->index] != MultyKeyChar && state->index < strlen(state->input))
    {
        state->keys[i] = keyDictionary(state->input[state->index]);
        i += 1;
        state->index += 1;
    }
    state->index += 1;
    return state;
}

InputState* inputToKeys(InputState *state)
{
    memset(state->keys, 0, sizeof(state->keys));
    if (state->index < strlen(state->input))
    {
        input_char = state->input[state->index];
        if (input_char == MultyKeyChar)
        {
            state->index += 1;
            muliKeyPress(state);
            state->last_char = MultyKeyChar;
        }
        else{
            if (state->input[state->index] == state->last_char || last_char == MultyKeyChar)
            {
                state->keys[0] = 0;
                state->last_char = 0;
                return state;
            }
            else
            {
                state->last_char = state->input[state->index];
                state->keys[0] = keyDictionary(state->input[state->index]);
                state->index += 1;
            }
        }
        
        return state;
    }
    else{
        return state;
    }
}
