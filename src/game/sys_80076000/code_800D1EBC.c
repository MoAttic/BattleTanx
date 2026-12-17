#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800E9538.h"
#include "game/cart_boot.h"
#include "include_asm.h"

#include <ultra64.h>
#include "game/sys_80076000.h"
void func_800D1EBC(u32 kind) {
    switch (kind) {
    case 0:
        func_800796F0(0x26, 0);
        break;
    case 1:
        func_800796F0(0x1C, 0);
        break;
    case 2:
        func_800796F0(1, 0);
        break;
    case 3:
        func_800796F0(3, 0);
        break;
    case 4:
        func_800796F0(0xD, 0);
        break;
    }
}

INCLUDE_RODATA("span_1000", D_80073D34);
INCLUDE_DATA("span_1000", D_80073D44);
#include "game/sys_80076000.h"
static inline s32 row_section(s32 row, s32 first, s32 header, s32 base, s32 *isFirst, s32 *offset, s32 section) {
    *isFirst = row == first;
    *offset = row - header - base;
    return section;
}
s32 func_800D1F20(s32 row, s32 count1, s32 count2, s32 count3, s32 count4, s32 *isFirst, s32 *offset) {
    s32 base6;
    s32 base7;
    s32 base8;
    s32 base9;
    s32 end5;
    s32 end6;
    s32 end7;
    s32 end8;
    s32 size;
    if (row < 10) {
        return row_section(row, 0, 0, 0, isFirst, offset, 0);
    }
    if (row < 40) {
        return row_section(row, 10, 10, 0, isFirst, offset, 1);
    }
    if (row < 70) {
        return row_section(row, 40, 40, 0, isFirst, offset, 2);
    }
    if (row < 100) {
        return row_section(row, 70, 70, 0, isFirst, offset, 3);
    }
    if (row < 130) {
        return row_section(row, 100, 100, 0, isFirst, offset, 4);
    }
    base6 = count3 / 200 * 2;
    end5 = base6 + 145;
    if (row < end5) {
        return row_section(row, 130, 130, 0, isFirst, offset, 5);
    }
    size = count1 * 6 + 145;
    base7 = base6 + size;
    end6 = base7 + 15;
    if (row < end6) {
        return row_section(row, end5, 145, base6, isFirst, offset, 6);
    }
    size = count2 * 40 + 15;
    base8 = base7 + size;
    end7 = base8 + 30;
    if (row < end7) {
        return row_section(row, end6, 15, base7, isFirst, offset, 7);
    }
    size = count4 * 40 + 30;
    base9 = base8 + size;
    end8 = base9 + 30;
    if (row < end8) {
        return row_section(row, end7, 30, base8, isFirst, offset, 8);
    }
    return row_section(row, end8, 30, base9, isFirst, offset, 9);
}

INCLUDE_ASM("span_1000", func_800D20E4);
#include "shared/bt_menu_render.h"
#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void func_800D39A4(s32 level, s32 value)
{
    char buffer[64];

    func_8010555C(0xFA, 0x1E, 0x1E, 0xFF);
    func_8010698C(&D_8037A174);
    func_801054E0(2);
    formatString(buffer, D_80073D70, value);
    func_8010552C(0x49, 0x50);
    func_80105A50(&D_8037A174, buffer, 0, 0x140);
    func_8010555C(0xFF, 0xFF, 0xFF, 0xFF);
    if (level >= 0x2E) {
        func_8010552C(0x2E, 0x6E);
        func_80105A50(&D_8037A174, D_80073D84, 0, 0x140);
    }
}
#include "game/sys_80076000.h"


void func_800D3A7C(s32 arg0, s32 arg1) {
    s32 temp_v1;

    temp_v1 = D_80134FD4 + (arg0 * 6) + 0xF;
    D_80134FD8 = temp_v1;
    D_80134FDC = temp_v1 + (arg1 * 0x28) + 0x1E;
}

s32 func_800D3AC4(s32 value, s32 arg1, s32 arg2, s32 *exact, s32 *offset) {
    s32 i;
    for (i = 0; i < 8; i++) {
        if (value < D_80134FC0[i]) {
            *exact = value == D_80134FC0[i - 1];
            *offset = value - D_80134FC0[i - 1];
            return i;
        }
    }
    return 8;
}

void func_800D3B2C(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    char title[32];
    char value[16];
    char line[32];

    func_8010555C(0xFA, 0x1E, 0x1E, 0xFF);
    func_80102050(0x1C, 0x17, 0, 1);
    func_8010316C();
    func_8010555C(0xFF, 0, 0, 0xFF);
    func_8010698C(&D_8037A174);
    func_801054E0(2);
    formatString(title, D_80073D90);
    func_8010552C(0x49, 0x1E);
    func_80105A50(&D_8037A174, title, 0, 0x140);
    func_8010555C(0xFF, 0xFF, 0xFF, 0xFF);
    func_801054E0(4);
    func_800DD310(arg0, arg1, arg2, arg3, D_80134E64, value);
    formatString(line, D_80073C80, value);
    func_8010552C(0, 0xBE);
    func_80105A50(&D_8037A174, line, 0, 0x140);
}
#include "game/sys_80076000.h"
#include "shared/bt_menu_render.h"
void func_800D3C84(s32 value)
{
    char text[32];
    formatString(text, D_80073D9C, value);
    func_8010552C(0, 0x3E);
    func_80105A50(&D_8037A174, text, 0, 0x140);
}

#include "shared/bt_menu_render.h"
#include "game/sys_80076000.h"

void func_800D3CD4(void) {
    func_8010552C(0x2E, 0x56);
    func_80105584(&D_8037A174, &D_80073DB0);
}

#ifdef NON_MATCHING
void func_800D3D10(s32 kind) {
    char buffer[32];
    const char *message;

    switch (kind) {
    case 0: message = D_80073DBC; break;
    case 1: message = D_80073DD0; break;
    case 2: message = D_80073DE4; break;
    case 3: message = D_80073E00; break;
    case 4: message = D_80073E20; break;
    case 5: message = D_80073E3C; break;
    case 6: message = D_80073E50; break;
    case 7: message = D_80073E68; break;
    case 8: message = D_80073E84; break;
    case 9: message = D_80073EA0; break;
    case 10:
    case 11:
    case 12:
    case 13:
        message = D_80073EBC;
        break;
    default:
        message = D_80073ED4;
        break;
    }
    formatString(buffer, message);
    func_8010552C(0x2E, 0x56);
    func_80105584((s32 *)&D_8037A174, buffer);
}
#else
INCLUDE_ASM("span_1000", func_800D3D10);
#endif

#ifdef NON_MATCHING
void func_800D3E28(s32 tick, s32 kind, s32 points, s32 bonus, s32 level, s32 time, s32 mode) {
    s32 exact, offset, phase, count;
    s32 *message;

    if (tick == 0) {
        func_800D3A7C(points, bonus);
    }
    phase = func_800D3AC4(tick, points, bonus, &exact, &offset);
    func_800D3B2C(level, points + bonus - 1, time, mode);
    if (phase < 2) {
        return;
    }
    if (phase <= 3) {
        if (exact) {
            func_800796F0(0x26, 0);
        }
        func_800D3C84(kind);
        if (phase == 3) {
            func_800D3CD4();
        }
        return;
    }
    if (phase == 5 || phase == 6) {
        func_8010555C(255, 255, 255, 255);
        func_8010552C(46, 106);
        func_80105584((s32 *)&D_8037A174, &D_80073CA8);
    }
    func_800D3C84(kind);
    func_800D3D10(kind);
    if (phase == 6) {
        count = offset / 6;
        if (count > points) {
            count = points;
        } else if (offset && offset == count * 6) {
            func_800796F0(1, 0);
        }
        func_800D1BA0(count);
    } else if (phase >= 7) {
        message = phase == 8 ? &D_80073CBC : (bonus ? &D_80073CC8 : &D_80073CDC);
        func_8010555C(255, 255, 255, 255);
        func_8010552C(46, 106);
        func_80105584((s32 *)&D_8037A174, message);
        count = bonus;
        if (phase == 7) {
            count = offset / 40;
            if (count > bonus) {
                count = bonus;
            } else if (offset && offset == count * 40) {
                func_800796F0(3, 0);
            }
        }
        func_800D1BA0(points + count);
    }
}
#else
INCLUDE_ASM("span_1000", func_800D3E28);
#endif
INCLUDE_ASM("span_1000", func_800D4408);

#ifdef NON_MATCHING
#include "shared/bt_span_1000_code_80094704.h"

void controllerInitBindings(void) {
    s32 player;

    for (player = 0; player < 4; player++) {
        const u32 *bindings;
        s32 i;

        D_803283B8[player] = D_803282A0[player] = func_80096760();
        bindings = controllerGetPreset(D_803283B8[player]);
        for (i = 0; i < 17; i++) {
            D_803282A8[player][i] = bindings[i];
        }
    }
}
#else
INCLUDE_ASM("span_1000", controllerInitBindings);
#endif
void func_800D44CC(void) {
    u32 temp_s0;

    temp_s0 = &D_auto_B04B1300 - D_B04AD7E0;
    cartDmaRead(D_B04AD7E0, D_803DA800, temp_s0);
    func_800F4F60(temp_s0, D_803DA800, 0x25800U, D_803275F4);
    D_auto_80328290[3] = 0xA;
    D_auto_80328290[2] = 0xA;
    D_auto_80328290[1] = 0xA;
    D_auto_80328290[0] = 0xA;
}
INCLUDE_ASM("span_1000", func_800D455C);
#ifdef NON_MATCHING
s32 func_800D6060(void) {
    Gfx *temp_v1;
    Gfx *temp_v1_3;
    s32 temp_s0_2;
    s32 temp_v1_2;
    s32 temp_v1_4;
    s32 var_s0;
    u32 temp_s0;

    temp_s0 = &D_auto_B04B1300 - D_B04AD7E0;
    cartDmaRead(D_B04AD7E0, D_803DA800, temp_s0);
    func_800F4F60(temp_s0, D_803DA800, 0x25800U, D_803275F4);
    D_auto_80328290[3] = 0xA;
    D_auto_80328290[2] = 0xA;
    D_auto_80328290[1] = 0xA;
    D_auto_80328290[0] = 0xA;
    do {
        func_800A8ECC();
        func_800A8EE0();
        temp_s0_2 = func_800D64CC();
        func_8007D850();
        D_803276D4 = D_803276D0 + (D_803276D8 * 0x11000);
        func_800D455C(D_803276D8);
        temp_v1 = D_803276D4;
        D_803276D4 = temp_v1 + 8;
        temp_v1->words.w0 = 0xB8000000;
        temp_v1->words.w1 = 0;
        func_8007EEF8(D_803276D0 + (D_803276D8 * 0x11000));
        temp_v1_2 = D_803276D8 + 1;
        D_803276D8 = temp_v1_2 & -(temp_v1_2 < 3);
        func_8007968C();
        func_8007D998();
        var_s0 = 0;
    } while (!(temp_s0_2 & 0xFF));
    do {
        var_s0 += 1;
        func_8007D850();
        D_803276D4 = D_803276D0 + (D_803276D8 * 0x11000);
        func_800D455C(D_803276D8);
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
    return 5;
}
#else
INCLUDE_ASM("span_1000", func_800D6060);
#endif
#include "game/sys_80076000.h"
static inline u8 find_slot(s32 player, s32 n) {
    u8 i;
    for (i = 0; i < 17; i++) {
        if (D_803282A8[player][i] <= 0xFFFFF) {
            if (--n == -1) {
                break;
            }
        }
    }
    return i;
}
void func_800D6274(s32 player, s32 n, u32 value) {
    s32 ok = 1;
    u8 slot = find_slot(player, n);
    s32 other = -1;
    u32 old = D_803282A8[player][slot];
    s32 i;
    for (i = 0; i < D_80135034[D_803283B8[player]]; i++) {
        if (D_803282A8[player][find_slot(player, i)] == value) {
            other = find_slot(player, i);
            break;
        }
    }
    if (other == -1) {
        for (i = 0; i < 17; i++) {
            if (D_803282A8[player][i] == value) {
                ok = 0;
                break;
            }
        }
    }
    if (ok) {
        D_803282A8[player][slot] = value;
        if (other >= 0) {
            D_803282A8[player][other] = old;
        }
        if (slot == 10) {
            D_803282A8[player][12] = value;
        }
        if (slot == 11) {
            D_803282A8[player][13] = value;
        }
    }
}

#ifdef NON_MATCHING
#include "span_1000/code_800ABFD0.h"
#include "shared/bt_span_1000_code_80094704.h"

static void controllerApplyPreset(s32 player, s32 step) {
    u32 *preset;
    s32 i;

    if (player == 0) {
        D_8012579D = 1;
    }
    D_803282A0[player] = (D_803282A0[player] + step) % 4;
    D_803283B8[player] = D_803282A0[player];
    preset = controllerGetPreset(D_803283B8[player]);
    for (i = 0; i < 17; i++) {
        D_803282A8[player][i] = preset[i];
    }
}

s32 func_800D64CC(void) {
    s32 player, buttons, move;
    s32 *cursor;
    u32 pressed;
    u8 combined = 0;
    u8 ready = 1;

    if (D_80327614) {
        D_80327614 ^= func_80096920(0, 0) & 0x80;
        return 0;
    }
    for (player = 0; player < D_80126714; player++) {
        cursor = &D_auto_80328290[player];
        if (*cursor < D_80135034[D_803283B8[player]]) {
            pressed = controllerReadRaw(player)->pressed & 0xE03F;
            if (pressed) {
                func_800D6274(player, *cursor, pressed & (0U - pressed));
                if (player == 0) {
                    D_8012579D = 1;
                }
            }
        }
        buttons = func_80096920(player, 1);
        combined |= buttons;
        if (*cursor >= 8) {
            D_80327614 ^= buttons & 0x80;
        }
        if (*cursor == 9) {
            if (buttons & 4) {
                controllerApplyPreset(player, 1);
            }
            if (buttons & 2) {
                controllerApplyPreset(player, 3);
            }
            if (buttons & 0x10) {
                controllerApplyPreset(player, 0);
            }
        }
        move = 0;
        if (buttons & 1) {
            move--;
            func_800ABF40();
        }
        if (buttons & 8) {
            move++;
            func_800ABF40();
        }
        *cursor += move;
        if (*cursor < 0) {
            *cursor = 0;
        }
        if (*cursor > 10) {
            *cursor = 10;
        }
        if (*cursor != 10) {
            ready = 0;
        }
        if (*cursor != 9) {
            D_803282A0[player] = D_803283B8[player];
        }
    }
    return ready && (combined & 0x30);
}
#else
INCLUDE_ASM("span_1000", func_800D64CC);
#endif

INCLUDE_ASM("span_1000", func_800D68C8);
#include "game/sys_80076000.h"


void func_800D68D0(void) {
    D_803283C4 = 2;
    D_803283C0 = 2;
    D_80328400[0] = 0;
    D_80328404 = 1;
    D_801352A4 = 0;
}

#include "game/sys_80076000.h"
#include "game/cart_boot.h"




void func_800D6908(void)
{
    u32 size = D_B03D6940 - D_B03D16D0;
    s32 *option = D_80328400;
    s32 i;

    cartDmaRead((u32)D_B03D16D0, D_803DA800, size);
    func_800F4F60(size, D_803DA800, 0x25800, D_803275F4);
    D_803283E8 = -2;
    D_803283C4 = 0;
    for (i = 0; i < 4; i++) {
        D_803283F0[i] = 0;
        if (i < D_80134E58) {
            D_803283C8[i] = 0;
            D_803283C4++;
        } else if (option[i] < 4) {
            D_803283D8[i] = 1;
            D_801262C0[i] = 3;
            D_803283C4++;
        } else {
            option[i] = 4;
            D_803283D8[i] = 2;
            D_801262C0[i] = 4;
        }
    }
    D_803283C0 = func_800D9024();
}

#ifdef NON_MATCHING
void func_800D6A54(void) {
    s32 *var_a0;
    s32 *var_a2;
    s32 *var_a3;
    s32 *var_t0;
    s32 *var_v1_2;
    s32 temp_a0;
    s32 var_a1;
    s32 var_t1;
    s32 var_v1;
    u32 temp_s0;

    temp_s0 = D_B03D6940 - D_B03D16D0;
    cartDmaRead(D_B03D16D0, D_803DA800, temp_s0);
    func_800F4F60(temp_s0, D_803DA800, 0x25800U, D_803275F4);
    temp_a0 = D_80134E58 < 2;
    var_v1 = 2;
    if (temp_a0 == 0) {
        var_v1 = D_80134E58;
    }
    D_803283C4 = var_v1;
    var_t1 = 2;
    if (temp_a0 == 0) {
        var_t1 = D_80134E58;
    }
    var_a1 = 0;
    var_a2 = D_801262C0;
    var_a0 = D_803283D8;
    var_v1_2 = D_80328400;
    var_t0 = D_803283C8;
    var_a3 = D_803283F0;
    D_803283C0 = var_t1;
    D_803283E8 = -2;
    do {
        *var_a3 = 0;
        if (var_a1 < D_80134E58) {
            *var_v1_2 = var_a1;
            *var_a0 = 0;
            *var_t0 = 0;
            *var_a2 = 1;
        } else {
            *var_v1_2 = 4;
            *var_a0 = 2;
            *var_a2 = 4;
        }
        var_a2 += 1;
        var_a0 += 1;
        var_v1_2 += 1;
        var_t0 += 1;
        var_a1 += 1;
        var_a3 += 1;
    } while (var_a1 < 4);
    if (D_80134E58 == 1) {
        D_803283C0 = 2;
        D_auto_803283DC = D_80134E58;
        D_80328404 = D_80134E58;
        D_801262C4 = 3;
    }
}
#else
INCLUDE_ASM("span_1000", func_800D6A54);
#endif
INCLUDE_ASM("span_1000", func_800D6BC0);
#ifdef NON_MATCHING
s32 func_800D89F4(void) {
    Gfx *temp_v1;
    Gfx *temp_v1_3;
    s32 temp_v1_2;
    s32 temp_v1_4;
    s32 var_s0;
    s32 var_s1;
    s32 var_v0;

    var_s1 = 0;
    if (D_80134E58 == D_801352A4) {
        func_800D6908();
    } else {
        func_800D6A54();
    }
    D_801352A4 = D_80134E58;
    var_s0 = 0;
    if (!(0 & 0xFF)) {
        do {
            func_800A8ECC();
            func_800A8EE0();
            var_s1 = func_800D8C20();
            func_8007D850();
            D_803276D4 = D_803276D0 + (D_803276D8 * 0x11000);
            func_800D6BC0(D_803276D8);
            temp_v1 = D_803276D4;
            D_803276D4 = temp_v1 + 8;
            temp_v1->words.w0 = 0xB8000000;
            temp_v1->words.w1 = 0;
            func_8007EEF8(D_803276D0 + (D_803276D8 * 0x11000));
            temp_v1_2 = D_803276D8 + 1;
            D_803276D8 = temp_v1_2 & -(temp_v1_2 < 3);
            func_8007968C();
            func_8007D998();
        } while (!(var_s1 & 0xFF));
        var_s0 = 0;
    }
    do {
        var_s0 += 1;
        func_8007D850();
        D_803276D4 = D_803276D0 + (D_803276D8 * 0x11000);
        func_800D6BC0(D_803276D8);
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
    if ((var_s1 & 0xFF) != 1) {
        return 2;
    }
    var_v0 = 4;
    if (D_80134E5C == 4) {
        var_v0 = 8;
    }
    return var_v0;
}
#else
INCLUDE_ASM("span_1000", func_800D89F4);
#endif
#ifdef NON_MATCHING
#include "span_1000/code_800ABFD0.h"

s32 func_800D8C20(void) {
    s32 buttons = func_80096920(0, 0);
    s32 player, slot, step, previous, ready;

    D_80327614 ^= buttons & 0x80;
    if (D_80327614) {
        return 0;
    }
    for (player = 0; player < D_80134E58; player++) {
        if (player) {
            buttons = func_80096920(player, 0);
        }
        if (buttons & 0x10) {
            D_803283C8[player] = !D_803283C8[player];
        }
        if (!player && (buttons & 0x20)) {
            return 2;
        }
        if (D_803283C8[player]) {
            continue;
        }
        slot = player;
        if (!player) {
            if (buttons & 0x100) D_803283E8--;
            if (buttons & 0x200) D_803283E8++;
            if (D_803283E8 < -2) D_803283E8 = 3;
            if (D_803283E8 == -1) D_803283E8 = D_80134E58;
            if (D_803283E8 < D_80134E58 || D_803283E8 == 4) D_803283E8 = -2;
            if (D_803283E8 != -2) slot = D_803283E8;
        }
        if (D_803283D8[slot] != 2) {
            if (buttons & 1) D_803283F0[slot]--;
            if (buttons & 8) D_803283F0[slot]++;
            D_803283F0[slot] &= 1;
        }
        step = ((buttons & 2) != 0) - ((buttons & 4) != 0);
        if (!step) continue;
        if (D_803283F0[slot]) {
            do {
                D_80328400[slot] = (D_80328400[slot] + step) & 3;
            } while (func_800D9024() == 1);
        } else if (slot < D_80134E58) {
            D_801262C0[slot] += step;
            if (D_801262C0[slot] >= 3) D_801262C0[slot] = 0;
            if (D_801262C0[slot] < 0) D_801262C0[slot] = 2;
        } else if (D_803283D8[slot] == 2) {
            D_803283D8[slot] = 1;
            D_80328400[slot] = 0;
            D_801262C0[slot] = 3;
            D_803283C4++;
        } else if (D_803283C4 >= 3) {
            previous = D_80328400[slot];
            D_80328400[slot] = 4;
            if (func_800D9024() < 2) {
                D_80328400[slot] = previous;
            } else {
                D_803283D8[slot] = 2;
                D_801262C0[slot] = 4;
                D_803283C4--;
            }
        }
    }
    ready = 0;
    for (player = 0; player < D_80134E58; player++) {
        ready += D_803283C8[player] != 0;
    }
    return ready == D_80134E58;
}
#else
INCLUDE_ASM("span_1000", func_800D8C20);
#endif
#include "game/sys_80076000.h"



s32 func_800D9024(void)
{
    s32 count = 0;
    s32 value;
    s32 i;

    for (value = 0; value < 4; value++) {
        for (i = 0; i < 4; i++) {
            if (D_80328400[i] == value) {
                count++;
                break;
            }
        }
    }
    return count;
}
