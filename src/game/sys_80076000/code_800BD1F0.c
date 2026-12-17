#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800E9538.h"
#include "shared/bt_menu_render.h"
#endif
#include "include_asm.h"

#include <ultra64.h>
#include "game/sys_80076000.h"


void func_800BD1F0(void) {
    D_80327C30 = 0xFF;
    D_80327D2C = 0;
}

#ifdef NON_MATCHING
#include "game/menu_timing.h"
s32 cartDmaRead(s32 *, u8 *, u32);

s32 func_800BD20C(void) {
    u32 temp_s0;
    u64 temp_ret_10;
    u64 temp_ret_12;
    u64 temp_ret_14;
    u64 temp_ret_16;
    u64 temp_ret_18;
    u64 temp_ret_2;
    u64 temp_ret_4;
    u64 temp_ret_6;
    u64 temp_ret_8;

    temp_s0 = (u32)&D_auto_B056FDB0 - (u32)&D_auto_B0554D00;
    cartDmaRead(&D_auto_B0554D00, D_803DA800, temp_s0);
    func_800F4F60(temp_s0, D_803DA800, 0x25800U, D_803275F4);
    func_801053B0(1U);
    D_80327D2D = 0;
    D_80327D2C = 0;
    if (D_80327C30 != 1) {
        if (D_80327C30 == 0xFF) {
            D_80327C30 = 0;
            D_auto_80327C80 = 0;
            D_auto_80327C58 = 0xFF;
            D_auto_80327C68 = 0;
            temp_ret_2 = osGetTime() * 1000000ULL / D_80145DA0;
            temp_ret_2 += 0x6ACFC0ULL;
            D_auto_80327C70 = temp_ret_2 >> 32;
            D_auto_80327C74 = (u32)temp_ret_2;
            temp_ret_4 = osGetTime() * 1000000ULL / D_80145DA0;
            temp_ret_4 += 0x1E8480ULL;
            D_auto_80327C60 = temp_ret_4 >> 32;
            D_auto_80327C64 = (u32)temp_ret_4;
            temp_ret_6 = osGetTime() * 1000000ULL / D_80145DA0;
            temp_ret_6 += 0x4C4B40ULL;
            D_auto_80327C78 = temp_ret_6 >> 32;
            D_auto_80327C7C = (u32)temp_ret_6;
        }
    } else {
        D_80327C30 = 2;
        temp_ret_8 = osGetTime() * 1000000ULL / D_80145DA0;
        temp_ret_8 += 0xB71B00ULL;
        D_auto_80327C88 = temp_ret_8 >> 32;
        D_auto_80327C8C = (u32)temp_ret_8;
        temp_ret_10 = osGetTime() * 1000000ULL / D_80145DA0;
        D_auto_80327C90 = (temp_ret_10 >> 32);
        D_auto_80327C94 = (u32) temp_ret_10;
        temp_ret_12 = osGetTime() * 1000000ULL / D_80145DA0;
        temp_ret_12 += 0x3D0900ULL;
        D_auto_80327C98 = temp_ret_12 >> 32;
        D_auto_80327C9C = (u32)temp_ret_12;
        temp_ret_14 = osGetTime() * 1000000ULL / D_80145DA0;
        D_auto_80327CA8 = 0;
        D_auto_80327CAE = 0;
        D_auto_80327CAD = 0;
        temp_ret_14 += 0x7A1200ULL;
        D_auto_80327CA0 = temp_ret_14 >> 32;
        D_auto_80327CA4 = (u32)temp_ret_14;
        D_auto_80327CAC = 0xFF;
        temp_ret_16 = osGetTime() * 1000000ULL / D_80145DA0;
        temp_ret_16 += 0xF4240ULL;
        D_auto_80327CB0 = temp_ret_16 >> 32;
        D_auto_80327CB4 = (u32)temp_ret_16;
        temp_ret_18 = osGetTime() * 1000000ULL / D_80145DA0;
        temp_ret_18 += 0x6ACFC0ULL;
        D_auto_80327CB8 = temp_ret_18 >> 32;
        D_auto_80327CBC = (u32)temp_ret_18;
        func_80079BD4();
        func_80079BB4(0xD);
        func_80079BF4((s32) (s16) (D_80125794 << 0xC));
    }
    D_80132EF0 = 1;
    return 1;
}
#else
INCLUDE_ASM("span_1000", func_800BD20C);
#endif
#ifdef NON_MATCHING
void func_800BD994(void) {
    s32 *var_a1;
    s32 var_a2;
    f32 temp_f20;
    Gfx *temp_v0;
    Gfx *temp_v0_2;
    Gfx *temp_v0_3;

    temp_v0 = D_803276D4;
    temp_f20 = D_8007347C;
    temp_v0[1].words.w0 = 0xBA000E02;
    temp_v0[1].words.w1 = 0x8000;
    temp_v0[0].words.w0 = 0xB900031D;
    temp_v0[0].words.w1 = 0x504240;
    temp_v0[2].words.w0 = 0xFC119623;
    temp_v0[2].words.w1 = 0xFF2FFFFF;
    temp_v0[3].words.w0 = 0xFA000101;
    temp_v0[3].words.w1 = (s32) (D_auto_80327CAC | ~0xFF);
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
    temp_v0[4].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 8)) + D_803275F4);
    temp_v0[9].words.w1 = 0;
    func_800F3D40(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 8)) + D_803275F4 + 0x200, 2, 1, 0x54, 0x72, 0x20, 0x20, 0x22, 0x13, 0x54, 0x72, 0, 0, temp_f20, temp_f20);
    temp_v0_2 = D_803276D4;
    temp_v0_2[0].words.w0 = 0xFA000101;
    temp_v0_2[0].words.w1 = (s32) (D_auto_80327CAD | ~0xFF);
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
    temp_v0_2[1].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 0xC)) + D_803275F4);
    D_803276D4 = temp_v0_2 + 7;
    func_800F3D40(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 0xC)) + D_803275F4 + 0x200, 2, 1, 0x54, 0x72, 0x20, 0x20, 0x76, 0x13, 0x54, 0x72, 0, 0, temp_f20, temp_f20);
    temp_v0_3 = D_803276D4;
    temp_v0_3[0].words.w0 = 0xFA000101;
    temp_v0_3[0].words.w1 = (s32) (D_auto_80327CAE | ~0xFF);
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
    temp_v0_3[1].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 0x10)) + D_803275F4);
    D_803276D4 = temp_v0_3 + 7;
    func_800F3D40(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 0x10)) + D_803275F4 + 0x200, 2, 1, 0x54, 0x72, 0x20, 0x20, 0xCA, 0x13, 0x54, 0x72, 0, 0, temp_f20, temp_f20);
    func_8010698C(&D_803276D4);
    func_8010555C(0xC8, 0xC8, 0xC8, 0xFF);
    func_8010552C(0, 0x96);
    switch (D_auto_80327CA8) {
    case 0:
        var_a1 = &D_80133620;
        var_a2 = 2;
block_12:
        func_80105D90(&D_803276D4, var_a1, var_a2, 0xC, 0, 0x140);
        break;
    case 1:
        var_a1 = &D_auto_8013365C;
block_11:
        var_a2 = 3;
        goto block_12;
    case 2:
        var_a1 = &D_801336A0;
        goto block_11;
    }
    func_800F4DFC(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, (s32) D_auto_80327CAF);
    func_800F4DFC(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, D_auto_80327CC0);
}
#else
INCLUDE_ASM("span_1000", func_800BD994);
#endif

#ifdef NON_MATCHING
void func_800BDEF8(void) {
    s32 *var_a1;
    s32 var_a2;
    f32 temp_f20;
    Gfx *temp_v0;
    Gfx *temp_v0_2;
    Gfx *temp_v0_3;

    temp_v0 = D_803276D4;
    temp_f20 = D_80073480;
    temp_v0[1].words.w0 = 0xBA000E02;
    temp_v0[1].words.w1 = 0x8000;
    temp_v0[0].words.w0 = 0xB900031D;
    temp_v0[0].words.w1 = 0x504240;
    temp_v0[2].words.w0 = 0xFC119623;
    temp_v0[2].words.w1 = 0xFF2FFFFF;
    temp_v0[3].words.w0 = 0xFA000101;
    temp_v0[3].words.w1 = (s32) ((*(u8 *)((u8 *)(&D_80327C30) + 1)) | ~0xFF);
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
    temp_v0[4].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 0x14)) + D_803275F4);
    temp_v0[9].words.w1 = 0;
    func_800F3D40(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 0x14)) + D_803275F4 + 0x200, 2, 1, 0x54, 0x72, 0x20, 0x20, 0x22, 0x13, 0x54, 0x72, 0, 0, temp_f20, temp_f20);
    temp_v0_2 = D_803276D4;
    temp_v0_2[0].words.w0 = 0xFA000101;
    temp_v0_2[0].words.w1 = (s32) ((*(u8 *)((u8 *)(&D_80327C30) + 2)) | ~0xFF);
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
    temp_v0_2[1].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 0x18)) + D_803275F4);
    D_803276D4 = temp_v0_2 + 7;
    func_800F3D40(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 0x18)) + D_803275F4 + 0x200, 2, 1, 0x54, 0x72, 0x20, 0x20, 0x76, 0x13, 0x54, 0x72, 0, 0, temp_f20, temp_f20);
    temp_v0_3 = D_803276D4;
    temp_v0_3[0].words.w0 = 0xFA000101;
    temp_v0_3[0].words.w1 = (s32) ((*(u8 *)((u8 *)(&D_80327C30) + 3)) | ~0xFF);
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
    temp_v0_3[1].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 0x1C)) + D_803275F4);
    D_803276D4 = temp_v0_3 + 7;
    func_800F3D40(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 0x1C)) + D_803275F4 + 0x200, 2, 1, 0x54, 0x72, 0x20, 0x20, 0xCA, 0x13, 0x54, 0x72, 0, 0, temp_f20, temp_f20);
    func_8010698C(&D_803276D4);
    func_8010555C(0xC8, 0xC8, 0xC8, 0xFF);
    func_8010552C(0, 0x96);
    switch (D_auto_80327CE8) {
    case 0:
        var_a1 = &D_801336F0;
        var_a2 = 5;
block_12:
        func_80105D90(&D_803276D4, var_a1, var_a2, 0xC, 0, 0x140);
        break;
    case 1:
        var_a1 = &D_80133778;
block_11:
        var_a2 = 3;
        goto block_12;
    case 2:
        var_a1 = &D_801337C8;
        goto block_11;
    }
    func_800F4DFC(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, (s32) D_auto_80327CEC);
    func_800F4DFC(&D_803276D4, 0, 0, 0x140, 0xF0, 0, 0, 0, D_auto_80327D00);
}
#else
INCLUDE_ASM("span_1000", func_800BDEF8);
#endif

#ifdef NON_MATCHING
void func_800BE45C(void) {
    s32 *var_a1;
    Gfx *temp_t0;

    temp_t0 = D_803276D4;
    D_803276D4 = temp_t0 + 2;
    temp_t0[1].words.w1 = 0x8000;
    D_803276D4 = temp_t0 + 3;
    temp_t0[0].words.w0 = 0xB900031D;
    temp_t0[0].words.w1 = 0x504240;
    temp_t0[1].words.w0 = 0xBA000E02;
    temp_t0[2].words.w0 = 0xFC119623;
    temp_t0[2].words.w1 = 0xFF2FFFFF;
    switch (D_auto_80327D28) {
    case 0:
        temp_t0[3].words.w0 = 0xFA000101;
        temp_t0[3].words.w1 = -1;
        temp_t0[4].words.w0 = 0xFD100000;
        temp_t0[5].words.w0 = 0xE8000000;
        temp_t0[6].words.w1 = 0x07000000;
        temp_t0[7].words.w0 = 0xE6000000;
        temp_t0[8].words.w0 = 0xF0000000;
        temp_t0[8].words.w1 = 0x073FC000;
        temp_t0[9].words.w0 = 0xE7000000;
        D_803276D4 = temp_t0 + 10;
        temp_t0[5].words.w1 = 0;
        temp_t0[6].words.w0 = 0xF5000100;
        temp_t0[7].words.w1 = 0;
        temp_t0[9].words.w1 = 0;
        temp_t0[4].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 0x20)) + D_803275F4);
        func_800F3D40(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 0x20)) + D_803275F4 + 0x200, 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, D_80073484, D_80073484);
        func_8010698C(&D_803276D4);
        func_8010555C(0xC8, 0xC8, 0xC8, 0xFF);
        func_8010552C(0, 0x96);
        var_a1 = &D_80133820;
block_11:
        func_80105D90(&D_803276D4, var_a1, 5, 0xC, 0, 0x140);
        return;
    case 1:
        temp_t0[3].words.w0 = 0xFA000101;
        temp_t0[3].words.w1 = -1;
        temp_t0[4].words.w0 = 0xFD100000;
        temp_t0[5].words.w0 = 0xE8000000;
        temp_t0[6].words.w1 = 0x07000000;
        temp_t0[7].words.w0 = 0xE6000000;
        temp_t0[8].words.w0 = 0xF0000000;
        temp_t0[8].words.w1 = 0x073FC000;
        temp_t0[9].words.w0 = 0xE7000000;
        D_803276D4 = temp_t0 + 10;
        temp_t0[5].words.w1 = 0;
        temp_t0[6].words.w0 = 0xF5000100;
        temp_t0[7].words.w1 = 0;
        temp_t0[9].words.w1 = 0;
        temp_t0[4].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 4)) + D_803275F4);
        func_800F3D40(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 4)) + D_803275F4 + 0x200, 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, D_auto_80073488, D_auto_80073488);
        func_8010698C(&D_803276D4);
        func_8010555C(0xC8, 0xC8, 0xC8, 0xFF);
        func_8010552C(0, 0x96);
        var_a1 = &D_801338BC;
        goto block_11;
    case 2:
        temp_t0[3].words.w0 = 0xFA000101;
        temp_t0[3].words.w1 = -1;
        temp_t0[4].words.w0 = 0xFD100000;
        temp_t0[5].words.w0 = 0xE8000000;
        temp_t0[6].words.w1 = 0x07000000;
        temp_t0[7].words.w0 = 0xE6000000;
        temp_t0[8].words.w0 = 0xF0000000;
        temp_t0[8].words.w1 = 0x073FC000;
        temp_t0[9].words.w0 = 0xE7000000;
        D_803276D4 = temp_t0 + 10;
        temp_t0[5].words.w1 = 0;
        temp_t0[6].words.w0 = 0xF5000100;
        temp_t0[7].words.w1 = 0;
        temp_t0[9].words.w1 = 0;
        temp_t0[4].words.w1 = (u32) ((*(s32 *)((u8 *)(D_803275F4) + 0x24)) + D_803275F4);
        func_800F3D40(&D_803276D4, (*(s32 *)((u8 *)(D_803275F4) + 0x24)) + D_803275F4 + 0x200, 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, D_auto_8007348C, D_auto_8007348C);
        func_8010698C(&D_803276D4);
        func_8010555C(0xC8, 0xC8, 0xC8, 0xFF);
        func_8010552C(0, 0x96);
        var_a1 = &D_80133964;
        goto block_11;
    }
}
#else
INCLUDE_ASM("span_1000", func_800BE45C);
#endif

INCLUDE_ASM("span_1000", func_800BE99C);
#ifdef NON_MATCHING
s32 func_800BFDB4(void) {
    Gfx *temp_v1;
    s32 temp_v1_2;
    s32 var_v0;

    func_800BD20C();
    if (D_80327D2C == 0) {
        do {
            func_800A8ECC();
            func_800A8EE0();
            D_80327D2C = func_800BFF68();
            func_8007D850();
            D_803276D4 = D_803276D0 + (D_803276D8 * 0x11000);
            if (D_80327D2C == 0) {
                func_800BE99C(D_800734D0, D_80327D2C);
            }
            temp_v1 = D_803276D4;
            D_803276D4 = temp_v1 + 8;
            temp_v1->words.w0 = 0xB8000000;
            temp_v1->words.w1 = 0;
            func_8007EEF8(D_803276D0 + (D_803276D8 * 0x11000));
            temp_v1_2 = D_803276D8 + 1;
            D_803276D8 = temp_v1_2 & -(temp_v1_2 < 3);
            func_8007968C();
            func_8007D998();
        } while (D_80327D2C == 0);
    }
    if (D_auto_80327D38 != -1) {
        func_800798C0(D_auto_80327D38);
        D_auto_80327D38 = -1;
    }
    func_80079BD4();
    func_80079064();
    D_80132EF0 = 0;
    if (D_80327C30 == 1) {
        D_80132EF0 = 1;
        D_80327B4C = 0x11;
        func_800EC380(7);
        return 0xD;
    }
    var_v0 = 0xB;
    if (D_80135770 != 0) {
        func_800C0880();
        var_v0 = 0x12;
    }
    return var_v0;
}
#else
INCLUDE_ASM("span_1000", func_800BFDB4);
#endif
