#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800E9538.h"
#include "game/cart_boot.h"
#include "shared/bt_span_1000_code_800F29F0.h"
#include "include_asm.h"

void func_800C5B90(void) {
    u32 temp_s0;

    temp_s0 = &D_auto_B03DC430 - D_B03D6940;
    D_auto_80327ED8 = -1;
    D_80327EE4 = -1;
    D_auto_80327EEC = 0xFF;
    D_auto_80327ED0 = 0;
    D_auto_80327ED4 = 0;
    D_auto_80327EDC = 0;
    D_auto_80327EE0 = 0;
    D_80327EE8 = 0;
    D_80327EF0 = 0xF;
    cartDmaRead(D_B03D6940, D_803DA800, temp_s0);
    func_800F4F60(temp_s0, D_803DA800, 0x25800U, D_803275F4);
    func_800C80E0();
    func_801053B0(1U);
}
INCLUDE_ASM("span_1000", func_800C5C60);
#ifdef NON_MATCHING
s32 func_800C7D74(void) {
    Gfx *temp_v1;
    s32 *var_a0;
    s32 *var_v1;
    s32 temp_s0_2;
    s32 temp_v0;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 var_a1;
    s32 var_v0;
    u32 temp_s0;

    temp_s0 = &D_auto_B03DC430 - D_B03D6940;
    D_auto_80327ED8 = -1;
    D_80327EE4 = -1;
    D_auto_80327EEC = 0xFF;
    D_auto_80327ED0 = 0;
    D_auto_80327ED4 = 0;
    D_auto_80327EDC = 0;
    D_auto_80327EE0 = 0;
    D_80327EE8 = 0;
    D_80327EF0 = 0xF;
    cartDmaRead(D_B03D6940, D_803DA800, temp_s0);
    func_800F4F60(temp_s0, D_803DA800, 0x25800U, D_803275F4);
    func_800C80E0();
    func_801053B0(1U);
    do {
        func_800A8ECC();
        func_800A8EE0();
        temp_s0_2 = func_800C7FC0();
        func_8007D850();
        D_803276D4 = D_803276D0 + (D_803276D8 * 0x11000);
        func_800C5C60(D_800735F0);
        temp_v1 = D_803276D4;
        D_803276D4 = temp_v1 + 8;
        temp_v1->words.w0 = 0xB8000000;
        temp_v1->words.w1 = 0;
        func_8007EEF8(D_803276D0 + (D_803276D8 * 0x11000));
        temp_v1_2 = D_803276D8 + 1;
        D_803276D8 = temp_v1_2 & -(temp_v1_2 < 3);
        func_8007968C();
        func_8007D998();
        var_a1 = 0;
    } while (!(temp_s0_2 & 0xFF));
    var_a0 = D_80134020;
    var_v1 = D_80134010;
    do {
        temp_v0 = *((*var_v1 * 4) + &D_80133FE4);
        var_v1 += 1;
        var_a1 += 1;
        *var_a0 = temp_v0;
        var_a0 += 1;
    } while (var_a1 < 4);
    temp_v1_3 = temp_s0_2 & 0xFF;
    var_v0 = 2;
    if (temp_v1_3 == 1) {
        var_v0 = 0xB;
        if (D_80134E58 == temp_v1_3) {
            var_v0 = 0xB;
            if (D_80134E5C == 0) {
                func_800D05DC();
                (*(s32 *)((u8 *)(D_80134E78) + 0x10)) = (s32) *D_80134020;
                if (D_auto_80135767 != 0) {
                    return 8;
                }
                var_v0 = 0xB;

                return var_v0;
            }
        }
    }
    return var_v0;
}
#else
INCLUDE_ASM("span_1000", func_800C7D74);
#endif
#include <ultra64.h>
#include "game/sys_80076000.h"
#include "span_1000/code_800ABFD0.h"
s32 func_800C7FC0(void);
s32 func_800C7FC0(void)
{
    s32 buttons;
    s32 result;
    s32 delta;
    s32 left;
    s32 right;
    s32 digit;
    s32 masked;
    u16 held;
    buttons = func_80096920(0, 0);
    result = 0;
    held = buttons;
    if (buttons & 1) {
        D_80327EF0 = -D_80327EF0;
    }
    if (buttons & 8) {
        D_80327EF0 = -D_80327EF0;
    }
    left = (buttons & 2) > 0;
    right = (buttons & 4) > 0;
    delta = right - left;
    D_80134010[D_80327EE8] += delta;
    if (D_80135773 == 0 &&
        D_80134010[D_80327EE8] == 1) {
        D_80134010[D_80327EE8] = delta + 1;
    }
    digit = D_80134010[D_80327EE8];
    if (digit < 0) {
        digit = 9;
    }
    masked = -(digit < 10) & digit;
    D_80134010[D_80327EE8] = masked;
    func_800C80E0();
    if (held & 0x50) {
        result = 1;
    }
    if (held & 0x20) {
        result = 2;
    }
    return result;
}

#include "game/cart_boot.h"




void func_800C80E0(void) {
    s32 previousMode;
    u32 romStart;
    u32 size;
    s32 bundle;

    if (D_80134010[D_80327EE8] >= 10) {
        D_80134010[D_80327EE8] = 0;
    }
    if (D_80134010[D_80327EE8] != D_80327EE4) {
        previousMode = func_800AB95C(4);
        bundle = D_80134010[D_80327EE8];
        size = D_80134080[bundle] - D_80134058[bundle];
        romStart = D_80134058[bundle];
        cartDmaRead(romStart, D_803DA800, size);
        func_800F4F60(size, D_803DA800, 0x25800, D_803275F4);
        func_800AB95C(previousMode);
        D_80133FE0 = 0x40;
        D_80327EE4 = D_80134010[D_80327EE8];
    }
}

INCLUDE_ASM("span_1000", func_800C8204);
#ifdef NON_MATCHING
void func_800C8210(void) {
    s32 *var_s1;
    s32 *var_s1_2;
    s32 temp_a0;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_s0_3;
    s8 *var_v0_2;
    u32 temp_hi;
    u32 temp_s0;
    u32 var_v0;

    if (D_80135773 != 0) {
        var_v0 = 0xA;
    } else {
        var_v0 = 9;
    }
    D_80134AA8 = var_v0;
    var_s0 = D_80134E58;
    if (var_s0 < 4) {
        var_s1 = &D_80134010[var_s0];
        do {
            temp_hi = func_800F38F4() % (u32) D_80134AA8;
            *var_s1 = (s32) temp_hi;
            if ((D_80135773 == 0) && ((s32) temp_hi > 0)) {
                *var_s1 = temp_hi + 1;
            }
            var_s0 += 1;
            var_s1 += 1;
        } while (var_s0 < 4);
    }
    temp_s0 = &D_auto_B03DFD10 - &D_auto_B03DC430;
    cartDmaRead(&D_auto_B03DC430, D_803DA800, temp_s0);
    var_s0_2 = 9;
    func_800F4F60(temp_s0, D_803DA800, 0x25800U, D_803275F4);
    var_v0_2 = &D_auto_80327F39;
    do {
        *var_v0_2 = 0;
        var_s0_2 -= 1;
        var_v0_2 -= 1;
    } while (var_s0_2 >= 0);
    var_s0_3 = 0;
    var_s1_2 = D_80134010;
    do {
        temp_a0 = *var_s1_2;
        var_s1_2 += 1;
        var_s0_3 += 1;
        loadMenuAssetOnce(temp_a0);
    } while (var_s0_3 < 4);
    func_801053B0(1U);
    D_80327F3C = -2;
    D_auto_80327F0C = 0xFF;
    D_auto_80327F08 = 0xFF;
    D_auto_80327F04 = 0xFF;
    D_auto_80327F00 = 0xFF;
    D_80327F20[3] = 0;
    D_80327F20[2] = 0;
    D_80327F20[1] = 0;
    D_80327F20[0] = 0;
    D_auto_80327F1C = -0xF;
    D_auto_80327F18 = -0xF;
    D_auto_80327F14 = -0xF;
    D_80327F10[0] = -0xF;
}
#else
INCLUDE_ASM("span_1000", func_800C8210);
#endif
INCLUDE_ASM("span_1000", func_800C83D4);
#include "game/sys_80076000.h"
#include "shared/bt_menu_render.h"
static inline void draw_frame(f32 *value)
{
    Gfx *dl;
    Gfx *cmd;
    s32 next;
    s32 mask;

    func_8007D850();
    D_803276D4 = D_803276D0 + D_803276D8 * 0x2200;
    func_800C83D4(*value);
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
s32 func_800CA398(void) {
    u8 result;
    s32 i;

    func_800C8210();
    do {
        func_800A8ECC();
        func_800A8EE0();
        result = func_800CA5BC();
        draw_frame(&D_80073700);
    } while (result == 0);
    for (i = 0; i < 3; i++) {
        draw_frame(&D_80073704);
    }
    if (result == 2) {
        return 7;
    }
    for (i = 0; i < 4; i++) {
        D_80134020[i] = D_80134A80[D_80134010[i]];
    }
    return 8;
}

#ifdef NON_MATCHING
u8 func_800CA5BC(void) {
    s32 buttons = func_80096920(0, 0);
    s32 player;
    s32 target;
    s32 delta;
    s32 choice;

    D_80327614 ^= buttons & 0x80;
    if (D_80327614) {
        return 0;
    }
    for (player = 0; player < D_80134E58; player++) {
        if (player != 0) {
            buttons = func_80096920(player, 0);
        }
        if (!D_80327F20[player]) {
            target = player;
            if (player == 0) {
                do {
                    if (buttons & 0x100) {
                        D_80327F3C--;
                    }
                    if (buttons & 0x200) {
                        D_80327F3C++;
                    }
                    if (D_80327F3C < -2) {
                        D_80327F3C = 3;
                    }
                    if (D_80327F3C == -1) {
                        D_80327F3C = D_80134E58;
                    }
                    if (D_80327F3C < D_80134E58 || D_80327F3C == 4) {
                        D_80327F3C = -2;
                    }
                } while (D_80327F3C != -2 && D_80328400[D_80327F3C] == 4);
                if (D_80327F3C != -2) {
                    target = D_80327F3C;
                }
            }
            if (buttons & 1) {
                D_80327F10[target] = -D_80327F10[target];
            }
            if (buttons & 8) {
                D_80327F10[target] = -D_80327F10[target];
            }
            delta = ((buttons & 4) != 0) - ((buttons & 2) != 0);
            choice = D_80134010[target] + delta;
            if (!D_80135773 && choice == 1) {
                choice += delta;
            }
            if (choice < 0) {
                choice = 9;
            }
            if (choice >= 10) {
                choice = 0;
            }
            D_80134010[target] = choice;
            loadMenuAssetOnce(choice);
        }
        if (buttons & 0x10) {
            D_80327F20[player] ^= 1;
        }
        if (player == 0 && (buttons & 0x20)) {
            return 2;
        }
    }
    for (player = 0; player < D_80134E58; player++) {
        if (!D_80327F20[player]) {
            return 0;
        }
    }
    return 1;
}
#else
INCLUDE_ASM("span_1000", func_800CA5BC);
#endif


#ifdef NON_MATCHING
void loadMenuAssetOnce(s32 index) {
    u32 start;
    u32 size;

    if (!D_auto_80327F30[index]) {
        start = D_auto_80134B88[index];
        size = D_auto_80134BB0[index] - start;
        D_auto_80327F30[index] = 1;
        cartDmaRead(start, (s32)D_803DA800, size);
        func_800F4F60(size, D_803DA800, 0xBC00, D_803275F4 + 0xA000 + index * 0xBC00);
    }
}
#else
INCLUDE_ASM("span_1000", loadMenuAssetOnce);
#endif
#include "game/sys_80076000.h"
#include "shared/bt_menu_render.h"





void func_800CA980(void)
{
    u32 size = D_B049DCD0 - D_B049C740;

    if (size <= 0x3A980) {
        cartDmaRead((u32)D_B049C740, D_803275F4, size);
        func_801053B0(1);
        D_80327F40 = 0;
        D_80327F44 = 1;
        func_80079BB4(6);
        func_80079BF4((D_80125794 << 28) >> 16);
    }
}

INCLUDE_ASM("span_1000", func_800CAA04);
#ifdef NON_MATCHING
#include "shared/bt_menu_render.h"
void func_800CAA04(s32);

s32 func_800CBDBC(void) {
    s32 i;
    u8 done;
    u8 *settings;

    func_800CA980();
    do {
        func_800A8ECC();
        func_800A8EE0();
        done = func_800CC1A8();
        func_8007D850();
        D_803276D4 = D_803276D0 + D_803276D8 * (0x11000 / sizeof(Gfx));
        func_800CAA04(D_803276D8);
        gSPEndDisplayList(D_803276D4++);
        func_8007EEF8(D_803276D0 + D_803276D8 * (0x11000 / sizeof(Gfx)));
        D_803276D8 = (D_803276D8 + 1) % 3;
        func_8007968C();
        func_8007D998();
    } while (!done);
    for (i = 0; i < 3; i++) {
        func_8007D850();
        D_803276D4 = D_803276D0 + D_803276D8 * (0x11000 / sizeof(Gfx));
        func_800CAA04(D_803276D8);
        gSPEndDisplayList(D_803276D4++);
        func_8007EEF8(D_803276D0 + D_803276D8 * (0x11000 / sizeof(Gfx)));
        D_803276D8 = (D_803276D8 + 1) % 3;
        func_8007968C();
        func_8007D998();
    }
    switch (D_80134E54) {
    case 2:
        return 5;
    case 3:
        func_800EC380(11);
        func_8010527C();
        D_80327B4C = 2;
        return 13;
    case 4:
        func_800DAD60();
        return 9;
    case 5:
        if (func_800D0994()) {
            D_80134E75 = 2;
            return 10;
        }
        if (!D_8012579D) {
            settings = D_80134E78;
            D_803283B8[0] = settings[0x19];
            memcpy(D_803282A8[0], settings + 0x24, sizeof(D_803282A8[0]));
        }
        return 11;
    case 6:
        if (D_80134E5C) {
            return 7;
        }
        if (D_auto_8012579A) {
            return 3;
        }
        settings = D_80134E78;
        if (!D_auto_80135774) {
            func_800D05DC();
        } else {
            D_80134E64 = settings[0x16];
        }
        D_auto_80135774 = 0;
        if (D_auto_80135767) {
            return 8;
        }
        if (D_auto_80135769 != 0xFF) {
            ((u8 *)D_80134E78)[8] = D_auto_80135769;
        }
        if (D_80135768) {
            return 11;
        }
        return D_auto_8013576F ? 19 : 12;
    default:
        return 2;
    }
}
#else
INCLUDE_ASM("span_1000", func_800CBDBC);
#endif
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_8007A470.h"
#include "span_1000/code_800ABFD0.h"
s32 func_800CC1A8(void)
{
    s32 buttons;
    s32 delta;
    s32 item;
    buttons = func_80096920(0, 0);
    D_80327614 ^= buttons & 0x80;
    if (D_80327614 != 0) {
        return 0;
    }
    delta = 0;
    if (buttons & 1) {
        delta = -1;
        func_800ABF40();
    }
    if (buttons & 8) {
        delta++;
        func_800ABF40();
    }
    D_80134E54 += delta;
    if ((D_80134E74 == 0 || D_80134E5C != 0) && D_80134E54 == 5) {
        D_80134E54 = delta + 5;
    }
    if (D_80134E54 < 0) {
        D_80134E54 = 6;
    }
    if (D_80134E54 >= 7) {
        D_80134E54 = 0;
    }
    delta = 0;
    if (buttons & 2) {
        delta--;
    }
    if (buttons & 4) {
        delta++;
    }
    item = D_80134E54;
    switch (item) {
    case 0:
        if (delta != 0) {
            func_800ABF70();
            D_80134E58 += delta;
            func_800A90E0();
            if (D_80134E58 <= 0) {
                D_80134E58 = D_80126714;
            }
            if (D_80134E58 > D_80126714) {
                D_80134E58 = 1;
            }
            if (D_80134E58 >= 2) {
                D_80134E5C = (D_80134E5C <= 0) ? 1 : D_80134E5C;
            }
        }
        break;
    case 1:
        if (delta != 0) {
            func_800ABF70();
        }
        if (D_80134E58 >= 2) {
            D_80134E5C += delta;
            if (D_80134E5C >= 5) {
                D_80134E5C = item;
            }
            if (D_80134E5C <= 0) {
                D_80134E5C = 4;
            }
        } else {
            D_80134E5C += delta;
            if (D_80134E5C >= 5) {
                D_80134E5C = 0;
            }
            if (D_80134E5C < 0) {
                D_80134E5C = 4;
            }
        }
        break;
    }
    if (buttons & 0x40) {
        D_80134E54 = 6;
        func_800ABF1C();
        return 1;
    }
    if (D_80134E54 >= 2) {
        delta = buttons & 0x10;
        if (delta) {
            func_800ABF1C();
        }
        return delta;
    }
    return 0;
}

void func_800CC470(void) {
    u32 temp_s0;

    temp_s0 = &D_auto_B04B4B00 - &D_auto_B04B39B0;
    cartDmaRead(&D_auto_B04B39B0, D_803DA800, temp_s0);
    func_800F4F60(temp_s0, D_803DA800, 0x25800U, D_803275F4);
    func_801053B0(1U);
}
INCLUDE_ASM("span_1000", func_800CC4E4);
#ifdef NON_MATCHING
s32 func_800CDFFC(void) {
    Gfx *temp_v1;
    Gfx *temp_v1_3;
    s32 temp_s1;
    s32 temp_v1_2;
    s32 temp_v1_4;
    s32 var_s0;
    u32 temp_s0;

    temp_s0 = &D_auto_B04B4B00 - &D_auto_B04B39B0;
    cartDmaRead(&D_auto_B04B39B0, D_803DA800, temp_s0);
    func_800F4F60(temp_s0, D_803DA800, 0x25800U, D_803275F4);
    func_801053B0(1U);
    do {
        func_800A8ECC();
        func_800A8EE0();
        temp_s1 = func_800CE214();
        func_8007D850();
        D_803276D4 = D_803276D0 + (D_803276D8 * 0x11000);
        func_800CC4E4(D_803276D8);
        temp_v1 = D_803276D4;
        D_803276D4 = temp_v1 + 8;
        temp_v1->words.w0 = 0xB8000000;
        temp_v1->words.w1 = 0;
        func_8007EEF8(D_803276D0 + (D_803276D8 * 0x11000));
        temp_v1_2 = D_803276D8 + 1;
        D_803276D8 = temp_v1_2 & -(temp_v1_2 < 3);
        func_8007968C();
        func_8007D998();
    } while (!(temp_s1 & 0xFF));
    var_s0 = 0;
    do {
        var_s0 += 1;
        func_8007D850();
        D_803276D4 = D_803276D0 + (D_803276D8 * 0x11000);
        func_800CC4E4(D_803276D8);
        temp_v1_3 = D_803276D4;
        D_803276D4 = temp_v1_3 + 8;
        temp_v1_3->words.w0 = 0xB8000000;
        temp_v1_3->words.w1 = 0;
        func_8007EEF8(D_803276D0 + (D_803276D8 * 0x11000));
        temp_v1_4 = D_803276D8 + 1;
        D_803276D8 = temp_v1_4 & -(temp_v1_4 < 3);
        func_8007968C();
        func_8007D998();
    } while (var_s0 < 3);
    return (-((temp_s1 & 0xFF) == 2) & 6) | 2;
}
#else
INCLUDE_ASM("span_1000", func_800CDFFC);
#endif
