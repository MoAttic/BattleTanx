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

INCLUDE_ASM("span_1000", func_800BAD58);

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

INCLUDE_ASM("span_1000", func_800BB450);
INCLUDE_ASM("span_1000", func_800BB69C);
