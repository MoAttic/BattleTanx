#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "span_1000/code_8007963c.h"
#include "game/sys_8011C210.h"
#endif
#include "include_asm.h"

#ifdef NON_MATCHING
typedef struct SoundEvent {
    ListNode link;
    s32 delta;
    s32 type;
    void *sound;
} SoundEvent;

/* The caller passes the queue in s2 and the sound in s3. */
void func_8011C320(ListNode *queue, void *sound) {
    OSIntMask mask = osSetIntMask(1);
    SoundEvent *event = (SoundEvent *)queue[1].prev;
    SoundEvent *next;

    while (event != NULL) {
        next = (SoundEvent *)event->link.prev;
        if (event->sound == sound) {
            if (next != NULL) {
                next->delta += event->delta;
            }
            func_8011C150(&event->link);
            func_8011C180(&event->link, queue);
        }
        event = next;
    }
    osSetIntMask(mask);
}
#else
INCLUDE_ASM("span_1000", func_8011C320);
#endif
#include "shared/bt_span_1000_code_8011c2b0.h"

              /* size 0x0 */

void func_8011C39C(void) {

}

              /* size 0x0 */

void func_8011C3A4(void) {

}

#ifdef NON_MATCHING
s32 func_8011D588(s32, void *, s16 *);
s32 func_8011D6E0(s32, void *);
s32 func_8011D790(s32, void *, u8);
s32 func_8011D830(s32, void *, u8);
s32 func_8011D8C0(s32, void *, f32);
s32 func_8011DA00(s32, void *, s32, void *);
s32 func_8011DB80(s32, void *);
#include "sdk/audio_data.h"

void func_8011C3AC(void *arg0) {
    struct {
        u8 reserved48[4];
        void *sp4C;
        u8 reserved50[106];
        s16 spBA;
        u8 reservedBC[4];
        s16 spC0;
        u8 reservedC2[2];
        void *spC4;
        u8 reservedC8[8];
        f32 spD0;
        u8 reservedD4[3];
        u8 spD7;
        u8 reservedD8[8];
        s16 spE0;
        s16 spE2;
        s8 spE4;
        u8 reservedE5[15];
        s16 spF4;
        u8 tail[32];
    } local;
    f32 temp_f0_3;
    f64 temp_f0;
    f64 temp_f0_2;
    f64 temp_f0_4;
    f64 temp_f20;
    s16 temp_v0_2;
    s16 var_v1;
    s16 var_v1_2;
    s32 temp_s0;
    s32 temp_s7;
    s32 temp_v0;
    s32 temp_v1;
    s32 var_a2;
    s32 var_a3;
    s32 var_a3_2;
    s32 var_t0_2;
    u8 temp_t6;
    u8 temp_t9;
    u8 var_t0;
    void *temp_a3;
    void *temp_a3_2;
    void *temp_s1;
    void *temp_s5;
    void *var_s4;

    temp_f20 = D_80075D60;
    var_s4 = arg0 + 0x28;
    temp_s7 = arg0 + 0x14;
    do {
        temp_v0_2 = (*(s16 *)((u8 *)(arg0) + 0x28));
        if (temp_v0_2 == 5) {
            local.spF4 = 5;
            func_8011B60C(temp_s7, &local.spF4, (*(s32 *)((u8 *)(arg0) + 0x48)));
        } else {
            temp_s5 = (*(void **)((u8 *)(arg0) + 0x2C));
            temp_s1 = (*(void **)((u8 *)(temp_s5) + 0x1C));
            switch (temp_v0_2) {
            case 0:
                if (((*(s32 *)((u8 *)(temp_s5) + 0x28)) == 0) && (temp_s1 != NULL)) {
                    local.spE2 = 0;
                    local.spE4 = 0;
                    local.spE0 = (*(s16 *)((u8 *)(temp_s5) + 0x20));
                    func_8011D588((*(s32 *)((u8 *)(arg0) + 0x38)), temp_s5, &local.spE0);
                    temp_a3 = (*(void **)((u8 *)(temp_s1) + 0));
                    var_t0 = 0x7F;
                    local.spBA = (s16) ((s32) ((*(u8 *)((u8 *)(temp_a3) + 0xC)) * (*(s16 *)((u8 *)(temp_s5) + 0x2C))) / 127);
                    var_v1 = ((*(u8 *)((u8 *)(temp_s5) + 0x2E)) + (*(u8 *)((u8 *)(temp_s1) + 0xC))) - 0x40;
                    if (var_v1 <= 0) {
                        var_v1 = 0;
                    }
                    if (var_v1 < 0x7F) {
                        var_t0 = var_v1 & 0xFF;
                    }
                    local.spD0 = (*(f32 *)((u8 *)(temp_s5) + 0x24));
                    temp_s0 = (*(s32 *)((u8 *)(temp_a3) + 0));
                    local.spD7 = var_t0;
                    func_8011DA00((*(s32 *)((u8 *)(arg0) + 0x38)), temp_s5, (*(s32 *)((u8 *)(temp_s1) + 8)), temp_a3);
                    (*(s32 *)((u8 *)(temp_s5) + 0x28)) = 1;
                    func_8011D830((*(s32 *)((u8 *)(arg0) + 0x38)), temp_s5, local.spD7);
                    audioScheduleVolume((*(s32 *)((u8 *)(arg0) + 0x38)), temp_s5, local.spBA, temp_s0);
                    func_8011D8C0((*(s32 *)((u8 *)(arg0) + 0x38)), temp_s5, local.spD0);
                    func_8011D790((*(s32 *)((u8 *)(arg0) + 0x38)), temp_s5, (*(u8 *)((u8 *)(temp_s5) + 0x2F)));
                    local.spC0 = 6;
                    local.spC4 = temp_s5;
                    temp_f0 = (f64) ((f32) (*(s32 *)((u8 *)((*(void **)((u8 *)(temp_s1) + 0))) + 0)) / (*(f32 *)((u8 *)(temp_s5) + 0x24)));
                    if (temp_f20 < temp_f0) {
                        var_a2 = 0x7FFFFFFF;
                    } else {
                        var_a2 = (s32) temp_f0;
                    }
                    func_8011B60C(temp_s7, &local.spC0, var_a2);
                }
                break;
            case 1:
                if (((*(s32 *)((u8 *)(temp_s5) + 0x28)) == 1) && (temp_s1 != NULL)) {
                    temp_f0_2 = (f64) ((f32) (*(s32 *)((u8 *)((*(void **)((u8 *)(temp_s1) + 0))) + 8)) / (*(f32 *)((u8 *)(temp_s5) + 0x24)));
                    if (temp_f20 < temp_f0_2) {
                        var_a3 = 0x7FFFFFFF;
                    } else {
                        var_a3 = (s32) temp_f0_2;
                    }
                    audioScheduleVolume((*(s32 *)((u8 *)(arg0) + 0x38)), temp_s5, 0, var_a3);
                    if (var_a3 != 0) {
                        local.spC0 = 7;
                        local.spC4 = temp_s5;
                        func_8011B60C(temp_s7, &local.spC0, var_a3);
                        (*(s32 *)((u8 *)(temp_s5) + 0x28)) = 2;
                    } else {
                        func_8011DB80((*(s32 *)((u8 *)(arg0) + 0x38)), temp_s5);
                        func_8011D6E0((*(s32 *)((u8 *)(arg0) + 0x38)), temp_s5);
                        local.sp4C = var_s4;
                        func_8011C320((ListNode *)temp_s7, temp_s5);
block_45:
                        (*(s32 *)((u8 *)(temp_s5) + 0x28)) = 0;
                    }
                }
                break;
            case 2:
                temp_t6 = (*(u8 *)((u8 *)(var_s4) + 8));
                (*(u8 *)((u8 *)(temp_s5) + 0x2E)) = temp_t6;
                if (((*(s32 *)((u8 *)(temp_s5) + 0x28)) == 1) && (temp_s1 != NULL)) {
                    var_t0_2 = 0x7F;
                    var_v1_2 = ((temp_t6 & 0xFF) + (*(u8 *)((u8 *)(temp_s1) + 0xC))) - 0x40;
                    if (var_v1_2 <= 0) {
                        var_v1_2 = 0;
                    }
                    if (var_v1_2 < 0x7F) {
                        var_t0_2 = var_v1_2 & 0xFF;
                    }
                    func_8011D830((*(s32 *)((u8 *)(arg0) + 0x38)), temp_s5, var_t0_2 & 0xFF);
                }
                break;
            case 4:
                temp_f0_3 = (*(f32 *)((u8 *)(var_s4) + 8));
                (*(f32 *)((u8 *)(temp_s5) + 0x24)) = temp_f0_3;
                if ((f64) temp_f0_3 < D_80075D90) {
                    (*(f32 *)((u8 *)(temp_s5) + 0x24)) = (f32) D_auto_80075D98;
                }
                if ((*(s32 *)((u8 *)(temp_s5) + 0x28)) == 1) {
                    func_8011D8C0((*(s32 *)((u8 *)(arg0) + 0x38)), temp_s5, (*(f32 *)((u8 *)(temp_s5) + 0x24)));
                }
                break;
            case 8:
                temp_t9 = (*(u8 *)((u8 *)(var_s4) + 8));
                (*(u8 *)((u8 *)(temp_s5) + 0x2F)) = temp_t9;
                if ((*(s32 *)((u8 *)(temp_s5) + 0x28)) == 1) {
                    func_8011D790((*(s32 *)((u8 *)(arg0) + 0x38)), temp_s5, temp_t9 & 0xFF);
                }
                break;
            case 3:
                (*(s16 *)((u8 *)(temp_s5) + 0x2C)) = (s16) (*(u8 *)((u8 *)(var_s4) + 8));
                if (((*(s32 *)((u8 *)(temp_s5) + 0x28)) == 1) && (temp_s1 != NULL)) {
                    audioScheduleVolume((*(s32 *)((u8 *)(arg0) + 0x38)), temp_s5, (s16) ((s32) ((*(u8 *)((u8 *)((*(void **)((u8 *)(temp_s1) + 0))) + 0xD)) * (*(s16 *)((u8 *)(temp_s5) + 0x2C))) / 127), 0x3E8);
                }
                break;
            case 6:
                temp_a3_2 = (*(void **)((u8 *)(temp_s1) + 0));
                temp_v1 = (*(s32 *)((u8 *)(temp_a3_2) + 4));
                if (temp_v1 != -1) {
                    temp_f0_4 = (f64) ((f32) temp_v1 / (*(f32 *)((u8 *)(temp_s5) + 0x24)));
                    if (temp_f20 < temp_f0_4) {
                        var_a3_2 = 0x7FFFFFFF;
                    } else {
                        var_a3_2 = (s32) temp_f0_4;
                    }
                    audioScheduleVolume((*(s32 *)((u8 *)(arg0) + 0x38)), temp_s5, (s16) ((s32) ((*(u8 *)((u8 *)(temp_a3_2) + 0xD)) * (*(s16 *)((u8 *)(temp_s5) + 0x2C))) / 127), var_a3_2);
                    local.spC0 = 1;
                    local.spC4 = temp_s5;
                    func_8011B60C(temp_s7, &local.spC0, var_a3_2);
                }
                break;
            case 7:
                func_8011DB80((*(s32 *)((u8 *)(arg0) + 0x38)), temp_s5);
                func_8011D6E0((*(s32 *)((u8 *)(arg0) + 0x38)), temp_s5);
                local.sp4C = var_s4;
                func_8011C320((ListNode *)temp_s7, temp_s5);
                goto block_45;
            }
        }
        temp_v0 = func_8011B730(temp_s7, var_s4);
        (*(s32 *)((u8 *)(arg0) + 0x4C)) = temp_v0;
    } while (temp_v0 == 0);
    (*(s32 *)((u8 *)(arg0) + 0x50)) = (s32) ((*(s32 *)((u8 *)(arg0) + 0x50)) + temp_v0);
}
#else
INCLUDE_ASM("span_1000", func_8011C3AC);
#endif
#ifdef NON_MATCHING
void soundPlayerInit(void *arg0, void *arg1) {
    struct {
        void *sp28;
        u8 reserved2C[0x8];
        s16 sp34;
        u8 reserved36[0x12];
    } local;
    u32 var_v1;
    void *temp_a0;
    void *temp_a1;
    void *temp_v0;
    void *var_a0;

    (*(s32 *)((u8 *)(arg0) + 0x3C)) = -1;
    (*(s32 *)((u8 *)(arg0) + 0x48)) = 0x3E80;
    (*(u32 *)((u8 *)(arg0) + 0x44)) = (u32) (*(u32 *)((u8 *)(arg1) + 0));
    temp_v0 = audioHeapAllocate(0, 0, (*(s32 *)((u8 *)(arg1) + 8)), 1, (*(u32 *)((u8 *)(arg1) + 0)) * 0x30);
    (*(void **)((u8 *)(arg0) + 0x40)) = temp_v0;
    var_v1 = 0;
    var_a0 = temp_v0;
    if ((*(u32 *)((u8 *)(arg1) + 0)) != 0) {
        do {
            (*(s32 *)((u8 *)(var_a0) + 0x1C)) = 0;
            var_v1 += 1;
            var_a0 += 0x30;
        } while (var_v1 < (u32) (*(u32 *)((u8 *)(arg1) + 0)));
    }
    temp_a0 = arg0 + 0x14;
    temp_a1 = audioHeapAllocate(0, 0, (*(s32 *)((u8 *)(arg1) + 8)), 1, (*(s32 *)((u8 *)(arg1) + 4)) * 0x1C);
    local.sp28 = temp_a0;
    func_8011B7BC(temp_a0, temp_a1, (*(s32 *)((u8 *)(arg1) + 4)));
    (*(s32 *)((u8 *)(arg0) + 0)) = 0;
    (*(s32 **)((u8 *)(arg0) + 8)) = &func_8011C3AC;
    (*(void **)((u8 *)(arg0) + 4)) = arg0;
    (*(s32 *)((u8 *)(arg0) + 0x38)) = (s32) D_80145E10;
    func_8011D450(D_80145E10, arg0);
    local.sp34 = 5;
    func_8011B60C(temp_a0, &local.sp34, (*(s32 *)((u8 *)(arg0) + 0x48)));
    (*(s32 *)((u8 *)(arg0) + 0x4C)) = func_8011B730(local.sp28, arg0 + 0x28);
}
#else
INCLUDE_ASM("span_1000", soundPlayerInit);
#endif
