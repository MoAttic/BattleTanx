#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800E9538.h"
#include "game/sys_8011C210.h"
#endif
#include "include_asm.h"

#ifdef NON_MATCHING
s16 func_80119D14(void *arg0, void *arg1) {
    return (s16) ((u32) (((s32) ((*(u8 *)((u8 *)(arg0) + 0x36)) * (*(u8 *)((u8 *)(arg0) + 0x33)) * (*(u8 *)((u8 *)(arg0) + 0x30))) >> 6) * ((s32) ((*(u8 *)((u8 *)(((*(s32 *)((u8 *)(arg1) + 0x60)) + ((*(u8 *)((u8 *)(arg0) + 0x31)) * 0x10))) + 9)) * (*(u8 *)((u8 *)((*(void **)((u8 *)(arg0) + 0x20))) + 0xD)) * (*(s16 *)((u8 *)(arg1) + 0x32))) >> 0xE)) >> 0xF);
}
#else
INCLUDE_ASM("span_1000", func_80119D14);
#endif
#ifdef NON_MATCHING
void func_80119D9C(void *arg0, void *arg1, s32 arg2) {
    struct {
        u8 reserved00[0x14];
        struct AudioClock *clock;
    } *player = arg0;
    struct {
        s16 sp50;
        u8 reserved52[0x2];
        void *sp54;
    } local;
    ListNode *temp_s1;
    ListNode *var_s0;
    void *temp_s6;

    temp_s6 = (*(void **)((u8 *)(arg1) + 0x10));
    if ((*(u8 *)((u8 *)(temp_s6) + 0x34)) == 0) {
        var_s0 = (*(ListNode **)((u8 *)(arg0) + 0x50));
        if (var_s0 != NULL) {
            do {
                temp_s1 = var_s0->prev;
                if (((*(s16 *)((u8 *)(var_s0) + 0xC)) == 6) && (arg1 == (*(s32 *)((u8 *)(var_s0) + 0x10)))) {
                    if (temp_s1 != NULL) {
                        (*(s32 *)((u8 *)(temp_s1) + 8)) = (s32) ((*(s32 *)((u8 *)(temp_s1) + 8)) + (*(s32 *)((u8 *)(var_s0) + 8)));
                    }
                    func_8011C150(var_s0);
                    func_8011C180(var_s0, arg0 + 0x48);
                }
                var_s0 = temp_s1;
            } while (temp_s1 != NULL);
        }
    }
    (*(s8 *)((u8 *)(temp_s6) + 0x33)) = 0;
    (*(u8 *)((u8 *)(temp_s6) + 0x34)) = 3U;
    (*(s8 *)((u8 *)(temp_s6) + 0x30)) = 0;
    (*(s32 *)((u8 *)(temp_s6) + 0x24)) = (s32) ((*(s32 *)((u8 *)(arg0) + 0x1C)) + arg2);
    func_8011D950(player->clock, arg1, 0);
    audioScheduleVolume(player->clock, arg1, 0, arg2);
    local.sp50 = 5;
    local.sp54 = arg1;
    func_8011B60C(arg0 + 0x48, &local.sp50, arg2);
}
#else
INCLUDE_ASM("span_1000", func_80119D9C);
#endif

#ifdef NON_MATCHING
#include <ultra64.h>
#include "game/sys_80076000.h"
#include "sdk/libultra.h"

typedef struct Record80119EC8A {
    u8 reserved00[0x50];
    void *value50;
} Record80119EC8A;

typedef struct Record80119EC8B {
    void *value00;
    u8 reserved04[0x4];
    s32 value08;
    s16 value0C;
    u8 reserved0E[0x2];
    s32 value10;
} Record80119EC8B;

typedef struct Record80119EC8C {
    u8 reserved00[0x8];
    s32 value08;
} Record80119EC8C;

u8 func_80119EC8(void *arg0, s32 arg1, s32 arg2) {
    Record80119EC8A *arg0Record = arg0;
    u8 sp1F;
    void *sp2C;
    s32 temp_v1;
    s32 var_t0;
    u8 var_t1;
    Record80119EC8C *temp_v0;
    Record80119EC8B *var_a3;

    var_a3 = arg0Record->value50;
    var_t0 = 0;
    var_t1 = 1;
    if (var_a3 != NULL) {
loop_2:
        temp_v1 = var_a3->value08;
        temp_v0 = var_a3->value00;
        var_t0 += temp_v1;
        if ((var_a3->value0C == 5) && (arg1 == var_a3->value10)) {
            if (arg2 < var_t0) {
                if (temp_v0 != NULL) {
                    temp_v0->value08 = (s32) (temp_v0->value08 + temp_v1);
                }
                sp2C = var_a3;
                sp1F = 1;
                func_8011C150(var_a3);
                func_8011C180(sp2C, arg0 + 0x48);
                var_t1 = 1;
            } else {
                var_t1 = 0;
            }
        } else {
            var_a3 = temp_v0;
            if (temp_v0 != NULL) {
                goto loop_2;
            }
        }
    }
    return var_t1;
}
#else
INCLUDE_ASM("span_1000", func_80119EC8);
#endif
