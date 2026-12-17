#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800E9538.h"
#include "shared/bt_span_1000_code_800F29F0.h"
#endif
#include "include_asm.h"

#include <ultra64.h>
#include "game/sys_80076000.h"


void func_800C0880(void) {
    D_80327D40 = 0;
    D_80327E30 = 0;
}

INCLUDE_ASM("span_1000", func_800C0898);

#ifdef NON_MATCHING
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "shared/bt_menu_render.h"

void func_800C0EDC(void) {
    u32 *offsets = (u32 *)D_803275F4;
    u8 *palette = D_803275F4 + offsets[1];

    gDPSetRenderMode(D_803276D4++, 0x504240, 0);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    gDPSetCombine(D_803276D4++, 0x119623, 0xFF2FFFFF);
    gDPLoadTLUT_pal256(D_803276D4++, palette);
    func_800F3D40(&D_803276D4, palette + 0x200, 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, D_80073510, D_80073510);
    func_8010698C(&D_803276D4);
    func_8010555C(0xC8U, 0xC8U, 0xC8U, 0xFFU);
    func_8010552C(0, 0x96);
    func_80105D90(&D_803276D4, &D_80133A00, 3, 0xC, 0, 0x140);
}
#else
INCLUDE_ASM("span_1000", func_800C0EDC);
#endif

#ifdef NON_MATCHING
void func_800C10D8(void) {
    u32 *offsets = (u32 *)D_803275F4;
    u8 *palette = D_803275F4 + offsets[2];

    gDPSetRenderMode(D_803276D4++, 0x504240, 0);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    gDPSetCombine(D_803276D4++, 0x119623, 0xFF2FFFFF);
    gDPLoadTLUT_pal256(D_803276D4++, palette);
    func_800F3D40(&D_803276D4, palette + 0x200, 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, D_80073514, D_80073514);
    func_8010698C(&D_803276D4);
    func_8010555C(0xC8U, 0xC8U, 0xC8U, 0xFFU);
    func_8010552C(0, 0x96);
    func_80105D90(&D_803276D4, &D_80133A50, 5, 0xC, 0, 0x140);
}
#else
INCLUDE_ASM("span_1000", func_800C10D8);
#endif

INCLUDE_ASM("span_1000", func_800C12D4);
#ifdef NON_MATCHING
void func_800C17D0(void) {
    Gfx *temp_v0;
    Gfx *temp_v0_2;
    f32 temp_f20;

    temp_v0 = D_803276D4;
    temp_f20 = D_8007351C;
    (*(s32 *)((u8 *)(temp_v0) + 8)) = 0xBA000E02;
    (*(u8 **)((u8 *)(temp_v0) + 0xC)) = (u8 *)0x8000;
    temp_v0->words.w0 = 0xB900031D;
    temp_v0->words.w1 = 0x504240;
    (*(s32 *)((u8 *)(temp_v0) + 0x10)) = 0xFC119623;
    (*(s32 *)((u8 *)(temp_v0) + 0x14)) = 0xFF2FFFFF;
    (*(s32 *)((u8 *)(temp_v0) + 0x18)) = 0xFA000101;
    (*(s32 *)((u8 *)(temp_v0) + 0x1C)) = -1;
    (*(s32 *)((u8 *)(temp_v0) + 0x20)) = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0) + 0x28)) = 0xE8000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x34)) = 0x07000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x40)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x2C)) = 0;
    (*(s32 *)((u8 *)(temp_v0) + 0x30)) = 0xF5000100;
    (*(s32 *)((u8 *)(temp_v0) + 0x38)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x3C)) = 0;
    (*(s32 *)((u8 *)(temp_v0) + 0x44)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0) + 0x48)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x4C)) = 0;
    (*(u8 **)((u8 *)(temp_v0) + 0x24)) = &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x18))];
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
    func_800F3D40(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x18))] + 0x200, 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, temp_f20, temp_f20);
    temp_v0_2 = D_803276D4;
    temp_v0_2->words.w0 = 0xFA000101;
    temp_v0_2->words.w1 = D_auto_80327DE9 | ~0xFF;
    (*(s32 *)((u8 *)(temp_v0_2) + 8)) = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0_2) + 0x10)) = 0xE8000000;
    (*(s32 *)((u8 *)(temp_v0_2) + 0x1C)) = 0x07000000;
    (*(s32 *)((u8 *)(temp_v0_2) + 0x28)) = 0xF0000000;
    (*(s32 *)((u8 *)(temp_v0_2) + 0x14)) = 0;
    (*(s32 *)((u8 *)(temp_v0_2) + 0x18)) = 0xF5000100;
    (*(s32 *)((u8 *)(temp_v0_2) + 0x20)) = 0xE6000000;
    (*(u8 **)((u8 *)(temp_v0_2) + 0x24)) = NULL;
    (*(s32 *)((u8 *)(temp_v0_2) + 0x2C)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0_2) + 0x30)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v0_2) + 0x34)) = 0;
    (*(u8 **)((u8 *)(temp_v0_2) + 0xC)) = &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x1C))];
    D_803276D4 = temp_v0_2 + 8;
    D_803276D4 = temp_v0_2 + 0x10;
    D_803276D4 = temp_v0_2 + 0x18;
    D_803276D4 = temp_v0_2 + 0x20;
    D_803276D4 = temp_v0_2 + 0x28;
    D_803276D4 = temp_v0_2 + 0x30;
    D_803276D4 = temp_v0_2 + 0x38;
    func_800F3D40(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 0x1C))] + 0x200, 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, temp_f20, temp_f20);
    func_8010698C(&D_803276D4);
    func_8010555C(0xC8, 0xC8, 0xC8, 0xFF);
    func_8010552C(0x28, 0x96);
    func_80105D90(&D_803276D4, &D_80133BCC, 3, 0xC, 0, 0x140);
}
#else
INCLUDE_ASM("span_1000", func_800C17D0);
#endif
INCLUDE_ASM("span_1000", func_800C1B54);

#ifdef NON_MATCHING
void func_800C2050(void) {
    u32 *offsets = (u32 *)D_803275F4;
    u8 *palette = D_803275F4 + offsets[1];

    gDPSetRenderMode(D_803276D4++, 0x504240, 0);
    gDPSetTextureLUT(D_803276D4++, G_TT_RGBA16);
    gDPSetCombine(D_803276D4++, 0x119623, 0xFF2FFFFF);
    gDPLoadTLUT_pal256(D_803276D4++, palette);
    func_800F3D40(&D_803276D4, palette + 0x200, 2, 1, 0xFC, 0x72, 0x20, 0x20, 0x22, 0x13, 0xFC, 0x72, 0, 0, D_80073524, D_80073524);
    func_8010698C(&D_803276D4);
    func_8010555C(0xC8U, 0xC8U, 0xC8U, 0xFFU);
    func_8010552C(0, 0x96);
    func_80105D90(&D_803276D4, &D_80133E14, 3, 0xC, 0, 0x140);
}
#else
INCLUDE_ASM("span_1000", func_800C2050);
#endif

INCLUDE_ASM("span_1000", func_800C224C);
#include "game/sys_80076000.h"
#include "shared/bt_menu_render.h"
s32 func_800C3534(void)
{
    Gfx *dl;
    Gfx *cmd;
    s32 next;
    s32 mask;

    func_800C0898();
    while (D_80327E30 == 0) {
        func_800A8ECC();
        func_800A8EE0();
        D_80327E30 = func_800C36E8();
        func_8007D850();
        D_803276D4 = D_803276D0 + D_803276D8 * 0x2200;
        if (D_80327E30 == 0) {
            func_800C224C(D_80073570);
        }
        cmd = D_803276D4;
        dl = D_803276D0 + D_803276D8 * 0x2200;
        D_803276D4 = cmd + 1;
        gSPEndDisplayList(cmd);
        func_8007EEF8(dl);
        next = D_803276D8 + 1;
        mask = -(next < 3);
        D_803276D8 = next & mask;
        func_8007968C();
        func_8007D998();
    }
    if (D_80327E40 != -1) {
        func_800798C0(D_80327E40);
        D_80327E40 = -1;
    }
    func_80079BD4();
    func_80079064();
    D_80132EF0 = 0;
    if (D_80327D40 == 5) {
        D_80132EF0 = 1;
        D_80327B4C = 0x12;
        func_800EC380(8);
        return 0xD;
    }
    if (D_80135770 != 0) {
        func_800C3EF0();
        return 0x13;
    }
    return 0xB;
}

#include "game/sys_80076000.h"
#include "span_1000/code_800ABFD0.h"
s32 func_800C36E8(void) {
    s32 buttons;
    s32 result;
    buttons = func_80096920(0, 0);
    result = 0;
    if (buttons & 0x40) {
        result = 1;
    }
    D_80327E31 = 0;
    if (buttons & 0x10) {
        D_80327E31 = 1;
    }
    return result;
}
