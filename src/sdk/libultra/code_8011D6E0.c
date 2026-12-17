#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800E9538.h"
#endif
#include "include_asm.h"

#ifdef NON_MATCHING
void func_8011D6E0(void *arg0, void *arg1) {
    void *temp_a0;
    void *temp_a2;
    void *temp_v0;

    temp_a2 = (*(void **)((u8 *)(arg1) + 8));
    if (temp_a2 != NULL) {
        if ((*(s32 *)((u8 *)(temp_a2) + 0xD8)) != 0) {
            temp_v0 = func_8011DD10();
            if (temp_v0 != NULL) {
                (*(s16 *)((u8 *)(temp_v0) + 8)) = 0;
                (*(s32 *)((u8 *)(temp_v0) + 4)) = (s32) ((*(s32 *)((u8 *)(arg0) + 0x1C)) + (*(s32 *)((u8 *)((*(void **)((u8 *)(arg1) + 8))) + 0xD8)));
                (*(void **)((u8 *)(temp_v0) + 0xC)) = (void *) (*(void **)((u8 *)(arg1) + 8));
                temp_a0 = (*(void **)((u8 *)((*(void **)((u8 *)(arg1) + 8))) + 0xC));
                (*(void (**)())((u8 *)temp_a0 + 8))(temp_a0, 3, temp_v0, arg1);
                goto block_5;
            }
        } else {
            func_8011DC60(arg0, temp_a2);
block_5:
            (*(void **)((u8 *)(arg1) + 8)) = NULL;
        }
    }
}
#else
INCLUDE_ASM("span_1000", func_8011D6E0);
#endif
#ifdef NON_MATCHING
void func_8011D790(void *arg0, void *arg1, u8 arg2) {
    void *temp_a0;
    void *temp_v0;

    if ((*(void **)((u8 *)(arg1) + 8)) != NULL) {
        temp_v0 = func_8011DD10();
        if (temp_v0 != NULL) {
            (*(s16 *)((u8 *)(temp_v0) + 8)) = 0x10;
            (*(s32 *)((u8 *)(temp_v0) + 4)) = (s32) ((*(s32 *)((u8 *)(arg0) + 0x1C)) + (*(s32 *)((u8 *)((*(void **)((u8 *)(arg1) + 8))) + 0xD8)));
            if ((s32) arg2 < 0) {
                (*(s32 *)((u8 *)(temp_v0) + 0xC)) = (s32) -(s32) arg2;
            } else {
                (*(s32 *)((u8 *)(temp_v0) + 0xC)) = (s32) arg2;
            }
            (*(s32 *)((u8 *)(temp_v0) + 0)) = 0;
            temp_a0 = (*(void **)((u8 *)((*(void **)((u8 *)(arg1) + 8))) + 0xC));
            (*(void (**)())((u8 *)temp_a0 + 8))(temp_a0, 3, temp_v0, arg1);
        }
    }
}
#else
INCLUDE_ASM("span_1000", func_8011D790);
#endif
