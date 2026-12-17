#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "shared/bt_span_1000_code_80119530.h"
#include "game/sys_8011C210.h"
#endif
#include "include_asm.h"

#ifdef NON_MATCHING
void func_80119FE0(void *arg0) {
    struct {
        s32 sp20;
        s32 sp24;
        s16 sp28;
        u8 reserved2A[0xE];
    } local;
    s32 temp_a2;
    s32 temp_v0;

    temp_a2 = (*(s32 *)((u8 *)(arg0) + 0x18));
    if (((*(s32 *)((u8 *)(arg0) + 0x2C)) == 1) && (temp_a2 != 0)) {
        local.sp20 = temp_a2;
        if (sequencePeekDelta(temp_a2, &local.sp24, temp_a2, arg0) != 0) {
            if (((*(s32 *)((u8 *)(arg0) + 0x84)) != 0) && ((sequenceGetTicks(local.sp20) + local.sp24) >= (*(s32 *)((u8 *)((*(void **)((u8 *)(arg0) + 0x80))) + 8)))) {
                sequenceRestorePosition(local.sp20, (*(s32 *)((u8 *)(arg0) + 0x7C)));
                temp_v0 = (*(s32 *)((u8 *)(arg0) + 0x84));
                if (temp_v0 != -1) {
                    (*(s32 *)((u8 *)(arg0) + 0x84)) = (s32) (temp_v0 - 1);
                }
            }
            local.sp28 = 0;
            func_8011B60C(arg0 + 0x48, &local.sp28, (*(s32 *)((u8 *)(arg0) + 0x24)) * local.sp24);
        }
    }
}
#else
INCLUDE_ASM("span_1000", func_80119FE0);
#endif

#ifdef NON_MATCHING
#include <ultra64.h>

typedef struct Record8011A0BCA {
    u8 reserved00[0x8];
    u8 value08;
    u8 value09;
} Record8011A0BCA;

typedef struct Record8011A0BCB {
    u8 reserved00[0x18];
    void *value18;
    u8 reserved1C[0x8];
    s32 value24;
} Record8011A0BCB;

typedef struct Record8011A0BCC {
    u8 reserved00[0x7];
    u8 value07;
    u8 value08;
    u8 value09;
} Record8011A0BCC;

typedef struct Record8011A0BCD {
    u8 reserved00[0x14];
    f32 value14;
} Record8011A0BCD;

void func_8011A0BC(void *arg0, void *arg1) {
    Record8011A0BCA *arg0Record = arg0;
    Record8011A0BCB *arg1Record = arg1;
    Record8011A0BCD *temp_a2;
    Record8011A0BCC *temp_v0;

    if ((arg0Record->value08 == 0xFF) && (temp_v0 = arg0 + 4, (arg0Record->value09 == 0x51))) {
        temp_a2 = arg1Record->value18;
        if (temp_a2 != NULL) {
            arg1Record->value24 = (s32) ((f32) ((temp_v0->value07 << 0x10) | (temp_v0->value08 << 8) | temp_v0->value09) * temp_a2->value14);
            return;
        }
        arg1Record->value24 = 0x1E8;
    }
}
#else
INCLUDE_ASM("span_1000", func_8011A0BC);
#endif
