#include <stdbool.h>
#include <string.h>
#include <stdint.h>
#include "Dictionary.h"

extern uint8_t keys[6];
extern int input_index;
extern char input_char;
extern uint8_t last_char;
extern bool pull_next_key;
extern bool host_reported;
extern bool control_requested;
extern bool frame_start;
extern bool ready;

typedef struct {
    char *input;
    int index;
    char last_char;
    uint8_t keys[6];
} InputState;

extern InputState input_state;

InputState *inputToKeys(InputState *state);
InputState *muliKeyPress(InputState *state);