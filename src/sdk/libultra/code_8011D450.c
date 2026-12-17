#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800E9538.h"
#endif
#include "include_asm.h"

#ifdef NON_MATCHING
#include <ultra64.h>

typedef struct Record8011D450A {
    void *value00;
    u8 reserved04[0xC];
    s32 value10;
} Record8011D450A;

typedef struct Record8011D450B {
    void *value00;
    u8 reserved04[0x1C];
    s32 value20;
} Record8011D450B;

void func_8011D450(void *arg0, void *arg1) {
    Record8011D450A *arg1Record = arg1;
    Record8011D450B *arg0Record = arg0;
    s32 temp_a0;

    temp_a0 = osSetIntMask(1);
    arg1Record->value10 = (s32) arg0Record->value20;
    arg1Record->value00 = (void *) arg0Record->value00;
    arg0Record->value00 = arg1;
    osSetIntMask(temp_a0);
}
#else
INCLUDE_ASM("span_1000", func_8011D450);
#endif

#ifdef NON_MATCHING
s32 func_8011D4A0(void *arg0, ListNode **arg1, s16 arg2) {
    s32 sp1C;
    ListNode *sp24;
    ListNode *temp_a3;
    ListNode *temp_a3_2;
    ListNode *var_a3;
    s16 var_a2;
    s32 var_v1;

    temp_a3 = (*(ListNode **)((u8 *)(arg0) + 0x14));
    var_a2 = arg2;
    var_v1 = 0;
    if (temp_a3 != NULL) {
        *arg1 = temp_a3;
        sp24 = temp_a3;
        sp1C = 0;
        func_8011C150(temp_a3);
        func_8011C180(sp24, arg0 + 0xC);
        var_v1 = sp1C;
    } else {
        temp_a3_2 = (*(ListNode **)((u8 *)(arg0) + 4));
        if (temp_a3_2 != NULL) {
            *arg1 = temp_a3_2;
            sp24 = temp_a3_2;
            sp1C = 0;
            func_8011C150(temp_a3_2);
            func_8011C180(sp24, arg0 + 0xC);
            var_v1 = 0;
        } else {
            var_a3 = (*(ListNode **)((u8 *)(arg0) + 0xC));
            if (var_a3 != NULL) {
                do {
                    if ((var_a2 >= (*(s16 *)((u8 *)((*(void **)((u8 *)(var_a3) + 8))) + 0x16))) && ((*(s32 *)((u8 *)(var_a3) + 0xD8)) == 0)) {
                        *arg1 = var_a3;
                        var_v1 = 1;
                        var_a2 = (*(s16 *)((u8 *)((*(void **)((u8 *)(var_a3) + 8))) + 0x16));
                    }
                    var_a3 = var_a3->prev;
                } while (var_a3 != NULL);
            }
        }
    }
    return var_v1;
}
#else
INCLUDE_ASM("span_1000", func_8011D4A0);
#endif
#ifdef NON_MATCHING
s32 func_8011D588(void *arg0, void *arg1, void *arg2) {
    struct {
        void *sp28;
        void *sp2C;
    } local;
    s32 temp_v0;
    void *temp_a0;
    void *temp_v0_2;
    void *temp_v0_3;

    local.sp2C = NULL;
    (*(s16 *)((u8 *)(arg1) + 0x16)) = (s16) (*(s16 *)((u8 *)(arg2) + 0));
    (*(s32 *)((u8 *)(arg1) + 0xC)) = 0;
    (*(s16 *)((u8 *)(arg1) + 0x1A)) = (s16) (*(u8 *)((u8 *)(arg2) + 4));
    (*(s16 *)((u8 *)(arg1) + 0x14)) = 0;
    (*(void **)((u8 *)(arg1) + 8)) = NULL;
    (*(s16 *)((u8 *)(arg1) + 0x18)) = (s16) (*(s16 *)((u8 *)(arg2) + 2));
    temp_v0 = func_8011D4A0(arg0, &local.sp2C, (*(s16 *)((u8 *)(arg2) + 0)));
    if (local.sp2C != NULL) {
        temp_a0 = (*(void **)((u8 *)(local.sp2C) + 0xC));
        if (temp_v0 != 0) {
            (*(s32 *)((u8 *)(local.sp2C) + 0xD8)) = 0x200;
            (*(s32 *)((u8 *)((*(void **)((u8 *)(local.sp2C) + 8))) + 8)) = 0;
            local.sp28 = temp_a0;
            temp_v0_2 = func_8011DD10();
            (*(s16 *)((u8 *)(temp_v0_2) + 8)) = 0xB;
            (*(s32 *)((u8 *)(temp_v0_2) + 0xC)) = 0;
            (*(s32 *)((u8 *)(temp_v0_2) + 4)) = (s32) (*(s32 *)((u8 *)(arg0) + 0x1C));
            (*(s32 *)((u8 *)(temp_v0_2) + 0x10)) = (s32) ((*(s32 *)((u8 *)(local.sp2C) + 0xD8)) - 0x40);
            (*(void (**)())((u8 *)temp_a0 + 8))(temp_a0, 3, temp_v0_2);
            temp_v0_3 = func_8011DD10();
            if (temp_v0_3 != NULL) {
                (*(s16 *)((u8 *)(temp_v0_3) + 8)) = 0xF;
                (*(s32 *)((u8 *)(temp_v0_3) + 0)) = 0;
                (*(s32 *)((u8 *)(temp_v0_3) + 4)) = (s32) ((*(s32 *)((u8 *)(arg0) + 0x1C)) + (*(s32 *)((u8 *)(local.sp2C) + 0xD8)));
                (*(void (**)())((u8 *)temp_a0 + 8))(temp_a0, 3, temp_v0_3);
            }
        } else {
            (*(s32 *)((u8 *)(local.sp2C) + 0xD8)) = 0;
        }
        (*(void **)((u8 *)(local.sp2C) + 8)) = arg1;
        (*(void **)((u8 *)(arg1) + 8)) = local.sp2C;
    }
    return local.sp2C != NULL;
}
#else
INCLUDE_ASM("span_1000", func_8011D588);
#endif
