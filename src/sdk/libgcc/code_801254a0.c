#include "include_asm.h"

#include <ultra64.h>

f32 __floatdisf(s64 value) {
    f64 result;
    s32 negative = 0;

    if (value < 0) {
        value = -value;
        negative = 1;
    }
    /* Keep a sticky bit across the conversion through double precision. */
    if ((u64)value >= (1ULL << 53) && ((u32)value & 0x7FF)) {
        value |= 0x800;
    }
    result = (u32)(value >> 32);
    result *= 65536.0;
    result *= 65536.0;
    result += (u32)value;
    return negative ? -result : result;
}

INCLUDE_DATA("span_1000", D_80125550);
INCLUDE_DATA("span_1000", D_80125558);
INCLUDE_DATA("span_1000", D_80125568);
INCLUDE_DATA("span_1000", D_801256C0);
INCLUDE_DATA("span_1000", D_80125710);
INCLUDE_DATA("span_1000", D_80125714);
INCLUDE_DATA("span_1000", D_80125764);
INCLUDE_DATA("span_1000", D_80125768);
INCLUDE_DATA("span_1000", D_8012576C);
INCLUDE_DATA("span_1000", D_80125770);
INCLUDE_DATA("span_1000", D_80125774);
INCLUDE_DATA("span_1000", D_80125778);
INCLUDE_DATA("span_1000", D_80125780);
INCLUDE_DATA("span_1000", D_80125788);
INCLUDE_DATA("span_1000", D_8012578C);
INCLUDE_DATA("span_1000", D_80125790);
INCLUDE_DATA("span_1000", D_80125794);
INCLUDE_DATA("span_1000", D_801257A0);
INCLUDE_DATA("span_1000", D_801257A8);
INCLUDE_DATA("span_1000", D_801257B0);
INCLUDE_DATA("span_1000", D_801257B4);
INCLUDE_DATA("span_1000", D_801257C4);
INCLUDE_DATA("span_1000", D_801257C8);
INCLUDE_DATA("span_1000", activeFrameLists);
INCLUDE_DATA("span_1000", D_801257E0);
INCLUDE_DATA("span_1000", D_801257F0);
INCLUDE_DATA("span_1000", D_801257F4);
INCLUDE_DATA("span_1000", D_80125800);
INCLUDE_DATA("span_1000", D_80125808);
INCLUDE_DATA("span_1000", D_80125850);
INCLUDE_DATA("span_1000", D_80125854);
INCLUDE_DATA("span_1000", viewDistance);
INCLUDE_DATA("span_1000", D_80125860);
INCLUDE_DATA("span_1000", D_801258D8);
INCLUDE_DATA("span_1000", D_80125A30);
INCLUDE_DATA("span_1000", D_80125A68);
INCLUDE_DATA("span_1000", D_80125A70);
INCLUDE_DATA("span_1000", D_80125A78);
INCLUDE_DATA("span_1000", D_80125C40);
INCLUDE_DATA("span_1000", D_80125C44);
INCLUDE_DATA("span_1000", D_80125D40);
INCLUDE_DATA("span_1000", D_80125D44);
INCLUDE_DATA("span_1000", D_80125D48);
INCLUDE_DATA("span_1000", D_80125D50);
INCLUDE_DATA("span_1000", D_80125EB0);
INCLUDE_DATA("span_1000", D_80125EC0);
INCLUDE_RODATA("span_1000", D_80125EF0);
