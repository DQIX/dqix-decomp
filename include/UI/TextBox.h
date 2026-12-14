#pragma once

#include <std_library_functions.h>
#include "../Graphics/Vector.h"

// sizeof == 0x1c
struct TextBox
{
    /* 0x00 */ short x;
    /* 0x02 */ short y;
    /* 0x04 */ short width;
    /* 0x06 */ short height;
               // enum: 0 = destroyed, 1 = ready to create, 2 = exists, 3 = fading out?
    /* 0x08 */ int status;
    /* 0x0c */ int unknown_c;
    /* 0x10 */ fix32_t scaleX;
    /* 0x14 */ fix32_t scaleY;
    /* 0x18 */ unsigned short color;

    void Reset()
    {
        x = y = width = height = 0;
        status = 0;
        unknown_c = 0;
        scaleX = scaleY = 0;
        color = 0x7fff;
    }
};