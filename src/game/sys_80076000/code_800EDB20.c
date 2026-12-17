#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800E9538.h"
#include "include_asm.h"

INCLUDE_ASM("span_1000", func_800EDB20);
INCLUDE_ASM("span_1000", func_800EDC64);
INCLUDE_ASM("span_1000", func_800EDE64);
INCLUDE_ASM("span_1000", func_800EE000);
INCLUDE_ASM("span_1000", func_800EE164);
INCLUDE_ASM("span_1000", func_800EE28C);
#include <ultra64.h>
#include "game/sys_80076000.h"


void func_800EE4BC(void) {
    D_8033B631 = 0;
    D_8033B630 = 0;
}

INCLUDE_ASM("span_1000", func_800EE4D4);
INCLUDE_ASM("span_1000", func_800EE75C);
INCLUDE_ASM("span_1000", func_800EE8B4);
void func_800EEBEC(void *arg0, void *arg1, s32 unused2, void *arg3) {
    if ((*(s32 *)((u8 *)(arg1) + 8)) == 0) {
        if (func_800E3470((*(CombatUnit **)((u8 *)(arg1) + 0xC))) != 0) {
            if ((*(f32 *)((u8 *)(arg0) + 0x24)) < 0.0f) {
                if (D_8033B630 != 0) {
                    (*(s32 *)((u8 *)(arg3) + 0)) = 0xA;
                    (*(s32 **)((u8 *)(arg3) + 4)) = &D_auto_8013957C;
                    return;
                }
                goto block_7;
            }
            if (D_8033B631 != 0) {
                (*(s32 *)((u8 *)(arg3) + 0)) = 0xA;
                (*(s32 **)((u8 *)(arg3) + 4)) = &D_801395B8;
                return;
            }
            goto block_7;
        }
block_7:
        (*(s32 *)((u8 *)(arg3) + 0)) = 1;
    }
}
#ifdef NON_MATCHING
void func_800EECA0(void *arg0, void *arg1, s32 arg2, s32 unused3, void *arg4) {
    if ((arg2 == 0) && ((*(s32 *)((u8 *)(arg1) + 8)) == 0)) {
        if (func_800E3470((*(CombatUnit **)((u8 *)(arg1) + 0xC))) != 0) {
            if ((*(f32 *)((u8 *)(arg0) + 0x24)) < 0.0f) {
                if (D_8033B630 != 0) {
                    (*(s32 *)((u8 *)(arg4) + 0)) = 0xA;
                    (*(s32 **)((u8 *)(arg4) + 4)) = &D_auto_8013957C;
                    return;
                }
                goto block_8;
            }
            if (D_8033B631 != 0) {
                (*(s32 *)((u8 *)(arg4) + 0)) = 0xA;
                (*(s32 **)((u8 *)(arg4) + 4)) = &D_801395B8;
                return;
            }
            goto block_8;
        }
block_8:
        (*(s32 *)((u8 *)(arg4) + 0)) = 1;
    }
}
#else
INCLUDE_ASM("span_1000", func_800EECA0);
#endif
INCLUDE_ASM("span_1000", func_800EED5C);
INCLUDE_ASM("span_1000", func_800EEE58);
INCLUDE_ASM("span_1000", func_800EF020);
#include "game/sys_80076000.h"

s32 func_800EF11C(s32 arg0) {
    func_800EF16C(arg0 + 0x18, 0x23, 2);
    return 1;
}

s32 func_800EF144(s32 arg0) {
    func_800EF16C(arg0 + 0x18, 0x20, 0);
    return 1;
}

INCLUDE_ASM("span_1000", func_800EF16C);
