#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "shared/bt_span_1000_code_800f29f0.h"
#endif
#include "include_asm.h"

#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_800a9fc4.h"
#include <ultra64.h>
#include "span_1000/code_800aa098.h"

struct M;

void func_800AB91C(void) {
    osViSetSpecialFeatures(0x41);
}

void func_800AB93C(void) {
    osViSetSpecialFeatures(0x42);
}

/* func_800AB95C -- selects one of five modes, taking the mode's value from a five-entry table as the current value, and returns the mode that was set before. */


s32 func_800AB95C(u32 a) {
    int old = D_803275F0.mode;
    switch (a) {
    case 0: D_803275F0.mode = 0; D_803275F0.cur = D_803275F0.tbl[0]; break;
    case 1: D_803275F0.mode = 1; D_803275F0.cur = D_803275F0.tbl[1]; break;
    case 2: D_803275F0.mode = 2; D_803275F0.cur = D_803275F0.tbl[2]; break;
    case 3: D_803275F0.mode = 3; D_803275F0.cur = D_803275F0.tbl[3]; break;
    case 4: D_803275F0.mode = 4; D_803275F0.cur = D_803275F0.tbl[4]; break;
    }
    return old;
}

INCLUDE_DATA("span_1000", D_80073124);
#ifdef NON_MATCHING
void func_800ABAB8(s32 previous, s32 next);

void func_800AB9FC(s32 previous, s32 next) {
    func_80079064();
    switch (next) {
    case 1:
        D_803275F0.mode = 1;
        D_803275F0.cur = D_803275F0.tbl[1];
        break;
    case 2:
        if (previous == 15 || previous == 7 || previous == 8 ||
            previous == 1 || previous == 10 || previous == 3) {
            break;
        }
        func_800ABAB8(previous, next);
        break;
    case 5:
    case 6:
    case 9:
        func_800ABAB8(previous, next);
        break;
    }
}
#else
INCLUDE_ASM("span_1000", func_800AB9FC);
#endif

#ifdef NON_MATCHING
#include "game/screen_data.h"

void func_800ABAB8(s32 previous, s32 next) {
    s32 sp14;
    void *sp1C;
    ScreenCallback *sp24;
    Gfx *temp_a0;
    Gfx *temp_v1;
    s32 temp_s0;
    s32 temp_v0;
    s32 temp_v1_2;
    s32 var_a1;
    s32 var_a2;
    s32 var_s0;
    s32 var_s1;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    u32 temp_s3;
    u32 temp_s4;
    u8 *var_v0_4;
    u8 *var_v0_5;
    u8 *var_v1;
    u8 *var_v1_2;

    temp_s4 = D_auto_80327610 + 1;
    temp_v0 = temp_s4 & 1;
    temp_s3 = temp_v0 + 1;
    D_auto_80327610 = temp_v0;
    if (temp_s4 < 5U) {
        switch (D_auto_80327610) {
        case -1:
            D_803275F0.mode = 0;
            D_803275F4 = D_auto_803275FC;
            var_v0 = previous * 4;
            break;
        case 0:
            var_v1 = D_80327600;
            var_v0_2 = 1;
block_7:
            D_803275F0.mode = var_v0_2;
            D_803275F4 = var_v1;
            goto block_8;
        case 1:
            var_v1 = D_auto_80327604;
            var_v0_2 = 2;
            goto block_7;
        case 2:
            var_v1 = D_auto_80327608;
            var_v0_2 = 3;
            goto block_7;
        case 3:
            var_v1 = D_auto_8032760C;
            var_v0_2 = 4;
            goto block_7;
        }
    } else {
block_8:
        var_v0 = previous * 4;
    }
    D_auto_80327678[previous]();
    if (temp_s3 < 5U) {
        switch (temp_v0) {
        case -1:
            D_803275F0.mode = 0;
            D_803275F4 = D_auto_803275FC;
            var_a2 = previous < next;
            break;
        case 0:
            var_v1_2 = D_80327600;
            var_v0_3 = 1;
block_16:
            D_803275F0.mode = var_v0_3;
            D_803275F4 = var_v1_2;
            goto block_17;
        case 1:
            var_v1_2 = D_auto_80327604;
            var_v0_3 = 2;
            goto block_16;
        case 2:
            var_v1_2 = D_auto_80327608;
            var_v0_3 = 3;
            goto block_16;
        case 3:
            var_v1_2 = D_auto_8032760C;
            var_v0_3 = 4;
            goto block_16;
        }
    } else {
block_17:
        var_a2 = previous < next;
    }
    var_s1 = 0;
    temp_s0 = next * 4;
    sp14 = var_a2;
    D_auto_80327678[next]();
    sp1C = (temp_s4 * 4) + &D_80073180;
    sp24 = &D_auto_80327620[previous];
    do {
        func_8007D850();
        temp_a0 = D_803276D0 + (D_803276D8 * 0x11000);
        D_803276D4 = temp_a0;
        var_a1 = var_s1;
        if (sp14 != 0) {
            var_a1 = -var_s1;
            var_s0 = var_a1 + 0x140;
        } else {
            var_s0 = var_s1 - 0x140;
        }
        D_auto_803275F8 = var_a1;
        if (temp_s4 < 5U) {
            switch (D_auto_80327610) {
            case -1:
                var_v0_4 = D_auto_803275FC;
                D_803275F0.mode = 0;
                break;
            case 0:
                var_v0_4 = D_80327600;
                D_803275F0.mode = 1;
                break;
            case 1:
                var_v0_4 = D_auto_80327604;
                D_803275F0.mode = 2;
                break;
            case 2:
                var_v0_4 = D_auto_80327608;
                D_803275F0.mode = 3;
                break;
            case 3:
                var_v0_4 = D_auto_8032760C;
                D_803275F0.mode = 4;
                break;
            }
            D_803275F4 = var_v0_4;
        }
        D_auto_80327674 = 1;
        (*sp24)(D_auto_80073194);
        D_auto_803275F8 = var_s0;
        if (temp_s3 < 5U) {
            switch (temp_v0) {
            case -1:
                var_v0_5 = D_auto_803275FC;
                D_803275F0.mode = 0;
                break;
            case 0:
                var_v0_5 = D_80327600;
                D_803275F0.mode = 1;
                break;
            case 1:
                var_v0_5 = D_auto_80327604;
                D_803275F0.mode = 2;
                break;
            case 2:
                var_v0_5 = D_auto_80327608;
                D_803275F0.mode = 3;
                break;
            case 3:
                var_v0_5 = D_auto_8032760C;
                D_803275F0.mode = 4;
                break;
            }
            D_803275F4 = var_v0_5;
        }
        D_auto_80327674 = 0;
        var_s1 += 8;
        D_auto_80327620[next](0);
        temp_v1 = D_803276D4;
        D_803276D4 = temp_v1 + 1;
        temp_v1->words.w0 = 0xB8000000;
        temp_v1->words.w1 = 0;
        func_8007EEF8(D_803276D0 + (D_803276D8 * 0x11000));
        temp_v1_2 = D_803276D8 + 1;
        D_803276D8 = temp_v1_2 & -(temp_v1_2 < 3);
        func_8007968C();
        func_8007D998();
    } while (var_s1 < 0x140);
    D_auto_803275F8 = 0;
    D_auto_80327674 = 1;
}
#else
INCLUDE_ASM("span_1000", func_800ABAB8);
#endif
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_800a9fc4.h"

void func_800ABF1C(void) {
    func_800796F0(0x26, 0);
}

void func_800ABF40(void) {
    func_800799D0(func_800796F0(0x26, 0), 0x4AAA);
}

void func_800ABF70(void) {
    func_800799D0(func_800796F0(0x26, 0), 0x6200);
}

/* func_800ABFA0 -- does nothing.
 *
 * Two words: the return and an empty delay slot. The cartridge keeps the entry point, so
 * something calls it; what it was meant to do, if anything, is not in the image.
 */

void func_800ABFA0(void) {
}

#ifdef NON_MATCHING
void func_800ABFA8(void) {
    func_801053B0(1);
}
#else
INCLUDE_ASM("span_1000", func_800ABFA8);
#endif
#include "game/sys_80076000.h"
#include "shared/bt_menu_render.h"

void func_800ABFD0(void) {
    func_800F4DFC(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, 0xFF);
    func_8010698C(&D_803276D4);
    func_8010555C(0xC8, 0xC8, 0xC8, 0xFF);
    func_801054E0(1);
    func_8010552C(0, 0x55);
    func_80105A50(&D_803276D4, &D_800731B0, 0, 0x140);
}

#ifdef NON_MATCHING
s32 func_800AC070(void) {
    u64 next = 0;
    u64 now;

    func_801053B0(1);
    do {
        do {
            func_8007D850();
            D_803276D4 = D_803276D0 + D_803276D8 * (0x11000 / sizeof(Gfx));
            func_800ABFD0();
            gSPEndDisplayList(D_803276D4++);
            func_8007EEF8(D_803276D0 + D_803276D8 * (0x11000 / sizeof(Gfx)));
            if (++D_803276D8 >= 3) {
                D_803276D8 = 0;
            }
            func_8007968C();
            func_8007D998();
            now = osGetTime() * 1000000ULL / D_80145DA0;
        } while (now <= next);
        func_800A90E0();
        next = now + 500000;
    } while (D_80126714 == 0);
    return 0;
}
#else
INCLUDE_ASM("span_1000", func_800AC070);
#endif

INCLUDE_ASM("span_1000", func_800AC2C8);
#include "shared/audio_callbacks.h"
#include "shared/bt_span_1000_code_800abfd0.h"
#include "span_1000/code_800abfd0.h"



              /* size 0x0 */


void func_800AC2D0(void) {
    D_803276E0 = 0;
}

#ifdef NON_MATCHING
#include "game/cart_boot.h"

static void menuLoadScene(u8 *start, u8 *end, u32 capacity) {
    u32 size = end - start;

    cartDmaRead(start, D_auto_80327604, size);
    func_800F4F60(size, D_auto_80327604, capacity, D_803275F4);
}

static u64 menuTimeUsec(void) {
    return osGetTime() * 1000000ULL / D_80145DA0;
}

void func_800AC2E0(void) {
    s32 music;

    D_80327B44 = 0;
    switch (D_803276E0) {
    case 0: menuLoadScene(&D_auto_B04B4B00, &D_auto_B04C1930, 240000); break;
    case 4: menuLoadScene(&D_auto_B04C1930, &D_auto_B04E46E0, 240000); break;
    case 9: menuLoadScene(&D_auto_B04E46E0, &D_auto_B050D930, 300000); break;
    case 14: menuLoadScene(&D_auto_B050D930, &D_auto_B0533870, 240000); break;
    }
    func_801053B0(1);
    D_80327B21 = D_80327B20 = 0;
    switch (D_803276E0) {
    case 0:
        func_80079BD4();
        D_80327708 = 0;
        D_803276E1 = 0xFF;
        D_803276F0 = 0;
        D_803276F8 = menuTimeUsec() + 7000000;
        D_803276E8 = menuTimeUsec() + 2000000;
        D_80327700 = menuTimeUsec() + 5000000;
        return;
    case 4:
        D_803276E0 = 5;
        D_8032780C = 0;
        D_803277E0 = menuTimeUsec() + 12000000;
        D_803277E8 = menuTimeUsec();
        D_803277F0 = menuTimeUsec() + 4000000;
        D_803277F8 = menuTimeUsec() + 8000000;
        D_80327800 = menuTimeUsec() + 9000000;
        D_8032780B = D_8032780A = D_80327809 = D_80327808 = 0;
        D_80327810 = func_800B9C0C((u8 *)&D_80132634);
        D_80327814 = func_800B9C0C((u8 *)&D_80132660);
        D_80327818 = func_800B9C0C((u8 *)&D_8013269C);
        D_80327B30 = 0;
        if (D_80327B34 != -1) {
            func_800798C0(D_80327B34);
        }
        D_80327B38 = func_800B9C34(40, 0x7000);
        D_80327B34 = func_800B9C34(36, 0x7000);
        return;
    case 9:
        D_803276E0 = 10;
        D_803278E8 = menuTimeUsec();
        D_803278E0 = menuTimeUsec() + 9000000;
        D_80327900 = menuTimeUsec();
        D_80327908 = menuTimeUsec() + 3000000;
        D_80327910 = menuTimeUsec() + 6000000;
        D_80327918 = menuTimeUsec() + 6000000;
        D_80327920 = D_80327921 = D_80327922 = 0;
        D_803278F0 = 0;
        if (D_80327B34 != -1) {
            func_800798C0(D_80327B34);
            D_80327B34 = -1;
        }
        music = 11;
        break;
    case 14:
        D_803276E0 = 15;
        D_80327A6C = func_800B9C0C((u8 *)&D_80132C9C);
        D_80327A60 = menuTimeUsec();
        D_80327A58 = menuTimeUsec() + 9000000;
        D_80327A78 = menuTimeUsec();
        D_80327A80 = menuTimeUsec() + 3000000;
        D_80327A88 = menuTimeUsec() + 6000000;
        D_80327A92 = D_80327A91 = D_80327A90 = 0;
        D_80327A68 = 0;
        music = 6;
        break;
    default:
        return;
    }
    func_80079BD4();
    func_80079BB4(music);
    func_80079BF4((s16)((u32)D_80125794 << 12));
}
#else
INCLUDE_ASM("span_1000", func_800AC2E0);
#endif
#ifdef NON_MATCHING
void func_800AD340(void) {
    Gfx *temp_v0;

    temp_v0 = D_803276D4;
    (*(s32 *)((u8 *)(temp_v0) + 8)) = 0xBA000E02;
    (*(s32 *)((u8 *)(temp_v0) + 0xC)) = 0x8000;
    (*(s32 *)((u8 *)(temp_v0) + 0x10)) = 0xFC119623;
    (*(s32 *)((u8 *)(temp_v0) + 0x18)) = 0xFA000101;
    temp_v0->words.w0 = 0xB900031D;
    temp_v0->words.w1 = 0x504240;
    (*(s32 *)((u8 *)(temp_v0) + 0x14)) = 0xFF2FFFFF;
    (*(s32 *)((u8 *)(temp_v0) + 0x1C)) = (s32) (D_8032770C | ~0xFF);
    (*(s32 *)((u8 *)(temp_v0) + 0x20)) = 0xFD100000;
    D_803276D4 = temp_v0 + 8;
    D_803276D4 = temp_v0 + 0x10;
    D_803276D4 = temp_v0 + 0x18;
    D_803276D4 = temp_v0 + 0x20;
    D_803276D4 = temp_v0 + 0x28;
    D_803276D4 = temp_v0 + 0x30;
    (*(s32 *)((u8 *)(temp_v0) + 0x28)) = 0xE8000000;
    D_803276D4 = temp_v0 + 0x38;
    (*(s32 *)((u8 *)(temp_v0) + 0x34)) = 0x07000000;
    D_803276D4 = temp_v0 + 0x40;
    (*(s32 *)((u8 *)(temp_v0) + 0x38)) = 0xE6000000;
    D_803276D4 = temp_v0 + 0x48;
    (*(s32 *)((u8 *)(temp_v0) + 0x40)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x2C)) = 0;
    (*(s32 *)((u8 *)(temp_v0) + 0x30)) = 0xF5000100;
    (*(s32 *)((u8 *)(temp_v0) + 0x3C)) = 0;
    (*(s32 *)((u8 *)(temp_v0) + 0x44)) = 0x073FC000;
    D_803276D4 = temp_v0 + 0x50;
    (*(s32 *)((u8 *)(temp_v0) + 0x48)) = 0xE7000000;
    (*(u8 **)((u8 *)(temp_v0) + 0x24)) = &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 4))];
    (*(s32 *)((u8 *)(temp_v0) + 0x4C)) = 0;
    func_800F3D40(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 4))] + 0x200, 2, 1, 0x140, 0xF0, 0x20, 0x20, 0, 0, 0x140, 0xF0, 0, 0, D_800731D8, D_800731D8);
    func_8010698C(&D_803276D4);
    func_8010555C(0xC8, 0xC8, 0xC8, D_8032770C);
    func_8010552C(0, 0x3A);
    func_80105D90(&D_803276D4, &D_80132310, 0xC, 0xC, 0, 0x140);
    func_800F4DFC(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, D_80327730);
}
#else
INCLUDE_ASM("span_1000", func_800AD340);
#endif
#ifdef NON_MATCHING
void func_800AD5A0(void) {
    Gfx *temp_v0;

    temp_v0 = D_803276D4;
    (*(s32 *)((u8 *)(temp_v0) + 8)) = 0xBA000E02;
    (*(s32 *)((u8 *)(temp_v0) + 0xC)) = 0x8000;
    (*(s32 *)((u8 *)(temp_v0) + 0x1C)) = -1;
    temp_v0->words.w0 = 0xB900031D;
    temp_v0->words.w1 = 0x504240;
    (*(s32 *)((u8 *)(temp_v0) + 0x10)) = 0xFC119623;
    (*(s32 *)((u8 *)(temp_v0) + 0x14)) = 0xFF2FFFFF;
    (*(s32 *)((u8 *)(temp_v0) + 0x18)) = 0xFA000101;
    (*(s32 *)((u8 *)(temp_v0) + 0x20)) = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0) + 0x28)) = 0xE8000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x34)) = 0x07000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x38)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x40)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x48)) = 0xE7000000;
    D_803276D4 = temp_v0 + 8;
    D_803276D4 = temp_v0 + 0x10;
    D_803276D4 = temp_v0 + 0x18;
    D_803276D4 = temp_v0 + 0x20;
    D_803276D4 = temp_v0 + 0x28;
    (*(s32 *)((u8 *)(temp_v0) + 0x2C)) = 0;
    (*(s32 *)((u8 *)(temp_v0) + 0x30)) = 0xF5000100;
    (*(s32 *)((u8 *)(temp_v0) + 0x3C)) = 0;
    (*(s32 *)((u8 *)(temp_v0) + 0x44)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0) + 0x4C)) = 0;
    D_803276D4 = temp_v0 + 0x30;
    (*(u8 **)((u8 *)(temp_v0) + 0x24)) = &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 8))];
    D_803276D4 = temp_v0 + 0x38;
    D_803276D4 = temp_v0 + 0x40;
    D_803276D4 = temp_v0 + 0x48;
    D_803276D4 = temp_v0 + 0x50;
    func_800F3D40(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 8))] + 0x200, 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, D_800731DC, D_800731DC);
    func_8010698C(&D_803276D4);
    func_8010555C(0xC8, 0xC8, 0xC8, 0xFF);
    func_8010552C(0, 0x96);
    func_80105D90(&D_803276D4, &D_8013246C, 1, 0xC, 0, 0x140);
    func_800F4DFC(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, D_80327764);
    func_800F4DFC(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, D_80327760);
}
#else
INCLUDE_ASM("span_1000", func_800AD5A0);
#endif
#ifdef NON_MATCHING
void func_800AD828(void) {
    s32 *var_a1;
    f32 temp_f20;
    Gfx *temp_v0;
    Gfx *temp_v0_2;
    Gfx *temp_v0_3;

    temp_v0 = D_803276D4;
    temp_f20 = D_800731E0;
    temp_v0[1].words.w0 = 0xBA000E02;
    temp_v0[1].words.w1 = 0x8000;
    temp_v0[0].words.w0 = 0xB900031D;
    temp_v0[0].words.w1 = 0x504240;
    temp_v0[2].words.w0 = 0xFC119623;
    temp_v0[2].words.w1 = 0xFF2FFFFF;
    temp_v0[3].words.w0 = 0xFA000101;
    temp_v0[3].words.w1 = (s32) (D_80327794 | ~0xFF);
    temp_v0[4].words.w0 = 0xFD100000;
    D_803276D4 = temp_v0 + 6;
    temp_v0[5].words.w0 = 0xE8000000;
    D_803276D4 = temp_v0 + 7;
    temp_v0[5].words.w1 = 0;
    temp_v0[6].words.w0 = 0xF5000100;
    temp_v0[6].words.w1 = 0x07000000;
    D_803276D4 = temp_v0 + 9;
    temp_v0[7].words.w0 = 0xE6000000;
    temp_v0[7].words.w1 = 0;
    temp_v0[8].words.w0 = 0xF0000000;
    temp_v0[8].words.w1 = 0x073FC000;
    D_803276D4 = temp_v0 + 10;
    temp_v0[9].words.w0 = 0xE7000000;
    temp_v0[4].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 0xC)) + D_803275F4);
    temp_v0[9].words.w1 = 0;
    func_800F3D40(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 0xC)) + D_803275F4 + 0x200, 2, 1, 0x54, 0x72, 0x20, 0x20, 0x22, 0x13, 0x54, 0x72, 0, 0, temp_f20, temp_f20);
    temp_v0_2 = D_803276D4;
    temp_v0_2[0].words.w0 = 0xFA000101;
    temp_v0_2[0].words.w1 = (s32) (D_80327795 | ~0xFF);
    temp_v0_2[1].words.w0 = 0xFD100000;
    temp_v0_2[2].words.w0 = 0xE8000000;
    temp_v0_2[3].words.w1 = 0x07000000;
    temp_v0_2[2].words.w1 = 0;
    temp_v0_2[3].words.w0 = 0xF5000100;
    temp_v0_2[4].words.w0 = 0xE6000000;
    temp_v0_2[4].words.w1 = 0;
    temp_v0_2[5].words.w0 = 0xF0000000;
    temp_v0_2[5].words.w1 = 0x073FC000;
    temp_v0_2[6].words.w0 = 0xE7000000;
    temp_v0_2[6].words.w1 = 0;
    temp_v0_2[1].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 0x10)) + D_803275F4);
    D_803276D4 = temp_v0_2 + 7;
    func_800F3D40(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 0x10)) + D_803275F4 + 0x200, 2, 1, 0x54, 0x72, 0x20, 0x20, 0x76, 0x13, 0x54, 0x72, 0, 0, temp_f20, temp_f20);
    temp_v0_3 = D_803276D4;
    temp_v0_3[0].words.w0 = 0xFA000101;
    temp_v0_3[0].words.w1 = (s32) (D_80327796 | ~0xFF);
    temp_v0_3[1].words.w0 = 0xFD100000;
    temp_v0_3[2].words.w0 = 0xE8000000;
    temp_v0_3[3].words.w1 = 0x07000000;
    temp_v0_3[2].words.w1 = 0;
    temp_v0_3[3].words.w0 = 0xF5000100;
    temp_v0_3[4].words.w0 = 0xE6000000;
    temp_v0_3[4].words.w1 = 0;
    temp_v0_3[5].words.w0 = 0xF0000000;
    temp_v0_3[5].words.w1 = 0x073FC000;
    temp_v0_3[6].words.w0 = 0xE7000000;
    temp_v0_3[6].words.w1 = 0;
    temp_v0_3[1].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 0x14)) + D_803275F4);
    D_803276D4 = temp_v0_3 + 7;
    func_800F3D40(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 0x14)) + D_803275F4 + 0x200, 2, 1, 0x54, 0x72, 0x20, 0x20, 0xCA, 0x13, 0x54, 0x72, 0, 0, temp_f20, temp_f20);
    func_8010698C(&D_803276D4);
    func_8010555C(0xC8, 0xC8, 0xC8, 0xFF);
    func_8010552C(0, 0x96);
    switch (D_80327790) {
    case 0:
        var_a1 = &D_80132490;
block_10:
        func_80105D90(&D_803276D4, var_a1, 1, 0xC, 0, 0x140);
        return;
    case 1:
        var_a1 = &D_801324A0;
        goto block_10;
    case 2:
        func_80105D90(&D_803276D4, &D_auto_801324C4, 1, 0xC, 0, 0x140);
        func_800F4DFC(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, D_80327734);
        return;
    }
}
#else
INCLUDE_ASM("span_1000", func_800AD828);
#endif

#ifdef NON_MATCHING
void func_800ADD70(void) {
    s32 *var_a1;
    f32 temp_f20;
    Gfx *temp_v0;
    Gfx *temp_v0_2;
    Gfx *temp_v0_3;

    temp_v0 = D_803276D4;
    temp_f20 = D_800731E4;
    temp_v0[1].words.w0 = 0xBA000E02;
    temp_v0[1].words.w1 = 0x8000;
    temp_v0[0].words.w0 = 0xB900031D;
    temp_v0[0].words.w1 = 0x504240;
    temp_v0[2].words.w0 = 0xFC119623;
    temp_v0[2].words.w1 = 0xFF2FFFFF;
    temp_v0[3].words.w0 = 0xFA000101;
    temp_v0[3].words.w1 = (s32) (D_80327808 | ~0xFF);
    temp_v0[4].words.w0 = 0xFD100000;
    D_803276D4 = temp_v0 + 6;
    temp_v0[5].words.w0 = 0xE8000000;
    D_803276D4 = temp_v0 + 7;
    temp_v0[5].words.w1 = 0;
    temp_v0[6].words.w0 = 0xF5000100;
    temp_v0[6].words.w1 = 0x07000000;
    D_803276D4 = temp_v0 + 9;
    temp_v0[7].words.w0 = 0xE6000000;
    temp_v0[7].words.w1 = 0;
    temp_v0[8].words.w0 = 0xF0000000;
    temp_v0[8].words.w1 = 0x073FC000;
    D_803276D4 = temp_v0 + 10;
    temp_v0[9].words.w0 = 0xE7000000;
    temp_v0[4].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 4)) + D_803275F4);
    temp_v0[9].words.w1 = 0;
    func_800F3D40(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 4)) + D_803275F4 + 0x200, 2, 1, 0x54, 0x72, 0x20, 0x20, 0x22, 0x13, 0x54, 0x72, 0, 0, temp_f20, temp_f20);
    temp_v0_2 = D_803276D4;
    temp_v0_2[0].words.w0 = 0xFA000101;
    temp_v0_2[0].words.w1 = (s32) (D_80327809 | ~0xFF);
    temp_v0_2[1].words.w0 = 0xFD100000;
    temp_v0_2[2].words.w0 = 0xE8000000;
    temp_v0_2[3].words.w1 = 0x07000000;
    temp_v0_2[2].words.w1 = 0;
    temp_v0_2[3].words.w0 = 0xF5000100;
    temp_v0_2[4].words.w0 = 0xE6000000;
    temp_v0_2[4].words.w1 = 0;
    temp_v0_2[5].words.w0 = 0xF0000000;
    temp_v0_2[5].words.w1 = 0x073FC000;
    temp_v0_2[6].words.w0 = 0xE7000000;
    temp_v0_2[6].words.w1 = 0;
    temp_v0_2[1].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 8)) + D_803275F4);
    D_803276D4 = temp_v0_2 + 7;
    func_800F3D40(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 8)) + D_803275F4 + 0x200, 2, 1, 0x54, 0x72, 0x20, 0x20, 0x76, 0x13, 0x54, 0x72, 0, 0, temp_f20, temp_f20);
    temp_v0_3 = D_803276D4;
    temp_v0_3[0].words.w0 = 0xFA000101;
    temp_v0_3[0].words.w1 = (s32) (D_8032780A | ~0xFF);
    temp_v0_3[1].words.w0 = 0xFD100000;
    temp_v0_3[2].words.w0 = 0xE8000000;
    temp_v0_3[3].words.w1 = 0x07000000;
    temp_v0_3[2].words.w1 = 0;
    temp_v0_3[3].words.w0 = 0xF5000100;
    temp_v0_3[4].words.w0 = 0xE6000000;
    temp_v0_3[4].words.w1 = 0;
    temp_v0_3[5].words.w0 = 0xF0000000;
    temp_v0_3[5].words.w1 = 0x073FC000;
    temp_v0_3[6].words.w0 = 0xE7000000;
    temp_v0_3[6].words.w1 = 0;
    temp_v0_3[1].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 0xC)) + D_803275F4);
    D_803276D4 = temp_v0_3 + 7;
    func_800F3D40(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 0xC)) + D_803275F4 + 0x200, 2, 1, 0x54, 0x72, 0x20, 0x20, 0xCA, 0x13, 0x54, 0x72, 0, 0, temp_f20, temp_f20);
    func_8010698C(&D_803276D4);
    func_8010555C(0xC8, 0xC8, 0xC8, 0xFF);
    func_8010552C(0x28, 0x96);
    switch (D_8032780C) {
    case 0:
        var_a1 = &D_80132634;
block_10:
        func_80105C68(&D_803276D4, var_a1, 2, 0xC, D_80327B30);
        return;
    case 1:
        var_a1 = &D_80132660;
        goto block_10;
    case 2:
        func_80105C68(&D_803276D4, &D_8013269C, 1, 0xC, D_80327B30);
        func_800F4DFC(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, (s32) D_8032780B);
        return;
    }
}
#else
INCLUDE_ASM("span_1000", func_800ADD70);
#endif

#ifdef NON_MATCHING
void func_800AE2B8(void) {
    s32 *var_a1;
    f32 temp_f20;
    Gfx *temp_v0;
    Gfx *temp_v0_2;
    Gfx *temp_v0_3;

    temp_v0 = D_803276D4;
    temp_f20 = D_800731E8;
    temp_v0[1].words.w0 = 0xBA000E02;
    temp_v0[1].words.w1 = 0x8000;
    temp_v0[0].words.w0 = 0xB900031D;
    temp_v0[0].words.w1 = 0x504240;
    temp_v0[2].words.w0 = 0xFC119623;
    temp_v0[2].words.w1 = 0xFF2FFFFF;
    temp_v0[3].words.w0 = 0xFA000101;
    temp_v0[3].words.w1 = (s32) (D_80327848 | ~0xFF);
    temp_v0[4].words.w0 = 0xFD100000;
    D_803276D4 = temp_v0 + 6;
    temp_v0[5].words.w0 = 0xE8000000;
    D_803276D4 = temp_v0 + 7;
    temp_v0[5].words.w1 = 0;
    temp_v0[6].words.w0 = 0xF5000100;
    temp_v0[6].words.w1 = 0x07000000;
    D_803276D4 = temp_v0 + 9;
    temp_v0[7].words.w0 = 0xE6000000;
    temp_v0[7].words.w1 = 0;
    temp_v0[8].words.w0 = 0xF0000000;
    temp_v0[8].words.w1 = 0x073FC000;
    D_803276D4 = temp_v0 + 10;
    temp_v0[9].words.w0 = 0xE7000000;
    temp_v0[4].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 0x10)) + D_803275F4);
    temp_v0[9].words.w1 = 0;
    func_800F3D40(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 0x10)) + D_803275F4 + 0x200, 2, 1, 0x54, 0x72, 0x20, 0x20, 0x22, 0x13, 0x54, 0x72, 0, 0, temp_f20, temp_f20);
    temp_v0_2 = D_803276D4;
    temp_v0_2[0].words.w0 = 0xFA000101;
    temp_v0_2[0].words.w1 = (s32) (D_80327849 | ~0xFF);
    temp_v0_2[1].words.w0 = 0xFD100000;
    temp_v0_2[2].words.w0 = 0xE8000000;
    temp_v0_2[3].words.w1 = 0x07000000;
    temp_v0_2[2].words.w1 = 0;
    temp_v0_2[3].words.w0 = 0xF5000100;
    temp_v0_2[4].words.w0 = 0xE6000000;
    temp_v0_2[4].words.w1 = 0;
    temp_v0_2[5].words.w0 = 0xF0000000;
    temp_v0_2[5].words.w1 = 0x073FC000;
    temp_v0_2[6].words.w0 = 0xE7000000;
    temp_v0_2[6].words.w1 = 0;
    temp_v0_2[1].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 0x14)) + D_803275F4);
    D_803276D4 = temp_v0_2 + 7;
    func_800F3D40(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 0x14)) + D_803275F4 + 0x200, 2, 1, 0x54, 0x72, 0x20, 0x20, 0x76, 0x13, 0x54, 0x72, 0, 0, temp_f20, temp_f20);
    temp_v0_3 = D_803276D4;
    temp_v0_3[0].words.w0 = 0xFA000101;
    temp_v0_3[0].words.w1 = (s32) (D_8032784A | ~0xFF);
    temp_v0_3[1].words.w0 = 0xFD100000;
    temp_v0_3[2].words.w0 = 0xE8000000;
    temp_v0_3[3].words.w1 = 0x07000000;
    temp_v0_3[2].words.w1 = 0;
    temp_v0_3[3].words.w0 = 0xF5000100;
    temp_v0_3[4].words.w0 = 0xE6000000;
    temp_v0_3[4].words.w1 = 0;
    temp_v0_3[5].words.w0 = 0xF0000000;
    temp_v0_3[5].words.w1 = 0x073FC000;
    temp_v0_3[6].words.w0 = 0xE7000000;
    temp_v0_3[6].words.w1 = 0;
    temp_v0_3[1].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 0x18)) + D_803275F4);
    D_803276D4 = temp_v0_3 + 7;
    func_800F3D40(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 0x18)) + D_803275F4 + 0x200, 2, 1, 0x54, 0x72, 0x20, 0x20, 0xCA, 0x13, 0x54, 0x72, 0, 0, temp_f20, temp_f20);
    func_8010698C(&D_803276D4);
    func_8010555C(0xC8, 0xC8, 0xC8, 0xFF);
    func_8010552C(0x28, 0x96);
    switch (D_8032784C) {
    case 0:
        var_a1 = &D_801326C4;
block_10:
        func_80105C68(&D_803276D4, var_a1, 2, 0xC, D_80327B30);
        return;
    case 1:
        var_a1 = &D_80132704;
        goto block_10;
    case 2:
        func_80105C68(&D_803276D4, &D_8013273C, 1, 0xC, D_80327B30);
        func_800F4DFC(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, (s32) D_8032784B);
        return;
    }
}
#else
INCLUDE_ASM("span_1000", func_800AE2B8);
#endif

#ifdef NON_MATCHING
void func_800AE800(void) {
    Gfx *temp_v0;

    temp_v0 = D_803276D4;
    (*(s32 *)((u8 *)(temp_v0) + 8)) = 0xBA000E02;
    (*(s32 *)((u8 *)(temp_v0) + 0xC)) = 0x8000;
    (*(s32 *)((u8 *)(temp_v0) + 0x1C)) = -1;
    temp_v0->words.w0 = 0xB900031D;
    temp_v0->words.w1 = 0x504240;
    (*(s32 *)((u8 *)(temp_v0) + 0x10)) = 0xFC119623;
    (*(s32 *)((u8 *)(temp_v0) + 0x14)) = 0xFF2FFFFF;
    (*(s32 *)((u8 *)(temp_v0) + 0x18)) = 0xFA000101;
    (*(s32 *)((u8 *)(temp_v0) + 0x20)) = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0) + 0x28)) = 0xE8000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x34)) = 0x07000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x38)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x40)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x48)) = 0xE7000000;
    D_803276D4 = temp_v0 + 8;
    D_803276D4 = temp_v0 + 0x10;
    D_803276D4 = temp_v0 + 0x18;
    D_803276D4 = temp_v0 + 0x20;
    D_803276D4 = temp_v0 + 0x28;
    D_803276D4 = temp_v0 + 0x30;
    (*(s32 *)((u8 *)(temp_v0) + 0x2C)) = 0;
    (*(s32 *)((u8 *)(temp_v0) + 0x30)) = 0xF5000100;
    (*(s32 *)((u8 *)(temp_v0) + 0x3C)) = 0;
    (*(s32 *)((u8 *)(temp_v0) + 0x44)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0) + 0x4C)) = 0;
    D_803276D4 = temp_v0 + 0x38;
    (*(u8 **)((u8 *)(temp_v0) + 0x24)) = &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x1C))];
    D_803276D4 = temp_v0 + 0x40;
    D_803276D4 = temp_v0 + 0x48;
    D_803276D4 = temp_v0 + 0x50;
    func_800F3D40(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x1C))] + 0x200, 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, D_800731EC, D_800731EC);
    func_8010698C(&D_803276D4);
    func_8010555C(0xC8, 0xC8, 0xC8, 0xFF);
    func_8010552C(0x28, 0x96);
    func_80105D90(&D_803276D4, (u8 *) D_80132754, 1, 0xC, 0, 0x140);
    func_800F4DFC(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, D_80327880);
}
#else
INCLUDE_ASM("span_1000", func_800AE800);
#endif
#ifdef NON_MATCHING
void func_800AEA50(void) {
    s32 *var_a1;
    s32 var_a2;
    f32 temp_f20;
    Gfx *temp_v0;
    Gfx *temp_v0_2;
    Gfx *temp_v0_3;

    temp_v0 = D_803276D4;
    temp_f20 = D_800731F0;
    temp_v0[1].words.w0 = 0xBA000E02;
    temp_v0[1].words.w1 = 0x8000;
    temp_v0[0].words.w0 = 0xB900031D;
    temp_v0[0].words.w1 = 0x504240;
    temp_v0[2].words.w0 = 0xFC119623;
    temp_v0[2].words.w1 = 0xFF2FFFFF;
    temp_v0[3].words.w0 = 0xFA000101;
    temp_v0[3].words.w1 = (s32) (D_803278B8 | ~0xFF);
    temp_v0[4].words.w0 = 0xFD100000;
    D_803276D4 = temp_v0 + 6;
    temp_v0[5].words.w0 = 0xE8000000;
    D_803276D4 = temp_v0 + 7;
    temp_v0[5].words.w1 = 0;
    temp_v0[6].words.w0 = 0xF5000100;
    temp_v0[6].words.w1 = 0x07000000;
    D_803276D4 = temp_v0 + 9;
    temp_v0[7].words.w0 = 0xE6000000;
    temp_v0[7].words.w1 = 0;
    temp_v0[8].words.w0 = 0xF0000000;
    temp_v0[8].words.w1 = 0x073FC000;
    D_803276D4 = temp_v0 + 10;
    temp_v0[9].words.w0 = 0xE7000000;
    temp_v0[4].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 0x20)) + D_803275F4);
    temp_v0[9].words.w1 = 0;
    func_800F3D40(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 0x20)) + D_803275F4 + 0x200, 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, temp_f20, temp_f20);
    temp_v0_2 = D_803276D4;
    temp_v0_2[0].words.w0 = 0xFA000101;
    temp_v0_2[0].words.w1 = (s32) (D_803278B9 | ~0xFF);
    temp_v0_2[1].words.w0 = 0xFD100000;
    temp_v0_2[2].words.w0 = 0xE8000000;
    temp_v0_2[3].words.w1 = 0x07000000;
    temp_v0_2[2].words.w1 = 0;
    temp_v0_2[3].words.w0 = 0xF5000100;
    temp_v0_2[4].words.w0 = 0xE6000000;
    temp_v0_2[4].words.w1 = 0;
    temp_v0_2[5].words.w0 = 0xF0000000;
    temp_v0_2[5].words.w1 = 0x073FC000;
    temp_v0_2[6].words.w0 = 0xE7000000;
    temp_v0_2[6].words.w1 = 0;
    temp_v0_2[1].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 0x24)) + D_803275F4);
    D_803276D4 = temp_v0_2 + 7;
    func_800F3D40(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 0x24)) + D_803275F4 + 0x200, 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, temp_f20, temp_f20);
    temp_v0_3 = D_803276D4;
    temp_v0_3[0].words.w0 = 0xFA000101;
    temp_v0_3[0].words.w1 = (s32) (D_803278BA | ~0xFF);
    temp_v0_3[1].words.w0 = 0xFD100000;
    temp_v0_3[2].words.w0 = 0xE8000000;
    temp_v0_3[3].words.w1 = 0x07000000;
    temp_v0_3[2].words.w1 = 0;
    temp_v0_3[3].words.w0 = 0xF5000100;
    temp_v0_3[4].words.w0 = 0xE6000000;
    temp_v0_3[4].words.w1 = 0;
    temp_v0_3[5].words.w0 = 0xF0000000;
    temp_v0_3[5].words.w1 = 0x073FC000;
    temp_v0_3[6].words.w0 = 0xE7000000;
    temp_v0_3[6].words.w1 = 0;
    temp_v0_3[1].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 0x28)) + D_803275F4);
    D_803276D4 = temp_v0_3 + 7;
    func_800F3D40(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 0x28)) + D_803275F4 + 0x200, 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, temp_f20, temp_f20);
    func_8010698C(&D_803276D4);
    func_8010555C(0xC8, 0xC8, 0xC8, 0xFF);
    func_8010552C(0x28, 0x96);
    switch (D_803278BC) {
    case 0:
        var_a1 = &D_80132778;
        var_a2 = 2;
block_10:
        func_80105D90(&D_803276D4, var_a1, var_a2, 0xC, 0, 0x140);
        return;
    case 1:
        var_a1 = &D_801327A8;
        var_a2 = 1;
        goto block_10;
    case 2:
        func_80105D90(&D_803276D4, &D_801327C8, 1, 0xC, 0, 0x140);
        func_800F4DFC(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, (s32) D_803278BB);
        return;
    }
}
#else
INCLUDE_ASM("span_1000", func_800AEA50);
#endif

#ifdef NON_MATCHING
void func_800AEF98(void) {
    s32 *var_a1;
    f32 temp_f20;
    Gfx *temp_v0;
    Gfx *temp_v0_2;
    Gfx *temp_v0_3;

    temp_v0 = D_803276D4;
    temp_f20 = D_800731F4;
    temp_v0[1].words.w0 = 0xBA000E02;
    temp_v0[1].words.w1 = 0x8000;
    temp_v0[0].words.w0 = 0xB900031D;
    temp_v0[0].words.w1 = 0x504240;
    temp_v0[2].words.w0 = 0xFC119623;
    temp_v0[2].words.w1 = 0xFF2FFFFF;
    temp_v0[3].words.w0 = 0xFA000101;
    temp_v0[3].words.w1 = (s32) (D_80327920 | ~0xFF);
    temp_v0[4].words.w0 = 0xFD100000;
    D_803276D4 = temp_v0 + 6;
    temp_v0[5].words.w0 = 0xE8000000;
    D_803276D4 = temp_v0 + 7;
    temp_v0[5].words.w1 = 0;
    temp_v0[6].words.w0 = 0xF5000100;
    temp_v0[6].words.w1 = 0x07000000;
    D_803276D4 = temp_v0 + 9;
    temp_v0[7].words.w0 = 0xE6000000;
    temp_v0[7].words.w1 = 0;
    temp_v0[8].words.w0 = 0xF0000000;
    temp_v0[8].words.w1 = 0x073FC000;
    D_803276D4 = temp_v0 + 10;
    temp_v0[9].words.w0 = 0xE7000000;
    temp_v0[4].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 4)) + D_803275F4);
    temp_v0[9].words.w1 = 0;
    func_800F3D40(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 4)) + D_803275F4 + 0x200, 2, 1, 0x54, 0x72, 0x20, 0x20, 0x22, 0x13, 0x54, 0x72, 0, 0, temp_f20, temp_f20);
    temp_v0_2 = D_803276D4;
    temp_v0_2[0].words.w0 = 0xFA000101;
    temp_v0_2[0].words.w1 = (s32) (D_80327921 | ~0xFF);
    temp_v0_2[1].words.w0 = 0xFD100000;
    temp_v0_2[2].words.w0 = 0xE8000000;
    temp_v0_2[3].words.w1 = 0x07000000;
    temp_v0_2[2].words.w1 = 0;
    temp_v0_2[3].words.w0 = 0xF5000100;
    temp_v0_2[4].words.w0 = 0xE6000000;
    temp_v0_2[4].words.w1 = 0;
    temp_v0_2[5].words.w0 = 0xF0000000;
    temp_v0_2[5].words.w1 = 0x073FC000;
    temp_v0_2[6].words.w0 = 0xE7000000;
    temp_v0_2[6].words.w1 = 0;
    temp_v0_2[1].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 8)) + D_803275F4);
    D_803276D4 = temp_v0_2 + 7;
    func_800F3D40(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 8)) + D_803275F4 + 0x200, 2, 1, 0x54, 0x72, 0x20, 0x20, 0x76, 0x13, 0x54, 0x72, 0, 0, temp_f20, temp_f20);
    temp_v0_3 = D_803276D4;
    temp_v0_3[0].words.w0 = 0xFA000101;
    temp_v0_3[0].words.w1 = (s32) (D_80327922 | ~0xFF);
    temp_v0_3[1].words.w0 = 0xFD100000;
    temp_v0_3[2].words.w0 = 0xE8000000;
    temp_v0_3[3].words.w1 = 0x07000000;
    temp_v0_3[2].words.w1 = 0;
    temp_v0_3[3].words.w0 = 0xF5000100;
    temp_v0_3[4].words.w0 = 0xE6000000;
    temp_v0_3[4].words.w1 = 0;
    temp_v0_3[5].words.w0 = 0xF0000000;
    temp_v0_3[5].words.w1 = 0x073FC000;
    temp_v0_3[6].words.w0 = 0xE7000000;
    temp_v0_3[6].words.w1 = 0;
    temp_v0_3[1].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 0xC)) + D_803275F4);
    D_803276D4 = temp_v0_3 + 7;
    func_800F3D40(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 0xC)) + D_803275F4 + 0x200, 2, 1, 0x54, 0x72, 0x20, 0x20, 0xCA, 0x13, 0x54, 0x72, 0, 0, temp_f20, temp_f20);
    switch (D_803278F0) {
    case 0:
        func_8010698C(&D_803276D4);
        func_8010555C(0xC8, 0xC8, 0xC8, 0xFF);
        func_8010552C(0x28, 0x96);
        var_a1 = &D_80132994;
block_10:
        func_80105D90(&D_803276D4, var_a1, 2, 0xC, 0, 0x140);
        return;
    case 1:
        func_8010698C(&D_803276D4);
        func_8010555C(0xC8, 0xC8, 0xC8, 0xFF);
        func_8010552C(0x28, 0x96);
        var_a1 = &D_801329C8;
        goto block_10;
    case 2:
        func_8010698C(&D_803276D4);
        func_8010555C(0xC8, 0xC8, 0xC8, 0xFF);
        func_8010552C(0x28, 0x96);
        func_80105D90(&D_803276D4, &D_80132A04, 2, 0xC, 0, 0x140);
        func_800F4DFC(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, (s32) D_80327923);
        return;
    }
}
#else
INCLUDE_ASM("span_1000", func_800AEF98);
#endif

#ifdef NON_MATCHING
static void menuBeginPanels(void) {
    gDPSetRenderMode(D_803276D4++, 0x504240, 0);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    gDPSetCombine(D_803276D4++, 0x119623, 0xFF2FFFFF);
}

static void menuDrawPanel(s32 index, u8 alpha, s32 x, s32 width, f32 scale) {
    u8 *palette = D_803275F4 + ((u32 *)D_803275F4)[index];

    gDPSetPrimColor(D_803276D4++, 1, 1, 255, 255, 255, alpha);
    gDPLoadTLUT_pal256(D_803276D4++, palette);
    func_800F3D40(&D_803276D4, palette + 512, 2, 1, width, 114, 32, 32,
                  x, 19, width, 114, 0, 0, scale, scale);
}

void func_800AF534(void) {
    char *text;

    menuBeginPanels();
    menuDrawPanel(4, D_80327970, 34, 84, D_800731F8);
    menuDrawPanel(5, D_80327971, 118, 84, D_800731F8);
    menuDrawPanel(6, D_80327972, 202, 84, D_800731F8);
    if ((u32)D_80327948 <= 2) {
        func_8010698C((Unknown800AB128 **)&D_803276D4);
        func_8010555C(200, 200, 200, 255);
        func_8010552C(40, 150);
        text = D_80327948 == 0 ? D_80132A34 : (D_80327948 == 1 ? D_80132A78 : D_80132AA8);
        func_80105D90(&D_803276D4, (u8 *)text, D_80327948 == 2 ? 1 : 2, 12, 0, 320);
        if (D_80327948 == 2) {
            func_800F4DFC(&D_803276D4, 0, 0, 320, 240, 0, 0, 0, D_80327978);
        }
    }
    func_800F4DFC(&D_803276D4, 0, 0, 320, 240, 0, 0, 0, D_80327974);
}
#else
INCLUDE_ASM("span_1000", func_800AF534);
#endif
#ifdef NON_MATCHING
void func_800AFB08(void) {
    menuBeginPanels();
    menuDrawPanel(7, D_803279D8, 34, 252, D_800731FC);
    menuDrawPanel(8, D_803279D9, 34, 252, D_800731FC);
    menuDrawPanel(9, D_803279DA, 34, 252, D_800731FC);
    menuDrawPanel(10, D_803279DB, 34, 252, D_800731FC);
    menuDrawPanel(11, D_803279DC, 34, 252, D_800731FC);
    if (D_803279E8) {
        func_800F4DFC(&D_803276D4, 0, 0, 320, 240, 255, 255, 255, 255);
        D_803279E9 = D_803279E8 = 0;
    }
    func_800F4DFC(&D_803276D4, 0, 0, 320, 240, 0, 0, 0, D_803279E4);
}
#else
INCLUDE_ASM("span_1000", func_800AFB08);
#endif
#ifdef NON_MATCHING
void func_800B0210(void) {
    Gfx *temp_v0;

    temp_v0 = D_803276D4;
    (*(s32 *)((u8 *)(temp_v0) + 8)) = 0xBA000E02;
    (*(s32 *)((u8 *)(temp_v0) + 0xC)) = 0x8000;
    (*(s32 *)((u8 *)(temp_v0) + 0x1C)) = -1;
    temp_v0->words.w0 = 0xB900031D;
    temp_v0->words.w1 = 0x504240;
    (*(s32 *)((u8 *)(temp_v0) + 0x10)) = 0xFC119623;
    (*(s32 *)((u8 *)(temp_v0) + 0x14)) = 0xFF2FFFFF;
    (*(s32 *)((u8 *)(temp_v0) + 0x18)) = 0xFA000101;
    (*(s32 *)((u8 *)(temp_v0) + 0x20)) = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0) + 0x28)) = 0xE8000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x34)) = 0x07000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x38)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x40)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x2C)) = 0;
    (*(s32 *)((u8 *)(temp_v0) + 0x30)) = 0xF5000100;
    (*(s32 *)((u8 *)(temp_v0) + 0x3C)) = 0;
    (*(s32 *)((u8 *)(temp_v0) + 0x44)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0) + 0x48)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x4C)) = 0;
    (*(u8 **)((u8 *)(temp_v0) + 0x24)) = &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x30))];
    D_803276D4 = temp_v0 + 8;
    D_803276D4 = temp_v0 + 0x10;
    D_803276D4 = temp_v0 + 0x18;
    D_803276D4 = temp_v0 + 0x20;
    D_803276D4 = temp_v0 + 0x28;
    D_803276D4 = temp_v0 + 0x30;
    D_803276D4 = temp_v0 + 0x38;
    D_803276D4 = temp_v0 + 0x40;
    D_803276D4 = temp_v0 + 0x48;
    D_803276D4 = temp_v0 + 0x50;
    func_800F3D40(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x30))] + 0x200, 2, 1, 0x140, 0xF0, 0x20, 0x20, 0, 0, 0x140, 0xF0, 0, 0, D_80073200, D_80073200);
    func_800F4DFC(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, D_80327A10);
    func_800F4DFC(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, D_80327A0C);
}
#else
INCLUDE_ASM("span_1000", func_800B0210);
#endif
#ifdef NON_MATCHING
void func_800B0440(void) {
    s32 *var_a1;
    f32 temp_f20;
    Gfx *temp_v0;
    Gfx *temp_v0_2;
    Gfx *temp_v0_3;

    temp_v0 = D_803276D4;
    temp_f20 = D_80073204;
    temp_v0[1].words.w0 = 0xBA000E02;
    temp_v0[1].words.w1 = 0x8000;
    temp_v0[0].words.w0 = 0xB900031D;
    temp_v0[0].words.w1 = 0x504240;
    temp_v0[2].words.w0 = 0xFC119623;
    temp_v0[2].words.w1 = 0xFF2FFFFF;
    temp_v0[3].words.w0 = 0xFA000101;
    temp_v0[3].words.w1 = (s32) (D_80327A90 | ~0xFF);
    temp_v0[4].words.w0 = 0xFD100000;
    D_803276D4 = temp_v0 + 6;
    temp_v0[5].words.w0 = 0xE8000000;
    D_803276D4 = temp_v0 + 7;
    temp_v0[5].words.w1 = 0;
    temp_v0[6].words.w0 = 0xF5000100;
    temp_v0[6].words.w1 = 0x07000000;
    D_803276D4 = temp_v0 + 9;
    temp_v0[7].words.w0 = 0xE6000000;
    temp_v0[7].words.w1 = 0;
    temp_v0[8].words.w0 = 0xF0000000;
    temp_v0[8].words.w1 = 0x073FC000;
    D_803276D4 = temp_v0 + 10;
    temp_v0[9].words.w0 = 0xE7000000;
    temp_v0[4].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 4)) + D_803275F4);
    temp_v0[9].words.w1 = 0;
    func_800F3D40(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 4)) + D_803275F4 + 0x200, 2, 1, 0x54, 0x72, 0x20, 0x20, 0x22, 0x13, 0x54, 0x72, 0, 0, temp_f20, temp_f20);
    temp_v0_2 = D_803276D4;
    temp_v0_2[0].words.w0 = 0xFA000101;
    temp_v0_2[0].words.w1 = (s32) (D_80327A91 | ~0xFF);
    temp_v0_2[1].words.w0 = 0xFD100000;
    temp_v0_2[2].words.w0 = 0xE8000000;
    temp_v0_2[3].words.w1 = 0x07000000;
    temp_v0_2[2].words.w1 = 0;
    temp_v0_2[3].words.w0 = 0xF5000100;
    temp_v0_2[4].words.w0 = 0xE6000000;
    temp_v0_2[4].words.w1 = 0;
    temp_v0_2[5].words.w0 = 0xF0000000;
    temp_v0_2[5].words.w1 = 0x073FC000;
    temp_v0_2[6].words.w0 = 0xE7000000;
    temp_v0_2[6].words.w1 = 0;
    temp_v0_2[1].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 8)) + D_803275F4);
    D_803276D4 = temp_v0_2 + 7;
    func_800F3D40(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 8)) + D_803275F4 + 0x200, 2, 1, 0x54, 0x72, 0x20, 0x20, 0x76, 0x13, 0x54, 0x72, 0, 0, temp_f20, temp_f20);
    temp_v0_3 = D_803276D4;
    temp_v0_3[0].words.w0 = 0xFA000101;
    temp_v0_3[0].words.w1 = (s32) (D_80327A92 | ~0xFF);
    temp_v0_3[1].words.w0 = 0xFD100000;
    temp_v0_3[2].words.w0 = 0xE8000000;
    temp_v0_3[3].words.w1 = 0x07000000;
    temp_v0_3[2].words.w1 = 0;
    temp_v0_3[3].words.w0 = 0xF5000100;
    temp_v0_3[4].words.w0 = 0xE6000000;
    temp_v0_3[4].words.w1 = 0;
    temp_v0_3[5].words.w0 = 0xF0000000;
    temp_v0_3[5].words.w1 = 0x073FC000;
    temp_v0_3[6].words.w0 = 0xE7000000;
    temp_v0_3[6].words.w1 = 0;
    temp_v0_3[1].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 0xC)) + D_803275F4);
    D_803276D4 = temp_v0_3 + 7;
    func_800F3D40(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 0xC)) + D_803275F4 + 0x200, 2, 1, 0x54, 0x72, 0x20, 0x20, 0xCA, 0x13, 0x54, 0x72, 0, 0, temp_f20, temp_f20);
    switch (D_80327A68) {
    case 0:
        func_8010698C(&D_803276D4);
        func_8010555C(0xC8, 0xC8, 0xC8, 0xFF);
        func_8010552C(0x28, 0x96);
        var_a1 = &D_80132C9C;
block_11:
        func_80105D90(&D_803276D4, var_a1, 1, 0xC, 0, 0x140);
        return;
    case 1:
        func_8010698C(&D_803276D4);
        func_8010555C(0xC8, 0xC8, 0xC8, 0xFF);
        func_8010552C(0x28, 0x96);
        var_a1 = &D_80132CBC;
        goto block_11;
    case 2:
        func_8010698C(&D_803276D4);
        func_8010555C(0xC8, 0xC8, 0xC8, 0xFF);
        func_8010552C(0x28, 0x96);
        var_a1 = &D_auto_80132CD8;
        goto block_11;
    }
}
#else
INCLUDE_ASM("span_1000", func_800B0440);
#endif

#ifdef NON_MATCHING
void func_800B098C(void) {
    Gfx *temp_v0;
    Gfx *temp_v0_2;
    f32 temp_f20;

    temp_v0 = D_803276D4;
    temp_f20 = D_80073208;
    (*(s32 *)((u8 *)(temp_v0) + 8)) = 0xBA000E02;
    (*(u8 **)((u8 *)(temp_v0) + 0xC)) = (u8 *)0x8000;
    temp_v0->words.w0 = 0xB900031D;
    temp_v0->words.w1 = 0x504240;
    (*(s32 *)((u8 *)(temp_v0) + 0x10)) = 0xFC119623;
    (*(s32 *)((u8 *)(temp_v0) + 0x14)) = 0xFF2FFFFF;
    (*(s32 *)((u8 *)(temp_v0) + 0x18)) = 0xFA000101;
    (*(s32 *)((u8 *)(temp_v0) + 0x1C)) = (s32) (D_80327AA0 | ~0xFF);
    (*(s32 *)((u8 *)(temp_v0) + 0x20)) = 0xFD100000;
    D_803276D4 = temp_v0 + 8;
    D_803276D4 = temp_v0 + 0x10;
    D_803276D4 = temp_v0 + 0x18;
    D_803276D4 = temp_v0 + 0x20;
    D_803276D4 = temp_v0 + 0x28;
    D_803276D4 = temp_v0 + 0x30;
    D_803276D4 = temp_v0 + 0x38;
    (*(s32 *)((u8 *)(temp_v0) + 0x28)) = 0xE8000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x2C)) = 0;
    (*(s32 *)((u8 *)(temp_v0) + 0x30)) = 0xF5000100;
    D_803276D4 = temp_v0 + 0x40;
    D_803276D4 = temp_v0 + 0x48;
    (*(s32 *)((u8 *)(temp_v0) + 0x34)) = 0x07000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x38)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x3C)) = 0;
    (*(s32 *)((u8 *)(temp_v0) + 0x40)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x44)) = 0x073FC000;
    D_803276D4 = temp_v0 + 0x50;
    (*(s32 *)((u8 *)(temp_v0) + 0x48)) = 0xE7000000;
    (*(u8 **)((u8 *)(temp_v0) + 0x24)) = &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x10))];
    (*(s32 *)((u8 *)(temp_v0) + 0x4C)) = 0;
    func_800F3D40(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x10))] + 0x200, 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, temp_f20, temp_f20);
    temp_v0_2 = D_803276D4;
    temp_v0_2->words.w0 = 0xFA000101;
    temp_v0_2->words.w1 = D_80327AA1 | ~0xFF;
    (*(s32 *)((u8 *)(temp_v0_2) + 8)) = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0_2) + 0x10)) = 0xE8000000;
    (*(s32 *)((u8 *)(temp_v0_2) + 0x14)) = 0;
    (*(s32 *)((u8 *)(temp_v0_2) + 0x18)) = 0xF5000100;
    (*(s32 *)((u8 *)(temp_v0_2) + 0x1C)) = 0x07000000;
    (*(s32 *)((u8 *)(temp_v0_2) + 0x20)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0_2) + 0x24)) = 0;
    (*(s32 *)((u8 *)(temp_v0_2) + 0x28)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0_2) + 0x2C)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0_2) + 0x30)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v0_2) + 0x34)) = 0;
    (*(u8 **)((u8 *)(temp_v0_2) + 0xC)) = &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x14))];
    D_803276D4 = temp_v0_2 + 8;
    D_803276D4 = temp_v0_2 + 0x10;
    D_803276D4 = temp_v0_2 + 0x18;
    D_803276D4 = temp_v0_2 + 0x20;
    D_803276D4 = temp_v0_2 + 0x28;
    D_803276D4 = temp_v0_2 + 0x30;
    D_803276D4 = temp_v0_2 + 0x38;
    func_800F3D40(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x14))] + 0x200, 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, temp_f20, temp_f20);
    func_8010698C(&D_803276D4);
    func_8010555C(0xC8, 0xC8, 0xC8, 0xFF);
    func_8010552C(0x28, 0x96);
    func_80105D90(&D_803276D4, &D_80132CE8, 3, 0xC, 0, 0x140);
}
#else
INCLUDE_ASM("span_1000", func_800B098C);
#endif
#ifdef NON_MATCHING
void func_800B0D1C(void) {
    s32 *var_a1;
    s32 var_a2;
    f32 temp_f20;
    Gfx *temp_v0;
    Gfx *temp_v0_2;
    Gfx *temp_v0_3;

    temp_v0 = D_803276D4;
    temp_f20 = D_8007320C;
    temp_v0[1].words.w0 = 0xBA000E02;
    temp_v0[1].words.w1 = 0x8000;
    temp_v0[0].words.w0 = 0xB900031D;
    temp_v0[0].words.w1 = 0x504240;
    temp_v0[2].words.w0 = 0xFC119623;
    temp_v0[2].words.w1 = 0xFF2FFFFF;
    temp_v0[3].words.w0 = 0xFA000101;
    temp_v0[3].words.w1 = -1;
    temp_v0[4].words.w0 = 0xFD100000;
    temp_v0[5].words.w0 = 0xE8000000;
    temp_v0[6].words.w1 = 0x07000000;
    temp_v0[7].words.w0 = 0xE6000000;
    temp_v0[8].words.w0 = 0xF0000000;
    temp_v0[5].words.w1 = 0;
    temp_v0[6].words.w0 = 0xF5000100;
    temp_v0[7].words.w1 = 0;
    temp_v0[8].words.w1 = 0x073FC000;
    temp_v0[9].words.w0 = 0xE7000000;
    temp_v0[9].words.w1 = 0;
    temp_v0[4].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 0x18)) + D_803275F4);
    D_803276D4 = temp_v0 + 10;
    func_800F3D40(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 0x18)) + D_803275F4 + 0x200, 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, temp_f20, temp_f20);
    temp_v0_2 = D_803276D4;
    temp_v0_2[0].words.w0 = 0xFA000101;
    temp_v0_2[0].words.w1 = (s32) (D_80327AD9 | ~0xFF);
    temp_v0_2[1].words.w0 = 0xFD100000;
    temp_v0_2[2].words.w0 = 0xE8000000;
    temp_v0_2[3].words.w1 = 0x07000000;
    temp_v0_2[4].words.w0 = 0xE6000000;
    temp_v0_2[5].words.w0 = 0xF0000000;
    temp_v0_2[2].words.w1 = 0;
    temp_v0_2[3].words.w0 = 0xF5000100;
    temp_v0_2[4].words.w1 = 0;
    temp_v0_2[5].words.w1 = 0x073FC000;
    temp_v0_2[6].words.w0 = 0xE7000000;
    temp_v0_2[6].words.w1 = 0;
    temp_v0_2[1].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 0x1C)) + D_803275F4);
    D_803276D4 = temp_v0_2 + 7;
    func_800F3D40(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 0x1C)) + D_803275F4 + 0x200, 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, temp_f20, temp_f20);
    temp_v0_3 = D_803276D4;
    temp_v0_3[0].words.w0 = 0xFA000101;
    temp_v0_3[0].words.w1 = (s32) (D_80327ADA | ~0xFF);
    temp_v0_3[1].words.w0 = 0xFD100000;
    temp_v0_3[2].words.w0 = 0xE8000000;
    temp_v0_3[3].words.w1 = 0x07000000;
    temp_v0_3[4].words.w0 = 0xE6000000;
    temp_v0_3[5].words.w0 = 0xF0000000;
    temp_v0_3[2].words.w1 = 0;
    temp_v0_3[3].words.w0 = 0xF5000100;
    temp_v0_3[4].words.w1 = 0;
    temp_v0_3[5].words.w1 = 0x073FC000;
    temp_v0_3[6].words.w0 = 0xE7000000;
    temp_v0_3[6].words.w1 = 0;
    temp_v0_3[1].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 0x20)) + D_803275F4);
    D_803276D4 = temp_v0_3 + 7;
    func_800F3D40(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 0x20)) + D_803275F4 + 0x200, 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, temp_f20, temp_f20);
    switch (D_80327AB0) {
    case 0:
        func_8010698C(&D_803276D4);
        func_8010555C(0xC8, 0xC8, 0xC8, 0xFF);
        func_8010552C(0x28, 0x96);
        var_a1 = &D_80132D40;
        var_a2 = 2;
block_12:
        func_80105D90(&D_803276D4, var_a1, var_a2, 0xC, 0, 0x140);
        return;
    case 1:
        func_8010698C(&D_803276D4);
        func_8010555C(0xC8, 0xC8, 0xC8, 0xFF);
        func_8010552C(0x28, 0x96);
        var_a1 = &D_80132D6C;
block_11:
        var_a2 = 1;
        goto block_12;
    case 2:
        func_8010698C(&D_803276D4);
        func_8010555C(0xC8, 0xC8, 0xC8, 0xFF);
        func_8010552C(0x28, 0x96);
        var_a1 = &D_80132D88;
        goto block_11;
    }
}
#else
INCLUDE_ASM("span_1000", func_800B0D1C);
#endif

#ifdef NON_MATCHING
void func_800B1264(void) {
    Gfx *temp_v0;
    u8 *var_a1;

    temp_v0 = D_803276D4;
    (*(s32 *)((u8 *)(temp_v0) + 8)) = 0xBA000E02;
    (*(s32 *)((u8 *)(temp_v0) + 0xC)) = 0x8000;
    (*(s32 *)((u8 *)(temp_v0) + 0x1C)) = -1;
    temp_v0->words.w0 = 0xB900031D;
    temp_v0->words.w1 = 0x504240;
    (*(s32 *)((u8 *)(temp_v0) + 0x10)) = 0xFC119623;
    (*(s32 *)((u8 *)(temp_v0) + 0x14)) = 0xFF2FFFFF;
    (*(s32 *)((u8 *)(temp_v0) + 0x18)) = 0xFA000101;
    (*(s32 *)((u8 *)(temp_v0) + 0x20)) = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0) + 0x28)) = 0xE8000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x34)) = 0x07000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x38)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x40)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x48)) = 0xE7000000;
    D_803276D4 = temp_v0 + 8;
    D_803276D4 = temp_v0 + 0x10;
    D_803276D4 = temp_v0 + 0x18;
    D_803276D4 = temp_v0 + 0x20;
    D_803276D4 = temp_v0 + 0x28;
    (*(s32 *)((u8 *)(temp_v0) + 0x2C)) = 0;
    (*(s32 *)((u8 *)(temp_v0) + 0x30)) = 0xF5000100;
    (*(s32 *)((u8 *)(temp_v0) + 0x3C)) = 0;
    (*(s32 *)((u8 *)(temp_v0) + 0x44)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0) + 0x4C)) = 0;
    D_803276D4 = temp_v0 + 0x30;
    (*(u8 **)((u8 *)(temp_v0) + 0x24)) = &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x24))];
    D_803276D4 = temp_v0 + 0x38;
    D_803276D4 = temp_v0 + 0x40;
    D_803276D4 = temp_v0 + 0x48;
    D_803276D4 = temp_v0 + 0x50;
    func_800F3D40(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x24))] + 0x200, 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, D_auto_80073210, D_auto_80073210);
    func_8010698C(&D_803276D4);
    func_8010555C(0xC8, 0xC8, 0xC8, 0xFF);
    func_8010552C(0x28, 0x96);
    switch (D_80327AF8) {
    case 0:
        var_a1 = &D_80132DA0;
block_5:
        func_80105D90(&D_803276D4, var_a1, 5, 0xC, 0, 0x140);
        break;
    case 1:
        var_a1 = &D_auto_80132E58;
        goto block_5;
    }
    func_800F4DFC(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, D_80327B00);
    func_800F4DFC(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, D_80327AFC);
}
#else
INCLUDE_ASM("span_1000", func_800B1264);
#endif
