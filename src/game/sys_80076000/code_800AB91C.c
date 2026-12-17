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

INCLUDE_ASM("span_1000", func_800ABFA8);
