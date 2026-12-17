#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800E9538.h"
#include "game/cart_boot.h"
#include "shared/bt_span_1000_code_800F29F0.h"
#endif
#include "include_asm.h"

#include <ultra64.h>
#include "game/sys_80076000.h"
#include "shared/bt_menu_render.h"
#include "game/cart_boot.h"




void func_800C54F0(void)
{
    u32 size = D_B04AC150 - D_B049DCD0;

    cartDmaRead((u32)D_B049DCD0, D_803DA800, size);
    func_800F4F60(size, D_803DA800, 0x25800, D_803275F4);
    func_80079BB4(6);
    func_80079BF4((D_80125794 << 28) >> 16);
    func_801053B0(1);
}

#ifdef NON_MATCHING
void func_800C5580(void) {
    Gfx *temp_v0;
    f32 temp_f20;

    temp_v0 = D_803276D4;
    temp_f20 = D_auto_800735DC;
    D_803276D4 = temp_v0 + 8;
    D_803276D4 = temp_v0 + 0x10;
    D_803276D4 = temp_v0 + 0x18;
    D_803276D4 = temp_v0 + 0x20;
    D_803276D4 = temp_v0 + 0x28;
    D_803276D4 = temp_v0 + 0x30;
    D_803276D4 = temp_v0 + 0x38;
    D_803276D4 = temp_v0 + 0x40;
    (*(s32 *)((u8 *)(temp_v0) + 0x3C)) = 0xC00;
    (*(s32 *)((u8 *)(temp_v0) + 8)) = 0xBA001402;
    D_803276D4 = temp_v0 + 0x48;
    D_803276D4 = temp_v0 + 0x50;
    temp_v0->words.w0 = 0xE7000000;
    temp_v0->words.w1 = 0;
    (*(s32 *)((u8 *)(temp_v0) + 0xC)) = 0;
    (*(s32 *)((u8 *)(temp_v0) + 0x10)) = 0xFCFFFFFF;
    (*(s32 *)((u8 *)(temp_v0) + 0x14)) = 0xFFFCF279;
    (*(s32 *)((u8 *)(temp_v0) + 0x18)) = 0xB900031D;
    (*(s32 *)((u8 *)(temp_v0) + 0x1C)) = 0x0F0A4000;
    (*(s32 *)((u8 *)(temp_v0) + 0x20)) = 0xBA001301;
    (*(s32 *)((u8 *)(temp_v0) + 0x24)) = 0;
    (*(s32 *)((u8 *)(temp_v0) + 0x28)) = 0xBA001001;
    (*(s32 *)((u8 *)(temp_v0) + 0x2C)) = 0;
    (*(s32 *)((u8 *)(temp_v0) + 0x30)) = 0xBA000C02;
    (*(s32 *)((u8 *)(temp_v0) + 0x34)) = 0;
    (*(s32 *)((u8 *)(temp_v0) + 0x38)) = 0xBA000903;
    (*(s32 *)((u8 *)(temp_v0) + 0x40)) = 0xBA000E02;
    (*(s32 *)((u8 *)(temp_v0) + 0x44)) = 0x8000;
    (*(s32 *)((u8 *)(temp_v0) + 0x48)) = 0xFCFFFFFF;
    (*(s32 *)((u8 *)(temp_v0) + 0x4C)) = 0xFFFCF279;
    D_803276D4 = temp_v0 + 0x58;
    (*(s32 *)((u8 *)(temp_v0) + 0x50)) = 0xBA000E02;
    (*(s32 *)((u8 *)(temp_v0) + 0x54)) = 0x8000;
    (*(s32 *)((u8 *)(temp_v0) + 0x58)) = 0xFD100000;
    (*(s32 *)((u8 *)(temp_v0) + 0x60)) = 0xE8000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x6C)) = 0x07000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x70)) = 0xE6000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x78)) = 0xF0000000;
    D_803276D4 = temp_v0 + 0x60;
    D_803276D4 = temp_v0 + 0x68;
    D_803276D4 = temp_v0 + 0x70;
    D_803276D4 = temp_v0 + 0x78;
    (*(s32 *)((u8 *)(temp_v0) + 0x64)) = 0;
    (*(s32 *)((u8 *)(temp_v0) + 0x68)) = 0xF5000100;
    (*(s32 *)((u8 *)(temp_v0) + 0x74)) = 0;
    (*(s32 *)((u8 *)(temp_v0) + 0x7C)) = 0x073FC000;
    (*(s32 *)((u8 *)(temp_v0) + 0x80)) = 0xE7000000;
    (*(s32 *)((u8 *)(temp_v0) + 0x84)) = 0;
    D_803276D4 = temp_v0 + 0x80;
    (*(u8 **)((u8 *)(temp_v0) + 0x5C)) = &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 4))];
    D_803276D4 = temp_v0 + 0x88;
    func_800F3D40(&D_803276D4, &D_803275F4[(*(s32 *)((u8 *)(D_803275F4) + 4))] + 0x200, 2, 1, 0x140, 0xF0, 0x20, 0x18, 0, 0, 0x140, 0xF0, 0, 0, temp_f20, temp_f20);
    func_8010698C(&D_803276D4);
    func_801054E0(3);
    func_80105544(temp_f20, temp_f20);
    func_8010552C(0, 0xB9);
    func_80105A50(&D_803276D4, &D_800735D0, 0, 0x140);
}
#else
INCLUDE_ASM("span_1000", func_800C5580);
#endif
#ifdef NON_MATCHING
s32 func_800C5B64(void);

s32 func_800C5848(void) {
    u64 deadline;

    func_800C54F0();
    deadline = osGetTime() * 1000000 / D_80145DA0 + 7000000;
    D_auto_80327EC0 = 0;
    while (osGetTime() * 1000000 / D_80145DA0 < deadline) {
        func_800A8ECC();
        func_800A8EE0();
        D_auto_80327EC0 = func_800C5B64();
        func_8007D850();
        D_803276D4 = D_803276D0 + D_803276D8 * (0x11000 / sizeof(Gfx));
        func_800C5580();
        gSPEndDisplayList(D_803276D4++);
        func_8007EEF8(D_803276D0 + D_803276D8 * (0x11000 / sizeof(Gfx)));
        D_803276D8 = (D_803276D8 + 1) % 3;
        func_8007968C();
        func_8007D998();
        if (D_auto_80327EC0 && ++D_auto_80327EC0) {
            break;
        }
    }
    func_800796F0(1, 0);
    if (D_auto_80327EC0) {
        D_80134E75 = 1;
        return 10;
    }
    D_80327B4C = 1;
    return 13;
}
#else
INCLUDE_ASM("span_1000", func_800C5848);
#endif
#ifdef NON_MATCHING
#include "span_1000/code_800ABFD0.h"

s32 func_800C5B64(void) {
    return (u8)func_80096920(0, 0) != 0;
}
#else
INCLUDE_ASM("span_1000", func_800C5B64);
#endif
