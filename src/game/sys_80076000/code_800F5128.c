#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800E9538.h"
#include "shared/bt_externs.h"
#endif
#include "include_asm.h"

#include "shared/bt_span_1000_code_800F45C8.h"
#include "span_1000/code_800F45C8.h"

/* func_800F5128 -- shifts seventeen fresh bits from func_800F58F0 into D_8035CD24. */



void func_800F5128(void) {
    int i;
    for (i = 0; i <= 16; i++) {
        D_8035CD24 = D_8035CD24 * 2 + func_800F58F0();
    }
}

/* func_800F5178 -- the adaptive model's initial state, as LZARI's StartModel sets it up.
 *
 * Every symbol starts with frequency one, so the cumulative table counts down from 314 to 0; the
 * position table is the running sum of 10000 / (i + 200) over the 4096-entry window. */

     /* char_to_sym */
 /* sym_to_char */
 /* sym_freq */
 /* sym_cum */
      /* position_cum */

void func_800F5178(void) {
    int ch, sym, i;

    D_8035DC00[314] = 0;
    for (sym = 314; sym >= 1; sym--) {
        ch = sym - 1;
        D_8035CD30[ch] = sym;
        D_8035D220[sym] = ch;
        D_8035D710[sym] = 1;
        D_8035DC00[sym - 1] = D_8035DC00[sym] + D_8035D710[sym];
    }
    D_8035D710[0] = 0;
    D_8035E0F0[4096] = 0;
    for (i = 4096; i >= 1; i--)
        D_8035E0F0[i - 1] = D_8035E0F0[i] + 10000 / (i + 200);
}

#ifdef NON_MATCHING
#include <ultra64.h>
#include "span_1000/code_800F45C8.h"
#include "game/frame_state.h"

void func_800F5264(s32 arg0) {
    s32 *temp_a0;
    s32 *temp_a3;
    s32 *temp_v0_2;
    s32 *temp_v1;
    s32 *temp_v1_2;
    s32 *var_a0_2;
    s32 *var_a1;
    s32 *var_a1_2;
    s32 *var_v1_2;
    s32 temp_a0_2;
    s32 temp_a1;
    s32 var_a0;
    s32 var_a2;
    s32 var_a2_2;
    s32 var_a2_3;
    s32 var_v0;
    u32 *var_v1;
    u32 temp_v0;

    if ((u32) *D_8035DC00 >= 0x7FFFU) {
        var_a0 = 0;
        var_a2 = 0x13A;
        var_v1 = &D_8035DBF8;
        var_a1 = &D_8035DC00[0x13A];
        do {
            *var_a1 = var_a0;
            var_a1 -= 4;
            var_a2 -= 1;
            temp_v0 = (u32) (*var_v1 + 1) >> 1;
            var_a0 += temp_v0;
            *var_v1 = temp_v0;
            var_v1 -= 4;
        } while (var_a2 > 0);
        *D_8035DC00 = var_a0;
    }
    var_a2_2 = arg0;
    temp_a3 = &D_8035D710[var_a2_2];
    temp_a0 = &(D_8035D710 - 4)[var_a2_2];
    var_v0 = var_a2_2 < arg0;
    if (*temp_a3 == *temp_a0) {
        var_a1_2 = temp_a0;
        var_a0_2 = temp_a3;
        do {
            var_a1_2 -= 4;
            var_a0_2 -= 4;
            var_a2_2 -= 1;
        } while (*var_a0_2 == *var_a1_2);
        var_v0 = var_a2_2 < arg0;
    }
    if (var_v0 != 0) {
        temp_v1 = &D_8035D220[var_a2_2];
        temp_a1 = *temp_v1;
        temp_v0_2 = &D_8035D220[arg0];
        temp_a0_2 = *temp_v0_2;
        *temp_v1 = temp_a0_2;
        *temp_v0_2 = temp_a1;
        D_8035CD30[temp_a1] = arg0;
        D_8035CD30[temp_a0_2] = var_a2_2;
    }
    temp_v1_2 = &D_8035D710[var_a2_2];
    var_a2_3 = var_a2_2 - 1;
    *temp_v1_2 += 1;
    if (var_a2_3 >= 0) {
        var_v1_2 = &D_8035DC00[var_a2_3];
        do {
            var_a2_3 -= 1;
            *var_v1_2 += 1;
            var_v1_2 -= 4;
        } while (var_a2_3 >= 0);
    }
}
#else
INCLUDE_ASM("span_1000", func_800F5264);
#endif
#include "game/mapped_data.h"
void func_800F5264(s32 symbol);
int func_800F5850(u32 value);
int func_800F58A0(u32 value);

/* Decode a symbol from the half open arithmetic coding interval. */
s32 func_800F53B8(void) {
    u32 range = D_auto_8035CD20 - D_auto_8035CD1C;
    u32 scaled = ((D_8035CD24 - D_auto_8035CD1C + 1) * D_8035DC00[0] - 1) / range;
    s32 symbol = func_800F5850(scaled);
    s32 value;

    D_auto_8035CD20 = D_auto_8035CD1C + range * D_8035DC00[symbol - 1] / D_8035DC00[0];
    D_auto_8035CD1C += range * D_8035DC00[symbol] / D_8035DC00[0];
    for (;;) {
        if (D_auto_8035CD1C >= 0x10000) {
            D_auto_8035CD1C -= 0x10000;
            D_8035CD24 -= 0x10000;
            D_auto_8035CD20 -= 0x10000;
        } else if (D_auto_8035CD1C >= 0x8000 && D_auto_8035CD20 <= 0x18000) {
            D_auto_8035CD1C -= 0x8000;
            D_auto_8035CD20 -= 0x8000;
            D_8035CD24 -= 0x8000;
        } else if (D_auto_8035CD20 > 0x10000) {
            break;
        }
        D_auto_8035CD1C <<= 1;
        D_auto_8035CD20 <<= 1;
        D_8035CD24 = D_8035CD24 * 2 + func_800F58F0();
    }
    value = D_8035D220[symbol];
    func_800F5264(symbol);
    return value;
}

/* Decode a position from the half open arithmetic coding interval. */
s32 func_800F5610(void) {
    u32 range = D_auto_8035CD20 - D_auto_8035CD1C;
    u32 scaled = ((D_8035CD24 - D_auto_8035CD1C + 1) * D_8035E0F0[0] - 1) / range;
    s32 position = func_800F58A0(scaled);

    D_auto_8035CD20 = D_auto_8035CD1C + range * D_8035E0F0[position] / D_8035E0F0[0];
    D_auto_8035CD1C += range * D_8035E0F0[position + 1] / D_8035E0F0[0];
    for (;;) {
        if (D_auto_8035CD1C >= 0x10000) {
            D_auto_8035CD1C -= 0x10000;
            D_8035CD24 -= 0x10000;
            D_auto_8035CD20 -= 0x10000;
        } else if (D_auto_8035CD1C >= 0x8000 && D_auto_8035CD20 <= 0x18000) {
            D_auto_8035CD1C -= 0x8000;
            D_auto_8035CD20 -= 0x8000;
            D_8035CD24 -= 0x8000;
        } else if (D_auto_8035CD20 > 0x10000) {
            break;
        }
        D_auto_8035CD1C <<= 1;
        D_auto_8035CD20 <<= 1;
        D_8035CD24 = D_8035CD24 * 2 + func_800F58F0();
    }
    return position;
}

#ifdef NON_MATCHING
#include "span_1000/code_800F45C8.h"
int func_800F5850(u32 arg0) {
    s32 temp_v1;
    s32 var_a1;
    s32 var_a2;

    var_a1 = 1;
    var_a2 = 0x13A;
    do {
        temp_v1 = (s32) (var_a1 + var_a2) / 2;
        if (arg0 >= (u32) D_8035DC00[temp_v1]) {
            var_a2 = temp_v1;
        } else {
            var_a1 = temp_v1 + 1;
        }
    } while (var_a1 < var_a2);
    return var_a1;
}
#else
INCLUDE_ASM("span_1000", func_800F5850);
#endif
#ifdef NON_MATCHING
#include "span_1000/code_800F45C8.h"
int func_800F58A0(u32 arg0) {
    s32 temp_v1;
    s32 var_a1;
    s32 var_a2;

    var_a1 = 1;
    var_a2 = 0x1000;
    do {
        temp_v1 = (s32) (var_a1 + var_a2) / 2;
        if (arg0 >= (u32) D_8035E0F0[temp_v1]) {
            var_a2 = temp_v1;
        } else {
            var_a1 = temp_v1 + 1;
        }
    } while (var_a1 < var_a2);
    return var_a1 - 1;
}
#else
INCLUDE_ASM("span_1000", func_800F58A0);
#endif
#ifdef NON_MATCHING
#include "shared/bt_span_1000_code_800F45C8.h"

int func_800F58F0(void) {
    u32 temp_v0;
    u8 *temp_v1;

    temp_v0 = (u32) D_80362108 >> 1;
    D_80362108 = temp_v0;
    if (temp_v0 == 0) {
        temp_v1 = D_803620FC;
        D_803620FC = temp_v1 + 1;
        D_80362108 = 0x80;
        D_80362104 = (s32) *temp_v1;
    }
    return (D_80362104 & D_80362108) != 0;
}
#else
INCLUDE_ASM("span_1000", func_800F58F0);
#endif
INCLUDE_ASM("span_1000", func_800F5954);
#ifdef NON_MATCHING
#include "game/cart_boot.h"
#include "shared/bt_rom_assets.h"
#include "span_1000/code_8007A470.h"


void func_800F5960(void) {
    S *settings = func_8007AAF4();
    u8 *start;
    u32 size;
    s32 index;

    D_auto_8037FD78 = 0;
    D_auto_8037A170 = 128;
    D_auto_8037A160 = settings->unk4;
    func_800F45C8();
    if (func_8007C6D8()) {
        D_auto_8037A168 = D_auto_801427C8[settings->unk8];
        D_auto_8037A16C = D_auto_80142894[settings->unk8];
    }
    size = D_B0319B30 - D_auto_B0316C60;
    if (size > 0x3000) {
        return;
    }
    cartDmaRead((s32)D_auto_B0316C60, (s32)&D_auto_8037FD80, size);
    if (D_80134E58 > 0 && D_80134E58 < 5) {
        if (D_80134E58 < 3) {
            start = D_auto_B0308290;
            size = D_auto_B030BFE0 - start;
        } else {
            start = D_auto_B03102D0;
            size = D_auto_B0312D90 - start;
        }
        if (size > 0x5000) {
            return;
        }
        cartDmaRead((s32)start, (s32)D_auto_8037AD78, size);
    }
    index = D_801416F8[D_auto_8037A160];
    D_auto_8037A164 = -1;
    if (index != -1) {
        D_auto_8037A164 = index;
        start = D_auto_80141768[index].start;
        size = D_auto_80141768[index].end - start;
        if (size > 0x5000) {
            return;
        }
        if (size != 0) {
            cartDmaRead((s32)start, (s32)&D_auto_80382D80, size);
        }
    }
    index = D_auto_80141560[D_auto_8037A160];
    if (index != 0) {
        start = D_auto_80141308[index].start;
        size = D_auto_80141308[index].end - start;
        if (size != 0 && size <= 0xC00) {
            cartDmaRead((s32)start, (s32)D_auto_8037A178, size);
        }
    }
}
#else
INCLUDE_ASM("span_1000", func_800F5960);
#endif

#ifdef NON_MATCHING
s32 func_8007EF1C(s32 *);
s32 func_8007EF40(s32 *);
s32 func_800C4E44(Gfx **);
s32 func_800F4794(s32);
s32 func_800F6934(s32);
s32 func_800F8120(s32);
s32 func_800F9F34(s32);
s32 func_800FC674(s32);
s32 func_80105290(Gfx **);
#include "game/display_state.h"

s32 func_800F5B6C(void) {
    Gfx *temp_t7;
    Gfx *temp_v0;
    Gfx *temp_v0_2;
    Gfx *temp_v1_5;
    s32 *var_a0;
    s32 temp_a3;
    s32 temp_s0;
    s32 temp_s1;
    s32 temp_v0_3;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 var_a1;
    s32 var_v0;
    u32 temp_v0_5;
    u32 var_a2;
    u8 temp_v0_4;

    D_auto_8037A170 = 0xFF;
    D_auto_8037A140 = func_8007AAA0();
    D_8037A174 = (D_auto_801416F4 << 0xF) + &D_auto_80362120;
    func_8007EF40(&D_auto_01000138);
    func_8007EF1C(&D_auto_01000138);
    temp_v0 = D_8037A174;
    D_8037A174 = temp_v0 + 8;
    D_8037A174 = temp_v0 + 0x10;
    D_8037A174 = temp_v0 + 0x18;
    D_8037A174 = temp_v0 + 0x20;
    D_8037A174 = temp_v0 + 0x28;
    D_8037A174 = temp_v0 + 0x30;
    D_8037A174 = temp_v0 + 0x38;
    D_8037A174 = temp_v0 + 0x40;
    (*(s32 *)((u8 *)(temp_v0) + 0x3C)) = 0xC00;
    temp_v0->words.w0 = 0xE7000000;
    temp_v0->words.w1 = 0;
    (*(s32 *)((u8 *)(temp_v0) + 8)) = 0xBA001402;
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
    D_8037A174 = temp_v0 + 0x48;
    (*(s32 *)((u8 *)(temp_v0) + 0x40)) = 0xBA000E02;
    (*(s32 *)((u8 *)(temp_v0) + 0x44)) = 0x8000;
    func_800F66F0();
    if ((u32) (D_8012578C - 9) < 2U) {
        if (D_auto_801B4AD4 == 0) {
            func_8010698C((Unknown800AB128 **) &D_8037A174);
            func_801054E0(2);
            func_8010555C(0xFA, 0x1E, 0x1E, 0xFF);
            func_8010552C(0, 0x64);
            func_80105A50(&D_8037A174, &D_80075000, 0, 0x140);
            func_801054E0(4);
            func_8010555C(0xFF, 0xFF, 0xFF, 0xFF);
            func_8010552C(0x64, 0x8C);
            func_80105584((s32 *) &D_8037A174, &D_80075018);
            temp_v0_2 = D_8037A174;
            temp_v0_2->words.w0 = 0xFCFFFFFF;
            temp_v0_2->words.w1 = 0xFFFCF279;
            (*(s32 *)((u8 *)(temp_v0_2) + 8)) = 0xBA000E02;
            (*(s32 *)((u8 *)(temp_v0_2) + 0xC)) = 0x8000;
            (*(s32 *)((u8 *)(temp_v0_2) + 0x10)) = 0xFD100000;
            (*(s32 *)((u8 *)(temp_v0_2) + 0x18)) = 0xE8000000;
            (*(s32 *)((u8 *)(temp_v0_2) + 0x24)) = 0x07000000;
            (*(s32 *)((u8 *)(temp_v0_2) + 0x28)) = 0xE6000000;
            (*(s32 *)((u8 *)(temp_v0_2) + 0x30)) = 0xF0000000;
            (*(s32 *)((u8 *)(temp_v0_2) + 0x1C)) = 0;
            (*(s32 *)((u8 *)(temp_v0_2) + 0x20)) = 0xF5000100;
            (*(s32 *)((u8 *)(temp_v0_2) + 0x2C)) = 0;
            (*(s32 *)((u8 *)(temp_v0_2) + 0x34)) = 0x073FC000;
            (*(s32 *)((u8 *)(temp_v0_2) + 0x38)) = 0xE7000000;
            (*(s32 *)((u8 *)(temp_v0_2) + 0x3C)) = 0;
            (*(void **)((u8 *)(temp_v0_2) + 0x14)) = (void *) (D_auto_8037FD88 + (&D_auto_8037FD88 - 8));
            D_8037A174 = temp_v0_2 + 8;
            D_8037A174 = temp_v0_2 + 0x10;
            D_8037A174 = temp_v0_2 + 0x18;
            D_8037A174 = temp_v0_2 + 0x20;
            D_8037A174 = temp_v0_2 + 0x28;
            D_8037A174 = temp_v0_2 + 0x30;
            D_8037A174 = temp_v0_2 + 0x38;
            D_8037A174 = temp_v0_2 + 0x40;
            func_800F3D40(&D_8037A174, D_auto_8037FD88 + (&D_auto_8037FD88 + 0x1F8), 2, 1, 9, 9, 0x20, 0x20, 0x8E, 0x8C, 9, 9, 0, 0, D_80075030, D_80075030);
        }
        goto block_63;
    }
    if ((D_8012578C == 8) || (D_80135770 != 0) || (D_auto_8013576F != 0)) {
        temp_v1 = D_80327B4C;
        if (temp_v1 == 0xF) {
            func_800B8804(&D_8037A174);
        }
        if (temp_v1 == 0x10) {
            func_800BC4A8(&D_8037A174);
        }
        temp_v1_2 = D_80327B4C;
        if (temp_v1_2 == 0x11) {
            func_800BFFC8(&D_8037A174);
        }
        if (temp_v1_2 == 0x12) {
            func_800C3730(&D_8037A174);
        }
        temp_v1_3 = D_80327B4C;
        if (temp_v1_3 == 0x13) {
            func_800C4E44(&D_8037A174);
        }
        if (temp_v1_3 == 2) {
            func_80105290(&D_8037A174);
        }
        goto block_63;
    }
    if (D_8012578C == 2) {
        func_800FFF78();
        goto block_63;
    }
    if ((D_8012578C == 3) && ((u32) D_auto_801B4AD0 < 0x11U)) {
        if (func_8007AAF4()->unk0 == 7U) {
            D_8012578C = 4;
        } else {
            func_8010698C((Unknown800AB128 **) &D_8037A174);
            func_801054E0(4);
            func_8010555C(0xFF, 0xFF, 0xFF, ~D_auto_801B4AD4 & 0xFF);
            func_8010552C(0x23, 0x20);
            temp_v0_3 = D_auto_801B4AD0 * 8;
            func_80105C68(&D_8037A174, *(&D_auto_80142690 + temp_v0_3), *(&D_auto_8014268C + temp_v0_3), 0xE, 0);
        }
    }
    temp_v1_4 = D_8012578C;
    if (temp_v1_4 == 4) {
        if (D_auto_801B4AE8 != 0) {
            func_800796F0(0xC, 0);
            D_auto_801B4AE8 = 0;
        }
        if (D_auto_801B4AD4 == (D_auto_801B4AC0 * 3)) {
            func_800796F0(0x14, 0);
        }
        temp_s0 = D_auto_801B4AD4 - (D_auto_801B4AC0 * 4);
        temp_s1 = (s32) D_auto_801B4AD4 / (s32) D_auto_801B4AC0;
        var_a1 = 0;
        if (temp_s0 >= 0) {
            var_a1 = temp_s0 * 0x10;
        }
        temp_t7 = D_8037A174;
        D_8037A174 = temp_t7 + 8;
        temp_t7->words.w1 = 0x40;
        D_8037A174 = temp_t7 + 0x10;
        (*(s32 *)((u8 *)(temp_t7) + 0xC)) = 0x30;
        temp_t7->words.w0 = 0xBA000602;
        (*(s32 *)((u8 *)(temp_t7) + 8)) = 0xBA000402;
        if (D_auto_8037A164 != -1) {
            (*(s32 *)((u8 *)(temp_t7) + 0x30)) = 0xBA001301;
            (*(s32 *)((u8 *)(temp_t7) + 0x4C)) = 0xC00;
            (*(s32 *)((u8 *)(temp_t7) + 0x50)) = 0xBA000E02;
            temp_a3 = D_auto_8037A164 * 0x10;
            (*(s32 *)((u8 *)(temp_t7) + 0x10)) = 0xE7000000;
            (*(s32 *)((u8 *)(temp_t7) + 0x14)) = 0;
            (*(s32 *)((u8 *)(temp_t7) + 0x18)) = 0xBA001402;
            (*(s32 *)((u8 *)(temp_t7) + 0x1C)) = 0;
            (*(s32 *)((u8 *)(temp_t7) + 0x20)) = 0xB900031D;
            (*(s32 *)((u8 *)(temp_t7) + 0x24)) = 0x504240;
            (*(s32 *)((u8 *)(temp_t7) + 0x28)) = 0xFCFFFFFF;
            (*(s32 *)((u8 *)(temp_t7) + 0x2C)) = 0xFFFCF279;
            (*(s32 *)((u8 *)(temp_t7) + 0x34)) = 0;
            (*(s32 *)((u8 *)(temp_t7) + 0x38)) = 0xBA001001;
            (*(s32 *)((u8 *)(temp_t7) + 0x3C)) = 0;
            (*(s32 *)((u8 *)(temp_t7) + 0x40)) = 0xBA000C02;
            (*(s32 *)((u8 *)(temp_t7) + 0x44)) = 0;
            (*(s32 *)((u8 *)(temp_t7) + 0x48)) = 0xBA000903;
            (*(s32 *)((u8 *)(temp_t7) + 0x54)) = 0x8000;
            D_8037A174 = temp_t7 + 0x18;
            D_8037A174 = temp_t7 + 0x20;
            D_8037A174 = temp_t7 + 0x28;
            D_8037A174 = temp_t7 + 0x30;
            D_8037A174 = temp_t7 + 0x38;
            D_8037A174 = temp_t7 + 0x40;
            D_8037A174 = temp_t7 + 0x48;
            D_8037A174 = temp_t7 + 0x50;
            D_8037A174 = temp_t7 + 0x58;
            D_8037A174 = temp_t7 + 0x60;
            (*(s32 *)((u8 *)(temp_t7) + 0x58)) = 0xFD100000;
            D_8037A174 = temp_t7 + 0x68;
            (*(s32 *)((u8 *)(temp_t7) + 0x60)) = 0xE8000000;
            (*(s32 **)((u8 *)(temp_t7) + 0x5C)) = &D_auto_80382D80;
            (*(s32 *)((u8 *)(temp_t7) + 0x64)) = 0;
            (*(s32 *)((u8 *)(temp_t7) + 0x6C)) = 0x07000000;
            (*(s32 *)((u8 *)(temp_t7) + 0x70)) = 0xE6000000;
            (*(s32 *)((u8 *)(temp_t7) + 0x68)) = 0xF5000100;
            (*(s32 *)((u8 *)(temp_t7) + 0x74)) = 0;
            (*(s32 *)((u8 *)(temp_t7) + 0x78)) = 0xF0000000;
            (*(s32 *)((u8 *)(temp_t7) + 0x7C)) = 0x073FC000;
            (*(s32 *)((u8 *)(temp_t7) + 0x80)) = 0xE7000000;
            (*(s32 *)((u8 *)(temp_t7) + 0x84)) = 0;
            D_8037A174 = temp_t7 + 0x70;
            D_8037A174 = temp_t7 + 0x78;
            D_8037A174 = temp_t7 + 0x80;
            D_8037A174 = temp_t7 + 0x88;
            func_800F3D40(&D_8037A174, &D_auto_80382D80 + 0x200, 2, 1, *(&D_auto_80141770 + temp_a3), *(&D_auto_80141774 + temp_a3), 0x20, 0x20, (s32) (0x140 - *(&D_auto_80141770 + temp_a3)) / 2, 0x26 - var_a1, *(&D_auto_80141770 + temp_a3), *(&D_auto_80141774 + temp_a3), 0, 0, D_auto_80075034, D_auto_80075034);
        }
        if ((u32) temp_s1 < 3U) {
            if (D_auto_80362110 != temp_s1) {
                func_800796F0(1, 0);
            }
            func_800F4794(temp_s1);
            D_801428D8 += 1;
            if (func_8007C6D8() != 0) {
                func_8010698C((Unknown800AB128 **) &D_8037A174);
                func_801054E0(4);
                func_8010555C(0xFF, 0xFF, 0xFF, 0xFF);
                func_8010552C(0, 0x78);
                func_80105A50(&D_8037A174, D_auto_8037A168, 0, 0x140);
            }
        }
        D_auto_80362110 = temp_s1;
        D_auto_801428DC += 1;
        D_auto_801428E0 += 1;
    }
    if ((temp_v1_4 == 1) && (temp_v0_4 = D_auto_8037FD78 + 1, (((u8) D_auto_8037FD78 < 3U) != 0)) && (D_auto_8037FD78 = temp_v0_4, ((temp_v0_4 & 0xFF) == 3)) && (D_80134E58 > 0)) {
        if (D_80134E58 < 3) {
            var_a0 = &D_auto_B030BFE0;
            var_a2 = (u8 *)&D_auto_B03102D0 - (u8 *)&D_auto_B030BFE0;
            goto block_48;
        }
        if (D_80134E58 < 5) {
            var_a0 = &D_auto_B0312D90;
            var_a2 = (u8 *)&D_auto_B0316C60 - (u8 *)&D_auto_B0312D90;
block_48:
            var_v0 = var_a2 < 0x5001U;
            if (var_v0 != 0) {
                cartDmaRead(var_a0, &D_auto_80382D80, var_a2);
                goto block_50;
            }
        } else {
            goto block_50;
        }
    } else {
block_50:
        if ((((D_8012578C == 1) | (D_8012578C == 5)) != 0) || ((u32) (D_8012578C - 6) < 2U)) {
            switch (D_auto_8037A140) {
            case 1:
                func_800F6934(D_8012578C);
                break;
            case 2:
                func_800F8120(D_8012578C);
                break;
            case 3:
                func_800F9F34(D_8012578C);
                break;
            case 4:
                func_800FC674(D_8012578C);
                break;
            }
        }
block_63:
        temp_v1_5 = D_8037A174;
        D_8037A174 = temp_v1_5 + 8;
        temp_v1_5->words.w0 = 0xB8000000;
        temp_v1_5->words.w1 = 0;
        func_8007EF40((D_auto_801416F4 << 0xF) + &D_auto_80362120);
        temp_v0_5 = D_auto_801416F4 + 1;
        D_auto_801416F4 = temp_v0_5;
        var_v0 = temp_v0_5 < 3U;
        if (var_v0 == 0) {
            D_auto_801416F4 = 0;
        }
    }
    return var_v0;
}
#else
INCLUDE_ASM("span_1000", func_800F5B6C);
#endif
#ifdef NON_MATCHING
#include "shared/bt_menu_render.h"

void func_800F66F0(void) {
    s32 players = D_auto_8037A140;

    if (players < 2 || players > 4) {
        return;
    }
    if (D_8012578C == 4) {
        func_800AB3C4(0, 119, 320, 2, 0, 0, 0, 255);
        if (players == 3) {
            func_800AB3C4(159, 120, 2, 120, 0, 0, 0, 255);
        } else if (players == 4) {
            func_800AB3C4(159, 0, 2, 240, 0, 0, 0, 255);
        }
    } else {
        func_800F4DFC(&D_8037A174, 0, 119, 320, 2, 0, 0, 0, 255);
        if (players == 3) {
            func_800F4DFC(&D_8037A174, 159, 120, 2, 120, 0, 0, 0, 255);
        } else if (players == 4) {
            func_800F4DFC(&D_8037A174, 159, 0, 2, 240, 0, 0, 0, 255);
        }
    }
}
#else
INCLUDE_ASM("span_1000", func_800F66F0);
#endif

INCLUDE_ASM("span_1000", func_800F6934);
INCLUDE_ASM("span_1000", func_800F8120);
INCLUDE_ASM("span_1000", func_800F9F34);
INCLUDE_ASM("span_1000", func_800FC674);
#ifdef NON_MATCHING
void func_800FF73C(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 temp_a0_3;
    s32 temp_f0;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_t3;
    s32 var_t3_2;
    s32 var_t8;
    Gfx *temp_a0;
    Gfx *temp_a0_2;
    Gfx *temp_a0_4;
    Gfx *temp_v0;

    var_t8 = arg0;
    temp_v0 = D_8037A174;
    temp_v0[0].words.w0 = 0xFD500000;
    temp_v0[1].words.w1 = 0x07000200;
    temp_v0[1].words.w0 = 0xF5500000;
    temp_v0[3].words.w1 = 0x070FF400;
    temp_v0[3].words.w0 = 0xF3000000;
    temp_v0[5].words.w1 = 0x200;
    temp_v0[6].words.w0 = 0xF2000000;
    temp_v0[2].words.w0 = 0xE6000000;
    temp_v0[2].words.w1 = 0;
    temp_v0[4].words.w0 = 0xE7000000;
    temp_v0[4].words.w1 = 0;
    temp_v0[5].words.w0 = 0xF5400400;
    temp_v0[6].words.w1 = 0x7C07C;
    temp_v0[7].words.w0 = 0xFA000101;
    temp_v0[7].words.w1 = (s32) (D_auto_8037A170 | 0xC8320000);
    temp_v0[8].words.w0 = 0xFD100000;
    temp_v0[0].words.w1 = (u32) (D_auto_8037AD98 + (u8 *)&D_auto_8037AD98);
    D_8037A174 = temp_v0 + 10;
    temp_v0[9].words.w0 = 0xE8000000;
    temp_v0[8].words.w1 = (u32) (D_auto_8037AD98 + ((u8 *)&D_auto_8037AD98 - 0x20));
    temp_v0[9].words.w1 = 0;
    D_8037A174 = temp_v0 + 11;
    temp_v0[10].words.w1 = 0x07000000;
    D_8037A174 = temp_v0 + 13;
    temp_v0[12].words.w0 = 0xF0000000;
    D_8037A174 = temp_v0 + 16;
    temp_v0[15].words.w1 = 0x8000;
    temp_v0[10].words.w0 = 0xF5000100;
    temp_v0[11].words.w0 = 0xE6000000;
    temp_v0[11].words.w1 = 0;
    temp_v0[12].words.w1 = 0x0703C000;
    temp_v0[13].words.w0 = 0xE7000000;
    temp_v0[13].words.w1 = 0;
    temp_v0[14].words.w0 = 0xFC119623;
    temp_v0[14].words.w1 = 0xFF2FFFFF;
    temp_v0[15].words.w0 = 0xBA000E02;
    D_8037A174 = temp_v0 + 17;
    temp_v0[16].words.w0 = 0xB900031D;
    temp_v0[16].words.w1 = 0x0F0A4000;
    temp_f0 = (s32) (((f32) arg2 / (f32) arg3) * D_8007504C);
    var_t3 = 0;
    if (temp_f0 > 0) {
        do {
            temp_a0 = D_8037A174;
            temp_v1 = var_t8 * 4;
            var_t8 += 5;
            var_t3 += 1;
            D_8037A174 = temp_a0 + 1;
            temp_a0[0].words.w0 = (s32) ((((var_t8 * 4) & 0xFFFU) << 0xC) | ((((arg1 + 8) * 4) & 0xFFF) | 0xE4000000));
            D_8037A174 = temp_a0 + 3;
            temp_a0[0].words.w1 = (s32) (((temp_v1 & 0xFFFU) << 0xC) | ((arg1 * 4) & 0xFFF));
            temp_a0[1].words.w0 = 0xB4000000;
            temp_a0[1].words.w1 = 0;
            temp_a0[2].words.w0 = 0xB3000000;
            temp_a0[2].words.w1 = 0x04000400;
        } while (var_t3 < temp_f0);
    }
    temp_a0_2 = D_8037A174;
    D_8037A174 = temp_a0_2 + 1;
    temp_a0_2[0].words.w0 = 0xFA000101;
    temp_a0_2[0].words.w1 = (s32) (D_auto_8037A170 | 0x20202000);
    temp_a0_3 = 0x10 - temp_f0;
    var_t3_2 = 0;
    if (temp_a0_3 > 0) {
        do {
            temp_a0_4 = D_8037A174;
            temp_v1_2 = var_t8 * 4;
            var_t8 += 5;
            var_t3_2 += 1;
            D_8037A174 = temp_a0_4 + 1;
            temp_a0_4[0].words.w0 = (s32) ((((var_t8 * 4) & 0xFFFU) << 0xC) | ((((arg1 + 8) * 4) & 0xFFF) | 0xE4000000));
            D_8037A174 = temp_a0_4 + 3;
            temp_a0_4[0].words.w1 = (s32) (((temp_v1_2 & 0xFFFU) << 0xC) | ((arg1 * 4) & 0xFFF));
            temp_a0_4[1].words.w0 = 0xB4000000;
            temp_a0_4[1].words.w1 = 0;
            temp_a0_4[2].words.w0 = 0xB3000000;
            temp_a0_4[2].words.w1 = 0x04000400;
        } while (var_t3_2 < temp_a0_3);
    }
}
#else
INCLUDE_ASM("span_1000", func_800FF73C);
#endif

#ifdef NON_MATCHING
void func_800FFB58(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 temp_a0_3;
    s32 temp_f0;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_t3;
    s32 var_t3_2;
    s32 var_t8;
    Gfx *temp_a0;
    Gfx *temp_a0_2;
    Gfx *temp_a0_4;
    Gfx *temp_v0;

    var_t8 = arg0;
    temp_v0 = D_8037A174;
    temp_v0[0].words.w0 = 0xFD500000;
    temp_v0[1].words.w1 = 0x07000200;
    temp_v0[1].words.w0 = 0xF5500000;
    temp_v0[3].words.w1 = 0x070FF400;
    temp_v0[3].words.w0 = 0xF3000000;
    temp_v0[5].words.w1 = 0x200;
    temp_v0[6].words.w0 = 0xF2000000;
    temp_v0[8].words.w0 = 0xFD100000;
    temp_v0[2].words.w0 = 0xE6000000;
    temp_v0[2].words.w1 = 0;
    temp_v0[4].words.w0 = 0xE7000000;
    temp_v0[4].words.w1 = 0;
    temp_v0[5].words.w0 = 0xF5400400;
    temp_v0[6].words.w1 = 0x7C07C;
    temp_v0[7].words.w0 = 0xFA000101;
    temp_v0[7].words.w1 = (s32) (D_auto_8037A170 | 0xC8320000);
    temp_v0[0].words.w1 = (u32) (D_auto_8037AD8C + ((u8 *)&D_auto_8037AD8C + 0xC));
    D_8037A174 = temp_v0 + 10;
    temp_v0[9].words.w0 = 0xE8000000;
    temp_v0[8].words.w1 = (u32) (D_auto_8037AD8C + ((u8 *)&D_auto_8037AD8C - 0x14));
    temp_v0[9].words.w1 = 0;
    D_8037A174 = temp_v0 + 11;
    temp_v0[10].words.w1 = 0x07000000;
    D_8037A174 = temp_v0 + 13;
    temp_v0[12].words.w0 = 0xF0000000;
    D_8037A174 = temp_v0 + 16;
    temp_v0[15].words.w1 = 0x8000;
    temp_v0[10].words.w0 = 0xF5000100;
    temp_v0[11].words.w0 = 0xE6000000;
    temp_v0[11].words.w1 = 0;
    temp_v0[12].words.w1 = 0x0703C000;
    temp_v0[13].words.w0 = 0xE7000000;
    temp_v0[13].words.w1 = 0;
    temp_v0[14].words.w0 = 0xFC119623;
    temp_v0[14].words.w1 = 0xFF2FFFFF;
    temp_v0[15].words.w0 = 0xBA000E02;
    D_8037A174 = temp_v0 + 17;
    temp_v0[16].words.w0 = 0xB900031D;
    temp_v0[16].words.w1 = 0x0F0A4000;
    temp_f0 = (s32) (((f32) arg2 / (f32) arg3) * D_80075050);
    var_t3 = 0;
    if (temp_f0 > 0) {
        do {
            temp_a0 = D_8037A174;
            temp_v1 = var_t8 * 4;
            var_t8 += 5;
            var_t3 += 1;
            D_8037A174 = temp_a0 + 1;
            temp_a0[0].words.w0 = (s32) ((((var_t8 * 4) & 0xFFFU) << 0xC) | ((((arg1 + 5) * 4) & 0xFFF) | 0xE4000000));
            D_8037A174 = temp_a0 + 3;
            temp_a0[0].words.w1 = (s32) (((temp_v1 & 0xFFFU) << 0xC) | ((arg1 * 4) & 0xFFF));
            temp_a0[1].words.w0 = 0xB4000000;
            temp_a0[1].words.w1 = 0;
            temp_a0[2].words.w0 = 0xB3000000;
            temp_a0[2].words.w1 = 0x04000400;
        } while (var_t3 < temp_f0);
    }
    temp_a0_2 = D_8037A174;
    D_8037A174 = temp_a0_2 + 1;
    temp_a0_2[0].words.w0 = 0xFA000101;
    temp_a0_2[0].words.w1 = (s32) (D_auto_8037A170 | 0x20202000);
    temp_a0_3 = 0xA - temp_f0;
    var_t3_2 = 0;
    if (temp_a0_3 > 0) {
        do {
            temp_a0_4 = D_8037A174;
            temp_v1_2 = var_t8 * 4;
            var_t8 += 5;
            var_t3_2 += 1;
            D_8037A174 = temp_a0_4 + 1;
            temp_a0_4[0].words.w0 = (s32) ((((var_t8 * 4) & 0xFFFU) << 0xC) | ((((arg1 + 5) * 4) & 0xFFF) | 0xE4000000));
            D_8037A174 = temp_a0_4 + 3;
            temp_a0_4[0].words.w1 = (s32) (((temp_v1_2 & 0xFFFU) << 0xC) | ((arg1 * 4) & 0xFFF));
            temp_a0_4[1].words.w0 = 0xB4000000;
            temp_a0_4[1].words.w1 = 0;
            temp_a0_4[2].words.w0 = 0xB3000000;
            temp_a0_4[2].words.w1 = 0x04000400;
        } while (var_t3_2 < temp_a0_3);
    }
}
#else
INCLUDE_ASM("span_1000", func_800FFB58);
#endif

#ifdef NON_MATCHING
#include "span_1000/code_800ABFD0.h"

void func_800FFF78(void) {
    s32 sp44;
    s32 sp4C;
    s32 sp54;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_a0_3;
    s32 var_a1;
    s32 var_a1_2;
    s32 var_a1_3;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v1;
    s32 var_s0;
    Gfx *temp_v0;
    Gfx *temp_v0_2;

    sp44 = 0xBA001402;
    sp4C = 0xB900031D;
    temp_v0 = D_8037A174;
    sp54 = 0x504240;
    temp_v0[0].words.w0 = 0xE7000000;
    temp_v0[0].words.w1 = 0;
    temp_v0[1].words.w1 = 0;
    temp_v0[1].words.w0 = 0xBA001402;
    temp_v0[2].words.w0 = 0xB900031D;
    D_8037A174 = temp_v0 + 6;
    temp_v0[3].words.w0 = 0xFCFFFFFF;
    temp_v0[3].words.w1 = 0xFFFCF279;
    temp_v0[4].words.w0 = 0xBA001301;
    temp_v0[4].words.w1 = 0;
    temp_v0[2].words.w1 = 0x504240;
    temp_v0[5].words.w0 = 0xBA001001;
    D_8037A174 = temp_v0 + 8;
    temp_v0[5].words.w1 = 0;
    temp_v0[6].words.w0 = 0xBA000C02;
    temp_v0[6].words.w1 = 0;
    temp_v0[7].words.w0 = 0xBA000903;
    temp_v0[7].words.w1 = 0xC00;
    temp_v0[8].words.w0 = 0xBA000E02;
    temp_v0[8].words.w1 = 0;
    D_8037A174 = temp_v0 + 9;
    func_800F4DFC(&D_8037A174, 0x5D, 0x52, 0x86, 0x4C, 0, 0, 0, 0xAF);
    temp_v0_2 = D_8037A174;
    temp_v0_2[0].words.w0 = 0xE7000000;
    temp_v0_2[0].words.w1 = 0;
    temp_v0_2[1].words.w0 = 0xBA001402;
    temp_v0_2[1].words.w1 = 0;
    temp_v0_2[2].words.w0 = 0xB900031D;
    temp_v0_2[2].words.w1 = 0x504240;
    temp_v0_2[8].words.w1 = 0x8000;
    temp_v0_2[3].words.w0 = 0xFCFFFFFF;
    temp_v0_2[3].words.w1 = 0xFFFCF279;
    temp_v0_2[4].words.w0 = 0xBA001301;
    temp_v0_2[4].words.w1 = 0;
    temp_v0_2[5].words.w0 = 0xBA001001;
    temp_v0_2[5].words.w1 = 0;
    temp_v0_2[6].words.w0 = 0xBA000C02;
    temp_v0_2[6].words.w1 = 0;
    temp_v0_2[7].words.w0 = 0xBA000903;
    temp_v0_2[7].words.w1 = 0xC00;
    temp_v0_2[8].words.w0 = 0xBA000E02;
    temp_v0_2[9].words.w0 = 0xFD100000;
    D_8037A174 = temp_v0_2 + 11;
    temp_v0_2[9].words.w1 = (u32) (D_auto_8037FD8C + ((u8 *)&D_auto_8037FD8C - 0xC));
    temp_v0_2[10].words.w0 = 0xE8000000;
    temp_v0_2[11].words.w1 = 0x07000000;
    temp_v0_2[12].words.w0 = 0xE6000000;
    temp_v0_2[10].words.w1 = 0;
    temp_v0_2[11].words.w0 = 0xF5000100;
    temp_v0_2[12].words.w1 = 0;
    temp_v0_2[13].words.w0 = 0xF0000000;
    temp_v0_2[13].words.w1 = 0x073FC000;
    temp_v0_2[14].words.w0 = 0xE7000000;
    temp_v0_2[14].words.w1 = 0;
    D_8037A174 = temp_v0_2 + 15;
    func_800F3D40(&D_8037A174, D_auto_8037FD8C + ((u8 *)&D_auto_8037FD8C + 0x1F4), 2, 1, 0x86, 0x4C, 0x20, 0x20, 0x5D, 0x52, 0x86, 0x4C, 0, 0, D_80075074, D_80075074);
    func_8010698C(&D_8037A174);
    func_801054E0(2);
    var_a0 = 0x50;
    if (D_801416EC == 1) {
        var_a0 = 0xE6;
        var_a1 = 0xAA;
    } else {
        var_a1 = 0;
    }
    func_8010555C(var_a0, var_a1, 0, 0xFF);
    func_8010552C(0x63, 0x72);
    func_80105A50(&D_8037A174, &D_80075054, 0x5D, 0xE3);
    var_a0_2 = 0x50;
    if (D_801416EC == 2) {
        var_a0_2 = 0xE6;
        var_a1_2 = 0xAA;
    } else {
        var_a1_2 = 0;
    }
    func_8010555C(var_a0_2, var_a1_2, 0, 0xFF);
    func_8010552C(0x63, 0x8A);
    func_80105A50(&D_8037A174, &D_auto_8007505C, 0x5D, 0xE3);
    var_a0_3 = 0x50;
    if (D_801416EC == 0) {
        var_a0_3 = 0xE6;
        var_a1_3 = 0xAA;
    } else {
        var_a1_3 = 0;
    }
    func_8010555C(var_a0_3, var_a1_3, 0, 0xFF);
    func_8010552C(0x63, 0x5A);
    func_80105A50(&D_8037A174, &D_80075068, 0x5D, 0xE3);
    temp_v0_3 = func_80096920(0, 0);
    if (temp_v0_3 & 0x10) {
        switch (D_801416EC) {
        case 1:
            D_auto_80125799 = 1;
            D_auto_80125798 = 1;
            if (D_80134E64 == 0) {
                func_8010D984();
            }
            break;
        case 2:
            D_801B4AE0 = 2;
            D_auto_80125798 = 1;
            break;
        }
        var_s0 = 0;
        temp_v0_4 = playerGetCount();
        if (temp_v0_4 > 0) {
loop_17:
            (*(s8 *)((u8 *)(playerGetRecord(var_s0 & 0xFFFF)) + 0x14)) = 0;
            var_s0 += 1;
            if ((var_s0 & 0xFFFF) < temp_v0_4) {
                goto loop_17;
            }
        }
    } else {
        temp_v1 = D_801416EC + (((temp_v0_3 & 8) != 0) - (temp_v0_3 & 1));
        D_801416EC = temp_v1;
        if (temp_v1 >= 3) {
            D_801416EC = 0;
        }
        if (D_801416EC < 0) {
            D_801416EC = 2;
        }
    }
}
#else
INCLUDE_ASM("span_1000", func_800FFF78);
#endif

#ifdef NON_MATCHING
#include "shared/bt_unit.h"
#include "shared/bt_player.h"
#include "shared/bt_span_1000_code_8007A470.h"

void func_80100550(s32 views) {
    s32 i, j, k, players, x, y;
    PlayerRecord *player;
    CombatUnit *unit;
    EffectContact *contact;
    f32 point[3], screen[3];
    u8 *texture = (u8 *)&D_auto_8037FD80 + D_auto_8037FD90;

    gDPLoadTextureTile(D_8037A174++, texture, G_IM_FMT_IA, G_IM_SIZ_16b, 5, 5,
                       0, 0, 5, 5, 0, G_TX_CLAMP, G_TX_CLAMP, 0, 0, 0, 0);
    gDPSetRenderMode(D_8037A174++, 0x504240, 0);
    gDPSetCombine(D_8037A174++, 0x119623, 0xFF2FFFFF);
    gDPSetTextureLUT(D_8037A174++, G_TT_NONE);
    func_8007AAA0();
    players = playerGetCount();
    for (i = 0; i < views; i++) {
        if (!D_auto_8037A150[i]) {
            continue;
        }
        player = playerGetRecord(i);
        contact = (EffectContact *)player->value0EC;
        if (contact->header.kind || !(contact->unit->flags & 0x80)) {
            continue;
        }
        gSPDisplayList(D_8037A174++, player->value0F4);
        if (func_8007C6D8()) {
            gDPSetPrimColor(D_8037A174++, 1, 1, D_auto_8014160F[0], D_auto_8014160F[1], D_auto_8014160F[2], 255);
        }
        for (j = 0; j < players; j++) {
            if (i == j) {
                continue;
            }
            player = playerGetRecord(j);
            if (!func_8007C6D8()) {
                gDPSetPrimColor(D_8037A174++, 1, 1, player->value1BC, player->value1BD, player->value1BE, 255);
            }
            for (k = 0; k < 5; k++) {
                unit = unitGetRecord(player->unitIds[k]);
                if (unit->visible && !unit->value0C) {
                    point[0] = unit->position[0];
                    point[1] = D_80075078;
                    point[2] = unit->position[2];
                    if (!func_8009453C(point, screen, i)) {
                        x = (s32)screen[0] * 4;
                        y = (s32)screen[1] * 4;
                        gSPTextureRectangle(D_8037A174++, x, y, x + 20, y + 20,
                                            G_TX_RENDERTILE, 0, 0, 1024, 1024);
                    }
                }
            }
        }
    }
    gSPDisplayList(D_8037A174++, D_auto_01000138);
}
#else
INCLUDE_ASM("span_1000", func_80100550);
#endif
INCLUDE_ASM("span_1000", func_801009E8);
#ifdef NON_MATCHING
void func_80101E9C(s32 arg0, u32 arg1, s32 arg2, s32 arg3) {
    s32 var_s3;
    s32 var_s4;
    s32 temp_s0;
    s32 var_a1;
    s32 var_s1;

    var_s3 = 0xF;
    var_s4 = 0x131;
    var_s1 = 0x78;
    switch (arg2) {
    case 1:
        var_s1 = 0xB4;
        if (arg1 == 0) {
            var_s1 = 0x3C;
        }
        break;
    case 2:
        switch (arg1) {
        case 0:
            var_s1 = 0x3C;
            break;
        default:
            if (arg1 == arg2) {
                var_s1 = 0xAA;
block_22:
                var_s3 = 0xA0;
            }
            break;
        case 1:
            var_s1 = 0xAA;
            var_s4 = 0xA0;
            break;
        }
        break;
    case 3:
        var_s1 = 0xAA;
        if (arg1 < 2U) {
            var_s1 = 0x3C;
        }
        if (((arg1 == 0) | (arg1 == 2)) != 0) {
            var_s4 = 0xA0;
        } else {
            goto block_22;
        }
        break;
    }
    func_8010698C(&D_8037A174);
    func_801054E0(4);
    func_8010552C(0, var_s1);
    func_8010555C(0xFF, 0xFF, 0xFF, 0xB4);
    if (arg0 == 0x27) {
        func_80105A50(&D_8037A174, arg3 + 0x220, var_s3, var_s4);
        func_8010552C(0, var_s1 + 0xA);
        var_a1 = arg3 + 0x240;
    } else {
        temp_s0 = arg0 * 4;
        func_80105A50(&D_8037A174, *(&D_auto_80126154 + temp_s0), var_s3, var_s4);
        func_8010552C(0, var_s1 + 0xA);
        var_a1 = *(&D_auto_801261EC + temp_s0);
    }
    func_80105A50(&D_8037A174, var_a1, var_s3, var_s4);
}
#else
INCLUDE_ASM("span_1000", func_80101E9C);
#endif
#ifdef NON_MATCHING
void func_80102050(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 sp44;
    s32 var_f20;
    s32 temp_s5;
    s32 temp_s6;
    s32 var_v0;
    s32 var_v0_2;
    Gfx *temp_t0;
    Gfx *temp_v0;
    Gfx *temp_v0_2;
    Gfx *temp_v0_3;
    Gfx *temp_v0_4;
    Gfx *temp_v0_5;
    Gfx *temp_v0_6;

    if (arg3 != 0) {
        var_v0 = 0x96;
    } else {
        var_v0 = 0x5F;
    }
    func_800F4DFC(&D_8037A174, arg0, arg1, 0x108, var_v0, 0, 0, 0, 0x80);
    func_8010698C(&D_8037A174);
    func_801054E0(2);
    func_8010552C(0, arg1 + 5);
    if (arg2 != 0) {
        func_80105A50(&D_8037A174, &D_800750BC, 0, 0x140);
    }
    func_801054E0(4);
    temp_t0 = D_8037A174;
    D_8037A174 = temp_t0 + 2;
    temp_t0[0].words.w0 = 0xFCFFFFFF;
    temp_t0[0].words.w1 = 0xFFFCF279;
    temp_t0[1].words.w0 = 0xBA000E02;
    temp_t0[1].words.w1 = 0x8000;
    if (arg3 != 0) {
        temp_t0[2].words.w0 = 0xFD100000;
        var_f20 = D_800750CC;
        temp_t0[3].words.w0 = 0xE8000000;
        temp_t0[4].words.w1 = 0x07000000;
        temp_t0[5].words.w0 = 0xE6000000;
        temp_t0[6].words.w0 = 0xF0000000;
        temp_t0[7].words.w0 = 0xE7000000;
        temp_t0[3].words.w1 = 0;
        temp_t0[4].words.w0 = 0xF5000100;
        temp_t0[5].words.w1 = 0;
        temp_t0[6].words.w1 = 0x073FC000;
        temp_t0[7].words.w1 = 0;
        temp_t0[2].words.w1 = (u32) (D_auto_80382D98 + (u8 *)&D_auto_80382D80);
        D_8037A174 = temp_t0 + 8;
        func_800F3D40(&D_8037A174, D_auto_80382D98 + (u8 *)&D_auto_80382F80, 2, 1, 0x108, 4, 0x20, 0x20, arg0, arg1, 0x108, 4, 0, 0, var_f20, var_f20);
        temp_v0 = D_8037A174;
        temp_v0[0].words.w0 = 0xFD100000;
        temp_v0[1].words.w0 = 0xE8000000;
        temp_v0[2].words.w1 = 0x07000000;
        temp_v0[3].words.w0 = 0xE6000000;
        temp_v0[4].words.w0 = 0xF0000000;
        temp_v0[5].words.w0 = 0xE7000000;
        temp_v0[1].words.w1 = 0;
        temp_v0[2].words.w0 = 0xF5000100;
        temp_v0[3].words.w1 = 0;
        temp_v0[4].words.w1 = 0x073FC000;
        temp_v0[5].words.w1 = 0;
        temp_v0[0].words.w1 = (u32) (D_auto_80382D88 + (u8 *)&D_auto_80382D80);
        temp_s6 = arg1 + 4;
        D_8037A174 = temp_v0 + 6;
        func_800F3D40(&D_8037A174, D_auto_80382D88 + (u8 *)&D_auto_80382F80, 2, 1, 4, 0x96, 0x20, 0x20, arg0, temp_s6, 4, 0x96, 0, 0, var_f20, var_f20);
        temp_v0_2 = D_8037A174;
        temp_v0_2[0].words.w0 = 0xFD100000;
        temp_v0_2[1].words.w0 = 0xE8000000;
        temp_v0_2[2].words.w1 = 0x07000000;
        temp_v0_2[3].words.w0 = 0xE6000000;
        temp_v0_2[4].words.w0 = 0xF0000000;
        temp_v0_2[5].words.w0 = 0xE7000000;
        temp_v0_2[1].words.w1 = 0;
        temp_v0_2[2].words.w0 = 0xF5000100;
        temp_v0_2[3].words.w1 = 0;
        temp_v0_2[4].words.w1 = 0x073FC000;
        temp_v0_2[5].words.w1 = 0;
        temp_v0_2[0].words.w1 = (u32) (D_auto_80382D90 + (u8 *)&D_auto_80382D80);
        D_8037A174 = temp_v0_2 + 6;
        func_800F3D40(&D_8037A174, D_auto_80382D90 + (u8 *)&D_auto_80382F80, 2, 1, 4, 0x96, 0x20, 0x20, arg0 + 0x104, temp_s6, 4, 0x96, 0, 0, var_f20, var_f20);
        temp_v0_3 = D_8037A174;
        temp_v0_3[0].words.w0 = 0xFD100000;
        temp_v0_3[1].words.w0 = 0xE8000000;
        temp_v0_3[2].words.w1 = 0x07000000;
        temp_v0_3[3].words.w0 = 0xE6000000;
        temp_v0_3[4].words.w0 = 0xF0000000;
        temp_v0_3[5].words.w0 = 0xE7000000;
        temp_v0_3[1].words.w1 = 0;
        temp_v0_3[2].words.w0 = 0xF5000100;
        temp_v0_3[3].words.w1 = 0;
        temp_v0_3[4].words.w1 = 0x073FC000;
        temp_v0_3[5].words.w1 = 0;
        temp_v0_3[0].words.w1 = (u32) (D_auto_80382D98 + (u8 *)&D_auto_80382D80);
        D_8037A174 = temp_v0_3 + 6;
        var_v0_2 = arg1 + 0x96;
    } else {
        sp44 = 0x073FC000;
        temp_t0[2].words.w0 = 0xFD100000;
        temp_t0[3].words.w0 = 0xE8000000;
        temp_t0[4].words.w1 = 0x07000000;
        temp_t0[5].words.w0 = 0xE6000000;
        temp_t0[3].words.w1 = 0;
        temp_t0[4].words.w0 = 0xF5000100;
        temp_t0[5].words.w1 = 0;
        temp_t0[6].words.w0 = 0xF0000000;
        var_f20 = D_auto_800750D0;
        temp_t0[7].words.w1 = 0;
        temp_t0[6].words.w1 = 0x073FC000;
        temp_t0[7].words.w0 = 0xE7000000;
        temp_t0[2].words.w1 = (u32) (D_auto_80382D98 + (u8 *)&D_auto_80382D80);
        D_8037A174 = temp_t0 + 8;
        func_800F3D40(&D_8037A174, D_auto_80382D98 + (u8 *)&D_auto_80382F80, 2, 1, 0x108, 4, 0x20, 0x20, arg0, arg1, 0x108, 4, 0, 0, var_f20, var_f20);
        temp_v0_4 = D_8037A174;
        temp_v0_4[0].words.w0 = 0xFD100000;
        temp_v0_4[1].words.w0 = 0xE8000000;
        temp_v0_4[2].words.w1 = 0x07000000;
        temp_v0_4[3].words.w0 = 0xE6000000;
        temp_v0_4[1].words.w1 = 0;
        temp_v0_4[2].words.w0 = 0xF5000100;
        temp_v0_4[3].words.w1 = 0;
        temp_v0_4[4].words.w0 = 0xF0000000;
        temp_v0_4[5].words.w1 = 0;
        temp_v0_4[4].words.w1 = 0x073FC000;
        temp_v0_4[5].words.w0 = 0xE7000000;
        temp_v0_4[0].words.w1 = (u32) (D_auto_80382D8C + (u8 *)&D_auto_80382D80);
        temp_s5 = arg1 + 4;
        D_8037A174 = temp_v0_4 + 6;
        func_800F3D40(&D_8037A174, D_auto_80382D8C + (u8 *)&D_auto_80382F80, 2, 1, 4, 0x57, 0x20, 0x20, arg0, temp_s5, 4, 0x57, 0, 0, var_f20, var_f20);
        temp_v0_5 = D_8037A174;
        temp_v0_5[0].words.w0 = 0xFD100000;
        temp_v0_5[1].words.w0 = 0xE8000000;
        temp_v0_5[2].words.w1 = 0x07000000;
        temp_v0_5[3].words.w0 = 0xE6000000;
        temp_v0_5[1].words.w1 = 0;
        temp_v0_5[2].words.w0 = 0xF5000100;
        temp_v0_5[3].words.w1 = 0;
        temp_v0_5[4].words.w0 = 0xF0000000;
        temp_v0_5[5].words.w1 = 0;
        temp_v0_5[4].words.w1 = 0x073FC000;
        temp_v0_5[5].words.w0 = 0xE7000000;
        temp_v0_5[0].words.w1 = (u32) (D_auto_80382D94 + (u8 *)&D_auto_80382D80);
        D_8037A174 = temp_v0_5 + 6;
        func_800F3D40(&D_8037A174, D_auto_80382D94 + (u8 *)&D_auto_80382F80, 2, 1, 4, 0x57, 0x20, 0x20, arg0 + 0x104, temp_s5, 4, 0x57, 0, 0, var_f20, var_f20);
        temp_v0_6 = D_8037A174;
        temp_v0_6[0].words.w0 = 0xFD100000;
        temp_v0_6[1].words.w0 = 0xE8000000;
        temp_v0_6[2].words.w1 = 0x07000000;
        temp_v0_6[3].words.w0 = 0xE6000000;
        temp_v0_6[1].words.w1 = 0;
        temp_v0_6[2].words.w0 = 0xF5000100;
        temp_v0_6[3].words.w1 = 0;
        temp_v0_6[4].words.w0 = 0xF0000000;
        temp_v0_6[4].words.w1 = 0x073FC000;
        temp_v0_6[5].words.w0 = 0xE7000000;
        temp_v0_6[5].words.w1 = 0;
        temp_v0_6[0].words.w1 = (u32) (D_auto_80382D98 + (u8 *)&D_auto_80382D80);
        D_8037A174 = temp_v0_6 + 6;
        var_v0_2 = arg1 + 0x5B;
    }
    func_800F3D40(&D_8037A174, D_auto_80382D98 + (u8 *)&D_auto_80382F80, 2, 1, 0x108, 4, 0x20, 0x20, arg0, var_v0_2, 0x108, 4, 0, 0, var_f20, var_f20);
}
#else
INCLUDE_ASM("span_1000", func_80102050);
#endif

#ifdef NON_MATCHING
void func_80102A30(s32 arg0, s32 arg1) {
    f32 temp_f20;
    s32 temp_fp;
    Gfx *temp_v0;
    Gfx *temp_v0_2;
    Gfx *temp_v0_3;
    Gfx *temp_v0_4;

    func_800F4DFC(&D_8037A174, arg0, arg1, 0x86, 0x64, 0, 0, 0, 0x80);
    func_8010698C(&D_8037A174);
    func_801054E0(4);
    func_8010552C(0, arg1 + 5);
    func_80105A50(&D_8037A174, &D_800750BC, arg0, arg0 + 0x86);
    temp_v0 = D_8037A174;
    temp_f20 = D_800750D4;
    temp_v0[1].words.w0 = 0xBA000E02;
    temp_v0[0].words.w0 = 0xFCFFFFFF;
    temp_v0[0].words.w1 = 0xFFFCF279;
    temp_v0[1].words.w1 = 0x8000;
    temp_v0[2].words.w0 = 0xFD100000;
    temp_v0[3].words.w0 = 0xE8000000;
    temp_v0[4].words.w1 = 0x07000000;
    temp_v0[5].words.w0 = 0xE6000000;
    temp_v0[6].words.w0 = 0xF0000000;
    temp_v0[7].words.w0 = 0xE7000000;
    temp_v0[3].words.w1 = 0;
    temp_v0[4].words.w0 = 0xF5000100;
    temp_v0[5].words.w1 = 0;
    temp_v0[6].words.w1 = 0x073FC000;
    temp_v0[7].words.w1 = 0;
    temp_v0[2].words.w1 = (u32) ((*(s32 *)((u8 *)(&D_auto_80382DAC) + 0)) + (u8 *)&D_auto_80382D80);
    D_8037A174 = temp_v0 + 8;
    func_800F3D40(&D_8037A174, (*(s32 *)((u8 *)(&D_auto_80382DAC) + 0)) + (u8 *)&D_auto_80382F80, 2, 1, 0x86, 4, 0x20, 0x20, arg0, arg1, 0x86, 4, 0, 0, temp_f20, temp_f20);
    temp_v0_2 = D_8037A174;
    temp_v0_2[0].words.w0 = 0xFD100000;
    temp_v0_2[1].words.w0 = 0xE8000000;
    temp_v0_2[2].words.w1 = 0x07000000;
    temp_v0_2[3].words.w0 = 0xE6000000;
    temp_v0_2[4].words.w0 = 0xF0000000;
    temp_v0_2[5].words.w0 = 0xE7000000;
    temp_v0_2[1].words.w1 = 0;
    temp_v0_2[2].words.w0 = 0xF5000100;
    temp_v0_2[3].words.w1 = 0;
    temp_v0_2[4].words.w1 = 0x073FC000;
    temp_v0_2[5].words.w1 = 0;
    temp_v0_2[0].words.w1 = (u32) (D_auto_80382DA4 + (u8 *)&D_auto_80382D80);
    temp_fp = arg1 + 4;
    D_8037A174 = temp_v0_2 + 6;
    func_800F3D40(&D_8037A174, D_auto_80382DA4 + (u8 *)&D_auto_80382F80, 2, 1, 4, 0x5C, 0x20, 0x20, arg0, temp_fp, 4, 0x5C, 0, 0, temp_f20, temp_f20);
    temp_v0_3 = D_8037A174;
    temp_v0_3[0].words.w0 = 0xFD100000;
    temp_v0_3[1].words.w0 = 0xE8000000;
    temp_v0_3[2].words.w1 = 0x07000000;
    temp_v0_3[3].words.w0 = 0xE6000000;
    temp_v0_3[4].words.w0 = 0xF0000000;
    temp_v0_3[5].words.w0 = 0xE7000000;
    temp_v0_3[1].words.w1 = 0;
    temp_v0_3[2].words.w0 = 0xF5000100;
    temp_v0_3[3].words.w1 = 0;
    temp_v0_3[4].words.w1 = 0x073FC000;
    temp_v0_3[5].words.w1 = 0;
    temp_v0_3[0].words.w1 = (u32) ((*(s32 *)((u8 *)(&D_auto_80382DAC) - 4)) + (u8 *)&D_auto_80382D80);
    D_8037A174 = temp_v0_3 + 6;
    func_800F3D40(&D_8037A174, (*(s32 *)((u8 *)(&D_auto_80382DAC) - 4)) + (u8 *)&D_auto_80382F80, 2, 1, 4, 0x5C, 0x20, 0x20, arg0 + 0x82, temp_fp, 4, 0x5C, 0, 0, temp_f20, temp_f20);
    temp_v0_4 = D_8037A174;
    temp_v0_4[0].words.w0 = 0xFD100000;
    temp_v0_4[1].words.w0 = 0xE8000000;
    temp_v0_4[2].words.w1 = 0x07000000;
    temp_v0_4[3].words.w0 = 0xE6000000;
    temp_v0_4[4].words.w0 = 0xF0000000;
    temp_v0_4[5].words.w0 = 0xE7000000;
    temp_v0_4[1].words.w1 = 0;
    temp_v0_4[2].words.w0 = 0xF5000100;
    temp_v0_4[3].words.w1 = 0;
    temp_v0_4[4].words.w1 = 0x073FC000;
    temp_v0_4[5].words.w1 = 0;
    temp_v0_4[0].words.w1 = (u32) ((*(s32 *)((u8 *)(&D_auto_80382DAC) - 0xC)) + (u8 *)&D_auto_80382D80);
    D_8037A174 = temp_v0_4 + 6;
    func_800F3D40(&D_8037A174, (*(s32 *)((u8 *)(&D_auto_80382DAC) - 0xC)) + (u8 *)&D_auto_80382F80, 2, 1, 0x86, 4, 0x20, 0x20, arg0, arg1 + 0x60, 0x86, 4, 0, 0, temp_f20, temp_f20);
}
#else
INCLUDE_ASM("span_1000", func_80102A30);
#endif

#ifdef NON_MATCHING
void func_80102F8C(void) {
    PlayerRecord *temp_s1;

    func_8010555C(0xFF, 0, 0, 0xFF);
    func_80102050(0x1C, 0x2D, 1, 0);
    temp_s1 = playerGetRecord(0);
    func_8010698C(&D_8037A174);
    func_8010555C(0xFF, 0xFF, 0xFF, 0xFF);
    func_801054E0(4);
    func_8010552C(0x28, 0x43);
    func_80105584(&D_8037A174, &D_800750D8);
    func_8010552C(0xB4, 0x43);
    func_801055D4(&D_8037A174, 0, temp_s1->counter);
    func_8010552C(0x28, 0x4F);
    func_80105584(&D_8037A174, &D_800750E0);
    func_8010552C(0xB4, 0x4F);
    func_801055D4(&D_8037A174, 0, temp_s1->value030);
    func_8010552C(0x28, 0x5B);
    func_80105584(&D_8037A174, &D_800750EC);
    func_8010552C(0xB4, 0x5B);
    func_801055D4(&D_8037A174, 0, temp_s1->value02C);
    func_8010552C(0x28, 0x67);
    func_80105584(&D_8037A174, &D_800750FC);
    func_8010552C(0xBE, 0x67);
    func_8010595C((s32)&D_8037A174, 0, D_auto_801B4AAC / 30);
    func_8010552C(0x28, 0x73);
    func_80105584(&D_8037A174, &D_80075104);
    func_8010552C(0xB4, 0x73);
    func_801055D4(&D_8037A174, 0, temp_s1->value210);
    func_8010316C();
}
#else
INCLUDE_ASM("span_1000", func_80102F8C);
#endif

INCLUDE_ASM("span_1000", func_8010316C);
#ifdef NON_MATCHING
void func_80103E50(void) {
    s32 sp44;
    f32 temp_f20;
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_s0_3;
    s32 temp_s0_4;
    s32 temp_s0_5;
    s32 temp_s1;
    s32 temp_s1_2;
    s32 var_s0;
    s32 var_s5;
    u8 temp_a0;
    u8 temp_a1;
    u8 temp_a2;
    PlayerRecord *temp_s2;
    void *temp_v0;
    void *temp_v0_2;
    Gfx *temp_v1;
    Gfx *temp_v1_2;

    temp_v0 = playerGetRecord(0);
    temp_a0 = (*(u8 *)((u8 *)(temp_v0) + 0x1BC));
    temp_a1 = (*(u8 *)((u8 *)(temp_v0) + 0x1BD));
    temp_a2 = (*(u8 *)((u8 *)(temp_v0) + 0x1BE));
    var_s5 = 0;
    sp44 = 0xF5000100;
    func_8010555C(temp_a0, temp_a1, temp_a2, 0xFF);
    func_80102050(0x1C, 0x14, 1, 0);
    temp_v0_2 = playerGetRecord(1);
    temp_f20 = D_80075170;
    func_8010555C((*(u8 *)((u8 *)(temp_v0_2) + 0x1BC)), (*(u8 *)((u8 *)(temp_v0_2) + 0x1BD)), (*(u8 *)((u8 *)(temp_v0_2) + 0x1BE)), 0xFF);
    func_80102050(0x1C, 0x80, 1, 0);
    var_s0 = 0 & 0xFFFF;
    do {
        temp_s2 = playerGetRecord(var_s0);
        func_8010698C(&D_8037A174);
        func_8010555C(0xFFU, 0xFFU, 0xFFU, 0xFF);
        func_801054E0(4);
        temp_s1 = var_s0 * 0x6C;
        temp_s0 = temp_s1 + 0x32;
        func_8010552C(0x28, temp_s0);
        func_80105584(&D_8037A174, &D_800750D8);
        func_8010552C(0xC8, temp_s0);
        func_801055D4(&D_8037A174, 0, temp_s2->counter);
        temp_s0_2 = temp_s1 + 0x3C;
        func_8010552C(0x28, temp_s0_2);
        func_80105584(&D_8037A174, &D_800750E0);
        func_8010552C(0xC8, temp_s0_2);
        func_801055D4(&D_8037A174, 0, temp_s2->value030);
        temp_s0_3 = temp_s1 + 0x46;
        func_8010552C(0x28, temp_s0_3);
        func_80105584(&D_8037A174, &D_800750EC);
        func_8010552C(0xC8, temp_s0_3);
        func_801055D4(&D_8037A174, 0, temp_s2->value02C);
        temp_s0_4 = temp_s1 + 0x50;
        func_8010552C(0x28, temp_s0_4);
        func_80105584(&D_8037A174, &D_800750FC);
        func_8010552C(0xD2, temp_s0_4);
        func_8010595C((s32)&D_8037A174, 0, D_auto_801B4AAC / 30);
        temp_s0_5 = temp_s1 + 0x60;
        func_8010552C(0x72, temp_s0_5);
        func_80105584(&D_8037A174, &D_8007510C);
        func_8010552C(0xBC, temp_s0_5);
        func_80105584(&D_8037A174, &D_80075114);
        temp_v1 = D_8037A174;
        temp_v1[1].words.w0 = 0xBA000E02;
        temp_v1[0].words.w0 = 0xFCFFFFFF;
        temp_v1[0].words.w1 = 0xFFFCF279;
        temp_v1[1].words.w1 = 0x8000;
        temp_v1[2].words.w0 = 0xFD100000;
        temp_v1[3].words.w0 = 0xE8000000;
        temp_v1[3].words.w1 = 0;
        temp_s1_2 = temp_s1 + 0x5F;
        temp_v1[5].words.w1 = 0;
        temp_v1[6].words.w1 = 0x073FC000;
        temp_v1[7].words.w1 = 0;
        temp_v1[4].words.w0 = sp44;
        temp_v1[4].words.w1 = 0x07000000;
        temp_v1[5].words.w0 = 0xE6000000;
        temp_v1[6].words.w0 = 0xF0000000;
        temp_v1[7].words.w0 = 0xE7000000;
        temp_v1[2].words.w1 = (u32) ((*(s32 *)((u8 *)(&D_auto_8037FD88) + 0)) + (u8 *)&D_auto_8037FD80);
        D_8037A174 = temp_v1 + 8;
        func_800F3D40(&D_8037A174, (*(s32 *)((u8 *)(&D_auto_8037FD88) + 0)) + (u8 *)&D_auto_8037FF80, 2, 1, 9, 9, 0x20, 0x20, 0x66, temp_s1_2, 9, 9, 0, 0, temp_f20, temp_f20);
        temp_v1_2 = D_8037A174;
        temp_v1_2[0].words.w0 = 0xFD100000;
        var_s5 += 1;
        temp_v1_2[1].words.w0 = 0xE8000000;
        temp_v1_2[1].words.w1 = 0;
        temp_v1_2[3].words.w1 = 0;
        temp_v1_2[4].words.w1 = 0x073FC000;
        temp_v1_2[5].words.w1 = 0;
        temp_v1_2[2].words.w0 = sp44;
        temp_v1_2[2].words.w1 = 0x07000000;
        temp_v1_2[3].words.w0 = 0xE6000000;
        temp_v1_2[4].words.w0 = 0xF0000000;
        temp_v1_2[5].words.w0 = 0xE7000000;
        temp_v1_2[0].words.w1 = (u32) ((*(s32 *)((u8 *)(&D_auto_8037FD88) - 4)) + (u8 *)&D_auto_8037FD80);
        D_8037A174 = temp_v1_2 + 6;
        func_800F3D40(&D_8037A174, (*(s32 *)((u8 *)(&D_auto_8037FD88) - 4)) + (u8 *)&D_auto_8037FF80, 2, 1, 9, 9, 0x20, 0x20, 0xB0, temp_s1_2, 9, 9, 0, 0, temp_f20, temp_f20);
        var_s0 = var_s5 & 0xFFFF;
    } while ((u32) (var_s5 & 0xFFFF) < 2U);
}
#else
INCLUDE_ASM("span_1000", func_80103E50);
#endif

#ifdef NON_MATCHING
void func_8010435C(void) {
    s32 sp44;
    s32 sp4C;
    s32 sp54;
    s32 sp5C;
    f32 temp_f20;
    s32 *temp_s0_2;
    s32 *temp_s1;
    s32 temp_a0;
    s32 temp_a1;
    s32 temp_s0;
    s32 var_a0;
    s32 var_s5;
    PlayerRecord *temp_s2;
    PlayerRecord *temp_s2_2;
    void *temp_s7;
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v0_3;
    Gfx *temp_v0_4;
    Gfx *temp_v0_5;
    Gfx *temp_v1;
    Gfx *temp_v1_2;

    temp_v0 = playerGetRecord(0);
    func_8010555C((*(u8 *)((u8 *)(temp_v0) + 0x1BC)), (*(u8 *)((u8 *)(temp_v0) + 0x1BD)), (*(u8 *)((u8 *)(temp_v0) + 0x1BE)), 0xFF);
    func_80102050(0x1C, 0x14, 1, 0);
    temp_v0_2 = playerGetRecord(1);
    func_8010555C((*(u8 *)((u8 *)(temp_v0_2) + 0x1BC)), (*(u8 *)((u8 *)(temp_v0_2) + 0x1BD)), (*(u8 *)((u8 *)(temp_v0_2) + 0x1BE)), 0xFF);
    func_80102A30(0x17, 0x7B);
    temp_v0_3 = playerGetRecord(2);
    func_8010555C((*(u8 *)((u8 *)(temp_v0_3) + 0x1BC)), (*(u8 *)((u8 *)(temp_v0_3) + 0x1BD)), (*(u8 *)((u8 *)(temp_v0_3) + 0x1BE)), 0xFF);
    func_80102A30(0xA3, 0x7B);
    func_8010555C(0xFFU, 0xFFU, 0xFFU, 0xFF);
    func_801054E0(4);
    temp_s2 = playerGetRecord(0);
    func_8010698C(&D_8037A174);
    func_8010555C(0xFFU, 0xFFU, 0xFFU, 0xFF);
    func_801054E0(4);
    func_8010552C(0x28, 0x32);
    func_80105584(&D_8037A174, &D_800750D8);
    func_8010552C(0xC8, 0x32);
    func_801055D4(&D_8037A174, 0, temp_s2->counter);
    func_8010552C(0x28, 0x3C);
    func_80105584(&D_8037A174, &D_800750E0);
    func_8010552C(0xC8, 0x3C);
    func_801055D4(&D_8037A174, 0, temp_s2->value030);
    func_8010552C(0x28, 0x46);
    func_80105584(&D_8037A174, &D_800750EC);
    func_8010552C(0xC8, 0x46);
    func_801055D4(&D_8037A174, 0, temp_s2->value02C);
    func_8010552C(0x28, 0x50);
    func_80105584(&D_8037A174, &D_800750FC);
    func_8010552C(0xD2, 0x50);
    sp44 = 0xF5000100;
    sp4C = 0x073FC000;
    func_8010595C((s32)&D_8037A174, 0, D_auto_801B4AAC / 30);
    func_8010552C(0x72, 0x60);
    func_80105584(&D_8037A174, &D_8007510C);
    func_8010552C(0xBC, 0x60);
    func_80105584(&D_8037A174, &D_80075114);
    temp_v0_4 = D_8037A174;
    temp_f20 = D_80075174;
    temp_v0_4[1].words.w0 = 0xBA000E02;
    temp_v0_4[0].words.w0 = 0xFCFFFFFF;
    temp_v0_4[0].words.w1 = 0xFFFCF279;
    temp_v0_4[1].words.w1 = 0x8000;
    temp_v0_4[2].words.w0 = 0xFD100000;
    temp_v0_4[3].words.w0 = 0xE8000000;
    temp_v0_4[3].words.w1 = 0;
    temp_v0_4[4].words.w1 = 0x07000000;
    temp_v0_4[5].words.w0 = 0xE6000000;
    temp_v0_4[5].words.w1 = 0;
    temp_v0_4[6].words.w0 = 0xF0000000;
    temp_v0_4[4].words.w0 = 0xF5000100;
    temp_v0_4[7].words.w0 = 0xE7000000;
    temp_v0_4[7].words.w1 = 0;
    temp_v0_4[6].words.w1 = 0x073FC000;
    temp_v0_4[2].words.w1 = (u32) ((*(s32 *)((u8 *)(&D_auto_8037FD88) + 0)) + (u8 *)&D_auto_8037FD80);
    D_8037A174 = temp_v0_4 + 8;
    temp_s7 = &D_auto_8037FD88 + 0x1F8;
    func_800F3D40(&D_8037A174, (*(s32 *)((u8 *)(&D_auto_8037FD88) + 0)) + temp_s7, 2, 1, 9, 9, 0x20, 0x20, 0x66, 0x5F, 9, 9, 0, 0, temp_f20, temp_f20);
    temp_v0_5 = D_8037A174;
    temp_v0_5[0].words.w0 = 0xFD100000;
    temp_v0_5[1].words.w0 = 0xE8000000;
    temp_v0_5[1].words.w1 = 0;
    temp_v0_5[2].words.w0 = 0xF5000100;
    temp_v0_5[2].words.w1 = 0x07000000;
    temp_v0_5[3].words.w0 = 0xE6000000;
    temp_v0_5[3].words.w1 = 0;
    temp_v0_5[4].words.w0 = 0xF0000000;
    temp_v0_5[4].words.w1 = 0x073FC000;
    temp_v0_5[5].words.w0 = 0xE7000000;
    temp_v0_5[5].words.w1 = 0;
    temp_v0_5[0].words.w1 = (u32) (D_auto_8037FD84 + (u8 *)&D_auto_8037FD80);
    D_8037A174 = temp_v0_5 + 6;
    func_800F3D40(&D_8037A174, D_auto_8037FD84 + temp_s7, 2, 1, 9, 9, 0x20, 0x20, 0xB0, 0x5F, 9, 9, 0, 0, temp_f20, temp_f20);
    var_s5 = 2;
    if ((D_auto_8037A140 + 1) > 2) {
        sp54 = 0xF5000100;
        sp5C = 0x073FC000;
        var_a0 = 1;
        do {
            temp_s2_2 = playerGetRecord(var_a0 & 0xFF);
            func_8010698C(&D_8037A174);
            temp_s0 = (var_s5 & 0xFFFF) * 4;
            temp_s1 = temp_s0 + (u8 *)&D_801428E4;
            temp_a0 = *temp_s1;
            temp_s0_2 = temp_s0 + (u8 *)&D_auto_801428F4;
            temp_a1 = *temp_s0_2;
            var_s5 += 1;
            func_8010552C(temp_a0, temp_a1);
            func_80105584(&D_8037A174, &D_800750D8);
            func_8010552C(*temp_s1 + 0x64, *temp_s0_2);
            func_801055D4(&D_8037A174, 0, temp_s2_2->counter);
            func_8010552C(*temp_s1, *temp_s0_2 + 0xA);
            func_80105584(&D_8037A174, &D_800750E0);
            func_8010552C(*temp_s1 + 0x64, *temp_s0_2 + 0xA);
            func_801055D4(&D_8037A174, 0, temp_s2_2->value030);
            func_8010552C(*temp_s1, *temp_s0_2 + 0x14);
            func_80105584(&D_8037A174, &D_800750EC);
            func_8010552C(*temp_s1 + 0x64, *temp_s0_2 + 0x14);
            func_801055D4(&D_8037A174, 0, temp_s2_2->value02C);
            func_8010552C(*temp_s1, *temp_s0_2 + 0x1E);
            func_80105584(&D_8037A174, &D_800750FC);
            func_8010552C(*temp_s1 + 0x6E, *temp_s0_2 + 0x1E);
            func_8010595C((s32)&D_8037A174, 0, D_auto_801B4AAC / 30);
            func_8010552C(*temp_s1 + 0xF, *temp_s0_2 + 0x32);
            func_80105584(&D_8037A174, &D_8007510C);
            func_8010552C(*temp_s1 + 0x55, *temp_s0_2 + 0x32);
            func_80105584(&D_8037A174, &D_80075114);
            temp_v1 = D_8037A174;
            temp_v1[1].words.w0 = 0xBA000E02;
            temp_v1[0].words.w0 = 0xFCFFFFFF;
            temp_v1[0].words.w1 = 0xFFFCF279;
            temp_v1[1].words.w1 = 0x8000;
            temp_v1[2].words.w0 = 0xFD100000;
            temp_v1[3].words.w0 = 0xE8000000;
            temp_v1[3].words.w1 = 0;
            temp_v1[5].words.w1 = 0;
            temp_v1[4].words.w0 = sp54;
            temp_v1[4].words.w1 = 0x07000000;
            temp_v1[5].words.w0 = 0xE6000000;
            temp_v1[6].words.w0 = 0xF0000000;
            temp_v1[7].words.w1 = 0;
            temp_v1[6].words.w1 = sp5C;
            temp_v1[7].words.w0 = 0xE7000000;
            temp_v1[2].words.w1 = (u32) ((*(s32 *)((u8 *)(&D_auto_8037FD88) + 0)) + (u8 *)&D_auto_8037FD80);
            D_8037A174 = temp_v1 + 8;
            func_800F3D40(&D_8037A174, (*(s32 *)((u8 *)(&D_auto_8037FD88) + 0)) + temp_s7, 2, 1, 9, 9, 0x20, 0x20, *temp_s1, *temp_s0_2 + 0x32, 9, 9, 0, 0, temp_f20, temp_f20);
            temp_v1_2 = D_8037A174;
            temp_v1_2[0].words.w0 = 0xFD100000;
            temp_v1_2[1].words.w0 = 0xE8000000;
            temp_v1_2[1].words.w1 = 0;
            temp_v1_2[3].words.w1 = 0;
            temp_v1_2[2].words.w0 = sp54;
            temp_v1_2[2].words.w1 = 0x07000000;
            temp_v1_2[3].words.w0 = 0xE6000000;
            temp_v1_2[4].words.w0 = 0xF0000000;
            temp_v1_2[5].words.w1 = 0;
            temp_v1_2[4].words.w1 = sp5C;
            temp_v1_2[5].words.w0 = 0xE7000000;
            temp_v1_2[0].words.w1 = (u32) ((*(s32 *)((u8 *)(&D_auto_8037FD88) - 4)) + (u8 *)&D_auto_8037FD80);
            D_8037A174 = temp_v1_2 + 6;
            func_800F3D40(&D_8037A174, (*(s32 *)((u8 *)(&D_auto_8037FD88) - 4)) + temp_s7, 2, 1, 9, 9, 0x20, 0x20, *temp_s1 + 0x46, *temp_s0_2 + 0x32, 9, 9, 0, 0, temp_f20, temp_f20);
            var_a0 = var_s5 - 1;
        } while ((var_s5 & 0xFFFF) < (D_auto_8037A140 + 1));
    }
}
#else
INCLUDE_ASM("span_1000", func_8010435C);
#endif

#ifdef NON_MATCHING
void func_80104CD8(void) {
    s32 sp44;
    f32 temp_f20;
    s32 *temp_s0_2;
    s32 *temp_s1;
    s32 temp_s0;
    s32 var_s0;
    s32 var_s5;
    PlayerRecord *temp_s2;
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v0_3;
    void *temp_v0_4;
    Gfx *temp_v1;
    Gfx *temp_v1_2;

    temp_v0 = playerGetRecord(0);
    func_8010555C((*(u8 *)((u8 *)(temp_v0) + 0x1BC)), (*(u8 *)((u8 *)(temp_v0) + 0x1BD)), (*(u8 *)((u8 *)(temp_v0) + 0x1BE)), 0xFF);
    func_80102A30(0x17, 0xF);
    temp_v0_2 = playerGetRecord(1);
    func_8010555C((*(u8 *)((u8 *)(temp_v0_2) + 0x1BC)), (*(u8 *)((u8 *)(temp_v0_2) + 0x1BD)), (*(u8 *)((u8 *)(temp_v0_2) + 0x1BE)), 0xFF);
    func_80102A30(0xA3, 0xF);
    temp_v0_3 = playerGetRecord(2);
    func_8010555C((*(u8 *)((u8 *)(temp_v0_3) + 0x1BC)), (*(u8 *)((u8 *)(temp_v0_3) + 0x1BD)), (*(u8 *)((u8 *)(temp_v0_3) + 0x1BE)), 0xFF);
    func_80102A30(0x17, 0x7B);
    temp_v0_4 = playerGetRecord(3);
    func_8010555C((*(u8 *)((u8 *)(temp_v0_4) + 0x1BC)), (*(u8 *)((u8 *)(temp_v0_4) + 0x1BD)), (*(u8 *)((u8 *)(temp_v0_4) + 0x1BE)), 0xFF);
    func_80102A30(0xA3, 0x7B);
    func_8010555C(0xFFU, 0xFFU, 0xFFU, 0xFF);
    func_801054E0(4);
    var_s5 = 0;
    if (D_auto_8037A140 > 0) {
        temp_f20 = D_80075178;
        sp44 = 0xF5000100;
        var_s0 = 0 & 0xFFFF;
        do {
            temp_s2 = playerGetRecord(var_s0);
            func_8010698C(&D_8037A174);
            temp_s0 = var_s0 * 4;
            temp_s1 = temp_s0 + (u8 *)&D_801428E4;
            temp_s0_2 = temp_s0 + (u8 *)&D_auto_801428F4;
            var_s5 += 1;
            func_8010552C(*temp_s1, *temp_s0_2);
            func_80105584(&D_8037A174, &D_800750D8);
            func_8010552C(*temp_s1 + 0x64, *temp_s0_2);
            func_801055D4(&D_8037A174, 0, temp_s2->counter);
            func_8010552C(*temp_s1, *temp_s0_2 + 0xA);
            func_80105584(&D_8037A174, &D_800750E0);
            func_8010552C(*temp_s1 + 0x64, *temp_s0_2 + 0xA);
            func_801055D4(&D_8037A174, 0, temp_s2->value030);
            func_8010552C(*temp_s1, *temp_s0_2 + 0x14);
            func_80105584(&D_8037A174, &D_800750EC);
            func_8010552C(*temp_s1 + 0x64, *temp_s0_2 + 0x14);
            func_801055D4(&D_8037A174, 0, temp_s2->value02C);
            func_8010552C(*temp_s1, *temp_s0_2 + 0x1E);
            func_80105584(&D_8037A174, &D_800750FC);
            func_8010552C(*temp_s1 + 0x6E, *temp_s0_2 + 0x1E);
            func_8010595C((s32)&D_8037A174, 0, D_auto_801B4AAC / 30);
            func_8010552C(*temp_s1 + 0xD, *temp_s0_2 + 0x32);
            func_80105584(&D_8037A174, &D_8007510C);
            func_8010552C(*temp_s1 + 0x53, *temp_s0_2 + 0x32);
            func_80105584(&D_8037A174, &D_80075114);
            temp_v1 = D_8037A174;
            temp_v1[1].words.w0 = 0xBA000E02;
            temp_v1[0].words.w0 = 0xFCFFFFFF;
            temp_v1[0].words.w1 = 0xFFFCF279;
            temp_v1[1].words.w1 = 0x8000;
            temp_v1[2].words.w0 = 0xFD100000;
            temp_v1[3].words.w0 = 0xE8000000;
            temp_v1[3].words.w1 = 0;
            temp_v1[5].words.w1 = 0;
            temp_v1[6].words.w1 = 0x073FC000;
            temp_v1[7].words.w1 = 0;
            temp_v1[4].words.w0 = sp44;
            temp_v1[4].words.w1 = 0x07000000;
            temp_v1[5].words.w0 = 0xE6000000;
            temp_v1[6].words.w0 = 0xF0000000;
            temp_v1[7].words.w0 = 0xE7000000;
            temp_v1[2].words.w1 = (u32) ((*(s32 *)((u8 *)(&D_auto_8037FD88) + 0)) + (u8 *)&D_auto_8037FD80);
            D_8037A174 = temp_v1 + 8;
            func_800F3D40(&D_8037A174, (*(s32 *)((u8 *)(&D_auto_8037FD88) + 0)) + (u8 *)&D_auto_8037FF80, 2, 1, 9, 9, 0x20, 0x20, *temp_s1, *temp_s0_2 + 0x32, 9, 9, 0, 0, temp_f20, temp_f20);
            temp_v1_2 = D_8037A174;
            temp_v1_2[0].words.w0 = 0xFD100000;
            temp_v1_2[1].words.w0 = 0xE8000000;
            temp_v1_2[1].words.w1 = 0;
            temp_v1_2[3].words.w1 = 0;
            temp_v1_2[4].words.w1 = 0x073FC000;
            temp_v1_2[5].words.w1 = 0;
            temp_v1_2[2].words.w0 = sp44;
            temp_v1_2[2].words.w1 = 0x07000000;
            temp_v1_2[3].words.w0 = 0xE6000000;
            temp_v1_2[4].words.w0 = 0xF0000000;
            temp_v1_2[5].words.w0 = 0xE7000000;
            temp_v1_2[0].words.w1 = (u32) ((*(s32 *)((u8 *)(&D_auto_8037FD88) - 4)) + (u8 *)&D_auto_8037FD80);
            D_8037A174 = temp_v1_2 + 6;
            func_800F3D40(&D_8037A174, (*(s32 *)((u8 *)(&D_auto_8037FD88) - 4)) + (u8 *)&D_auto_8037FF80, 2, 1, 9, 9, 0x20, 0x20, *temp_s1 + 0x46, *temp_s0_2 + 0x32, 9, 9, 0, 0, temp_f20, temp_f20);
            var_s0 = var_s5 & 0xFFFF;
        } while ((var_s5 & 0xFFFF) < D_auto_8037A140);
    }
}
#else
INCLUDE_ASM("span_1000", func_80104CD8);
#endif
