#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800E9538.h"
#include "shared/bt_span_1000_code_800F29F0.h"
#endif
#include "include_asm.h"

#include "game/sys_80076000.h"
#include <ultra64.h>

s32 func_800B9C34(s32 arg0, s16 arg1) {
    s32 temp_v0;

    temp_v0 = func_800796F0(arg0, 0);
    func_800799D0(temp_v0, (s32) arg1);
    return temp_v0;
}

void func_800B9C80(void) {
    D_80327B50 = 0xFF;
    D_80327C0F = 0;
}

INCLUDE_ASM("span_1000", func_800B9C9C);

#ifdef NON_MATCHING
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "shared/bt_menu_render.h"

void func_800BA764(void) {
    u32 *offsets = (u32 *)D_803275F4;
    u8 *palette = D_803275F4 + offsets[1];

    gDPSetRenderMode(D_803276D4++, 0x504240, 0);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    gDPSetCombine(D_803276D4++, 0x119623, 0xFF2FFFFF);
    gDPLoadTLUT_pal256(D_803276D4++, palette);
    func_800F3D40(&D_803276D4, palette + 0x200, 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, D_80073410, D_80073410);
    func_8010698C(&D_803276D4);
    func_8010555C(0xC8U, 0xC8U, 0xC8U, 0xFFU);
    func_8010552C(0, 0x96);
    func_80105D90(&D_803276D4, &D_80132FE0, 3, 0xC, 0, 0x140);
}
#else
INCLUDE_ASM("span_1000", func_800BA764);
#endif

#ifdef NON_MATCHING
void func_800BA960(void) {
    u32 *offsets = (u32 *)D_803275F4;
    u8 *palette = D_803275F4 + offsets[2];

    gDPSetRenderMode(D_803276D4++, 0x504240, 0);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    gDPSetCombine(D_803276D4++, 0x119623, 0xFF2FFFFF);
    gDPLoadTLUT_pal256(D_803276D4++, palette);
    func_800F3D40(&D_803276D4, palette + 0x200, 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, D_80073414, D_80073414);
    func_8010698C(&D_803276D4);
    func_8010555C(0xC8U, 0xC8U, 0xC8U, 0xFFU);
    func_8010552C(0, 0x96);
    func_80105D90(&D_803276D4, &D_80133030, 2, 0xC, 0, 0x140);
}
#else
INCLUDE_ASM("span_1000", func_800BA960);
#endif

#ifdef NON_MATCHING
void func_800BAB5C(void) {
    u32 *offsets = (u32 *)D_803275F4;
    u8 *palette = D_803275F4 + offsets[3];

    gDPSetRenderMode(D_803276D4++, 0x504240, 0);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    gDPSetCombine(D_803276D4++, 0x119623, 0xFF2FFFFF);
    gDPLoadTLUT_pal256(D_803276D4++, palette);
    func_800F3D40(&D_803276D4, palette + 0x200, 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, D_80073418, D_80073418);
    func_8010698C(&D_803276D4);
    func_8010555C(0xC8U, 0xC8U, 0xC8U, 0xFFU);
    func_8010552C(0, 0x96);
    func_80105D90(&D_803276D4, &D_80133070, 3, 0xC, 0, 0x140);
}
#else
INCLUDE_ASM("span_1000", func_800BAB5C);
#endif

#ifdef NON_MATCHING
void func_800BAD58(void) {
    s32 *var_a1;
    s32 var_a2;
    f32 temp_f20;
    Gfx *temp_v0;
    Gfx *temp_v0_2;
    Gfx *temp_v0_3;

    temp_v0 = D_803276D4;
    temp_f20 = D_8007341C;
    temp_v0[1].words.w0 = 0xBA000E02;
    temp_v0[1].words.w1 = 0x8000;
    temp_v0[0].words.w0 = 0xB900031D;
    temp_v0[0].words.w1 = 0x504240;
    temp_v0[2].words.w0 = 0xFC119623;
    temp_v0[2].words.w1 = 0xFF2FFFFF;
    temp_v0[3].words.w0 = 0xFA000101;
    temp_v0[3].words.w1 = (s32) (D_80327BBC | ~0xFF);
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
    temp_v0_2[0].words.w1 = (s32) (D_80327BBD | ~0xFF);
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
    temp_v0_3[0].words.w1 = (s32) (D_80327BBE | ~0xFF);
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
    func_8010552C(0, 0x96);
    switch (D_80327BB8) {
    case 0:
        var_a1 = &D_80133148;
block_11:
        var_a2 = 3;
block_12:
        func_80105D90(&D_803276D4, var_a1, var_a2, 0xC, 0, 0x140);
        return;
    case 1:
        var_a1 = &D_801331A8;
        var_a2 = 2;
        goto block_12;
    case 2:
        var_a1 = &D_801331D0;
        goto block_11;
    }
}
#else
INCLUDE_ASM("span_1000", func_800BAD58);
#endif


#ifdef NON_MATCHING
void func_800BB254(void) {
    u32 *offsets = (u32 *)D_803275F4;
    u8 *palette = D_803275F4 + offsets[7];

    gDPSetRenderMode(D_803276D4++, 0x504240, 0);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    gDPSetCombine(D_803276D4++, 0x119623, 0xFF2FFFFF);
    gDPLoadTLUT_pal256(D_803276D4++, palette);
    func_800F3D40(&D_803276D4, palette + 0x200, 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, D_80073420, D_80073420);
    func_8010698C(&D_803276D4);
    func_8010555C(0xC8U, 0xC8U, 0xC8U, 0xFFU);
    func_8010552C(0, 0x96);
    func_80105D90(&D_803276D4, &D_80133298, 3, 0xC, 0, 0x140);
}
#else
INCLUDE_ASM("span_1000", func_800BB254);
#endif

#ifdef NON_MATCHING
void func_800BB450(void) {
    Gfx *temp_v0;
    s32 var_a2;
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
    D_803276D4 = temp_v0 + 0x30;
    (*(s32 *)((u8 *)(temp_v0) + 0x2C)) = 0;
    (*(s32 *)((u8 *)(temp_v0) + 0x30)) = 0xF5000100;
    (*(s32 *)((u8 *)(temp_v0) + 0x3C)) = 0;
    (*(s32 *)((u8 *)(temp_v0) + 0x44)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0) + 0x4C)) = 0;
    D_803276D4 = temp_v0 + 0x38;
    (*(u8 **)((u8 *)(temp_v0) + 0x24)) = &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x20))];
    D_803276D4 = temp_v0 + 0x40;
    D_803276D4 = temp_v0 + 0x48;
    D_803276D4 = temp_v0 + 0x50;
    func_800F3D40(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x20))] + 0x200, 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, D_80073424, D_80073424);
    func_8010698C(&D_803276D4);
    func_8010555C(0xC8, 0xC8, 0xC8, 0xFF);
    func_8010552C(0, 0x96);
    switch (D_auto_80327C08) {
    case 0:
        var_a1 = &D_80133394;
        var_a2 = 4;
block_5:
        func_80105D90(&D_803276D4, var_a1, var_a2, 0xC, 0, 0x140);
        return;
    case 1:
        var_a1 = &D_80133418;
        var_a2 = 5;
        goto block_5;
    }
}
#else
INCLUDE_ASM("span_1000", func_800BB450);
#endif
INCLUDE_ASM("span_1000", func_800BB69C);
