#include "include_asm.h"

#include <ultra64.h>
s32 stringLength(const u8 *text)
{
    s32 length = 0;
    while (*text++ != 0) {
        length++;
    }
    return length;
}

