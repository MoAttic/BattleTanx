#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800E9538.h"
#endif
#include "include_asm.h"

#ifdef NON_MATCHING
void func_8011DA00(void *arg0, void *arg1, s32 arg2) {
    void *temp_a0;
    void *temp_v0;

    if ((*(void **)((u8 *)(arg1) + 8)) != NULL) {
        temp_v0 = func_8011DD10();
        if (temp_v0 != NULL) {
            (*(s16 *)((u8 *)(temp_v0) + 8)) = 0xE;
            (*(s32 *)((u8 *)(temp_v0) + 4)) = (s32) ((*(s32 *)((u8 *)(arg0) + 0x1C)) + (*(s32 *)((u8 *)((*(void **)((u8 *)(arg1) + 8))) + 0xD8)));
            (*(s32 *)((u8 *)(temp_v0) + 0)) = 0;
            (*(s32 *)((u8 *)(temp_v0) + 0xC)) = arg2;
            (*(s16 *)((u8 *)(temp_v0) + 0xA)) = (s16) (*(s16 *)((u8 *)(arg1) + 0x1A));
            temp_a0 = (*(void **)((u8 *)((*(void **)((u8 *)(arg1) + 8))) + 0xC));
            (*(void (**)())((u8 *)temp_a0 + 8))(temp_a0, 3, temp_v0, arg1);
        }
    }
}
#else
INCLUDE_ASM("span_1000", func_8011DA00);
#endif
