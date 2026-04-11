#ifndef TEST
    #include <LUFA/Drivers/USB/USB.h>
#else
    #include "TestDictionary.h"
#endif



#include "Dictionary.h"
char keyDictionary(char input_char)
{
    switch (input_char)
    {
    case 'a':
        return HID_KEYBOARD_SC_A;
    case 'b':
        return HID_KEYBOARD_SC_B;
    case 'c':
        return HID_KEYBOARD_SC_C;
    case 'd':
        return HID_KEYBOARD_SC_D;
    case 'e':
        return HID_KEYBOARD_SC_E;
    case 'f':
        return HID_KEYBOARD_SC_F;
    case 'g':
        return HID_KEYBOARD_SC_G;
    case 'h':
        return HID_KEYBOARD_SC_H;
    case 'i':
        return HID_KEYBOARD_SC_I;
    case 'j':
        return HID_KEYBOARD_SC_J;
    case 'k':
        return HID_KEYBOARD_SC_K;
    case 'l':
        return HID_KEYBOARD_SC_L;
    case 'm':
        return HID_KEYBOARD_SC_M;
    case 'n':
        return HID_KEYBOARD_SC_N;
    case 'o':
        return HID_KEYBOARD_SC_O;
    case 'p':
        return HID_KEYBOARD_SC_P;
    case 'q':
        return HID_KEYBOARD_SC_Q;
    case 'r':
        return HID_KEYBOARD_SC_R;
    case 's':
        return HID_KEYBOARD_SC_S;
    case 't':
        return HID_KEYBOARD_SC_T;
    case 'u':
        return HID_KEYBOARD_SC_U;
    case 'v':
        return HID_KEYBOARD_SC_V;
    case 'w':
        return HID_KEYBOARD_SC_W;
    case 'x':
        return HID_KEYBOARD_SC_X;
    case 'y':
        return HID_KEYBOARD_SC_Y;
    case 'z':
        return HID_KEYBOARD_SC_Z;
    case ' ':
        return HID_KEYBOARD_SC_SPACE;
    case '\'':
        return HID_KEYBOARD_SC_APOSTROPHE_AND_QUOTE;
    case 'W':
        return HID_KEYBOARD_SC_UP_ARROW;
    case 'A':
        return HID_KEYBOARD_SC_LEFT_ARROW;
    case 'S':
        return HID_KEYBOARD_SC_DOWN_ARROW;
    case 'D':
        return HID_KEYBOARD_SC_RIGHT_ARROW;
    case 'X':
        return HID_KEYBOARD_SC_LEFT_GUI;
    case 'E':
        return HID_KEYBOARD_SC_ENTER;

    default:
        return HID_KEYBOARD_SC_X;
    }
}

int8_t AverageThreeBytes(int8_t a, int8_t b, int8_t c)
{
    return (int8_t)(((int16_t)a + (int16_t)b + (int16_t)c) / 3);
}