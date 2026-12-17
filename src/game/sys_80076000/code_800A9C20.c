#include "include_asm.h"

#include "shared/bt_gfx.h"
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_8007EBA0.h"

void func_800A9C20(void)
{
    FrameState *record = func_8007F060();
    record->firstVertex = record->vertexCount;
    record->totalVertices = 0;
}

#ifdef NON_MATCHING
#include <ultra64.h>

typedef struct Record800A9C48A {
    void *value00;
    u8 reserved04[0x8];
    s32 value0C;
    u8 reserved10[0x4];
    u16 value14;
    u16 value16;
    u16 value18;
} Record800A9C48A;

typedef struct Record800A9C48B {
    s32 value00;
    s32 value04;
} Record800A9C48B;

void func_800A9C48(void) {
    u16 temp_v1;
    void *temp_a2;
    Record800A9C48A *temp_v0;

    temp_v0 = func_8007F060();
    if (temp_v0->value14 == 0) {
        temp_a2 = temp_v0->value00;
        temp_v1 = temp_v0->value18;
        temp_v0->value00 = (void *) (temp_a2 + 8);
        ((Record800A9C48B *)temp_a2)->value00 = (s32) ((((temp_v1 << 0xA) | ((temp_v1 * 0x10) - 1)) & 0xFFFF) | 0x04000000);
        ((Record800A9C48B *)temp_a2)->value04 = (s32) ((temp_v0->value0C + (temp_v0->value16 * 0x10)) - 0x80000000);
    }
}
#else
INCLUDE_ASM("span_1000", func_800A9C48);
#endif
