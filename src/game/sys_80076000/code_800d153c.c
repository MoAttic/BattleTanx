#include "include_asm.h"

#include "shared/bt_menu_render.h"
#include "game/sys_80076000.h"

void menuDrawLabel800D153C(void) {
    textSetColor(0xFFU, 0xFFU, 0xFFU, 0xFFU);
    textSetPosition(0x2E, 0x3A);
    textDrawString(&D_8037A174, &D_80073C8C);
}

#include "shared/bt_menu_render.h"
#include "game/sys_80076000.h"

void menuDrawLabel800D158C(void) {
    textSetColor(0xFFU, 0xFFU, 0xFFU, 0xFFU);
    textSetPosition(0x2E, 0x46);
    textDrawString(&D_8037A174, &D_80073C94);
}

#include "shared/bt_menu_render.h"
#include "game/sys_80076000.h"

void menuDrawLabel800D15DC(void) {
    textSetColor(0xFFU, 0xFFU, 0xFFU, 0xFFU);
    textSetPosition(0x2E, 0x52);
    textDrawString(&D_8037A174, &D_80073C9C);
}

#include "shared/bt_menu_render.h"
#include "game/sys_80076000.h"

void menuDrawLabel800D162C(void) {
    textSetColor(0xFFU, 0xFFU, 0xFFU, 0xFFU);
    textSetPosition(0x2E, 0x6A);
    textDrawString(&D_8037A174, &D_80073CA8);
}

#include "shared/bt_menu_render.h"
#include "game/sys_80076000.h"

void menuDrawLabel800D167C(void) {
    textSetColor(0xFFU, 0xFFU, 0xFFU, 0xFFU);
    textSetPosition(0x2E, 0x6A);
    textDrawString(&D_8037A174, &D_80073CBC);
}

#include "shared/bt_menu_render.h"
#include "game/sys_80076000.h"

void menuDrawLabel800D16CC(void) {
    textSetColor(0xFFU, 0xFFU, 0xFFU, 0xFFU);
    textSetPosition(0x2E, 0x6A);
    textDrawString(&D_8037A174, &D_80073CC8);
}

#include "shared/bt_menu_render.h"
#include "game/sys_80076000.h"

void menuDrawLabel800D171C(void) {
    textSetColor(0xFFU, 0xFFU, 0xFFU, 0xFFU);
    textSetPosition(0x2E, 0x6A);
    textDrawString(&D_8037A174, &D_80073CDC);
}

void menuDrawValueWhite6A(s32 value) {
    textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
    textSetPosition(0x10C, 0x6A);
    textDrawNumberDigits(&D_8037A174, value);
}
#include "shared/bt_menu_render.h"
#include "game/sys_80076000.h"

void menuDrawLabel800D17D4(void) {
    textSetColor(0xFFU, 0xFFU, 0xFFU, 0xFFU);
    textSetPosition(0x2E, 0x6A);
    textDrawString(&D_8037A174, &D_80073CEC);
}

#include "shared/bt_menu_render.h"
#include "game/sys_80076000.h"

void menuDrawLabel800D1824(void) {
    textSetColor(0xFFU, 0xFFU, 0xFFU, 0xFFU);
    textSetPosition(0x2E, 0x6A);
    textDrawString(&D_8037A174, &D_80073CF8);
}

#include "shared/bt_menu_render.h"
#include "game/sys_80076000.h"
#include <ultra64.h>
#include "shared/bt_gfx.h"

void menuDrawLabel800D1874(void) {
    textSetColor(0xFFU, 0xFFU, 0xFFU, 0xFFU);
    textSetPosition(0x2E, 0x5E);
    textDrawString(&D_8037A174, &D_80073D08);
}

void menuDrawRowLabel(s32 arg0, void *arg1) {
    textSetColor(0, 0xFF, 0, 0xFF);
    textSetPosition(0x2E, (arg0 * 0xC) + 0x3A);
    textDrawString(&D_8037A174, arg1);
}

void menuDrawValueYellow3A(s32 value) {
    textSetColor(0xFF, 0xFF, 0, 0xFF);
    textSetPosition(0x10C, 0x3A);
    textDrawNumberDigits(&D_8037A174, value);
}

#include "shared/bt_menu_render.h"
#include "game/sys_80076000.h"


void menuDrawValueWhite46(s32 value) {
    textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
    textSetPosition(0x10C, 0x46);
    textDrawNumberDigits(&D_8037A174, value);
}

#include "game/sys_80076000.h"
#include "shared/bt_menu_render.h"
void menuDrawTimeLineA(s32 ticks) {
    char secondsText[8];
    char text[0x10];
    s32 seconds;
    s32 minutes;
    seconds = ticks / 30;
    minutes = seconds / 60;
    formatString(secondsText, D_80073D14, seconds % 60 + 100);
    formatString(text, D_80073D18, minutes, secondsText + 1);
    textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
    textSetPosition(0xEC, 0x52);
    textDrawDigitAware(&D_8037A174, text);
}

void menuDrawTimeLineB(s32 ticks) {
    char secondsText[8];
    char text[0x10];
    s32 seconds;
    s32 minutes;
    seconds = ticks / 30;
    minutes = seconds / 60;
    formatString(secondsText, D_80073D14, seconds % 60 + 100);
    formatString(text, D_80073D18, minutes, secondsText + 1);
    textSetColor(0xFF, 0xFF, 0xFF, 0xFF);
    textSetPosition(0xEC, 0x5E);
    textDrawDigitAware(&D_8037A174, text);
}

#ifdef NON_MATCHING
#include "game/mapped_data.h"

void hudSetupResultsRenderState(s32 arg0) {
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a1;
    s32 temp_v1;
    s32 var_t0;
    Gfx *temp_a2;
    Gfx *temp_v0;

    if (arg0 != 0) {
        temp_v0 = D_8037A174;
        temp_v0[1].words.w0 = 0xBA000E02;
        temp_v0[1].words.w1 = 0x8000;
        temp_v0[3].words.w1 = -1;
        temp_v0[2].words.w1 = 0x504240;
        temp_v0[0].words.w0 = 0xFC119623;
        temp_v0[0].words.w1 = 0xFF2FFFFF;
        temp_v0[2].words.w0 = 0xB900031D;
        temp_v0[3].words.w0 = 0xFA000101;
        temp_v0[4].words.w0 = 0xFD500000;
        D_8037A174 = temp_v0 + 6;
        temp_v0[5].words.w0 = 0xF5500000;
        D_8037A174 = temp_v0 + 8;
        temp_v0[7].words.w0 = 0xF3000000;
        D_8037A174 = temp_v0 + 10;
        temp_v0[9].words.w1 = 0x200;
        temp_v0[5].words.w1 = 0x07000200;
        temp_v0[6].words.w0 = 0xE6000000;
        temp_v0[6].words.w1 = 0;
        temp_v0[7].words.w1 = 0x071FF200;
        temp_v0[8].words.w0 = 0xE7000000;
        temp_v0[8].words.w1 = 0;
        temp_v0[9].words.w0 = 0xF5400800;
        D_8037A174 = temp_v0 + 11;
        temp_v0[4].words.w1 = (u32) (D_8037ADCC + ((u8 *)&D_8037ADCC - 0x34));
        temp_v0[10].words.w0 = 0xF2000000;
        temp_v0[10].words.w1 = 0xFC07C;
        temp_v0[11].words.w0 = 0xFD100000;
        var_t0 = 0;
        D_8037A174 = temp_v0 + 13;
        temp_v0[12].words.w0 = 0xE8000000;
        D_8037A174 = temp_v0 + 14;
        temp_v0[13].words.w1 = 0x07000000;
        D_8037A174 = temp_v0 + 16;
        temp_v0[15].words.w0 = 0xF0000000;
        temp_v0[12].words.w1 = 0;
        temp_v0[13].words.w0 = 0xF5000100;
        temp_v0[14].words.w0 = 0xE6000000;
        temp_v0[14].words.w1 = 0;
        temp_v0[15].words.w1 = 0x0703C000;
        D_8037A174 = temp_v0 + 17;
        temp_v0[16].words.w0 = 0xE7000000;
        temp_v0[16].words.w1 = 0;
        temp_v0[11].words.w1 = (u32) (D_8037ADCC + ((u8 *)&D_8037ADCC - 0x54));
        if (arg0 > 0) {
            do {
                temp_a2 = D_8037A174;
                D_8037A174 = temp_a2 + 3;
                temp_a2[1].words.w0 = 0xB4000000;
                temp_a2[1].words.w1 = 0;
                temp_a2[2].words.w0 = 0xB3000000;
                temp_a2[2].words.w1 = 0x04000400;
                temp_v1 = var_t0 / 3;
                temp_a0 = var_t0 % 3;
                var_t0 += 1;
                temp_a1 = temp_v1 * 2;
                temp_a0_2 = (temp_a0 * 0x4B) + ((temp_v1 * 3) + 0x2E);
                temp_a2[0].words.w0 = (s32) (((((temp_a0_2 + 0x32) * 4) & 0xFFFU) << 0xC) | ((((temp_a1 + 0x89) * 4) & 0xFFF) | 0xE4000000));
                temp_a2[0].words.w1 = (s32) ((((temp_a0_2 * 4) & 0xFFFU) << 0xC) | (((temp_a1 + 0x78) * 4) & 0xFFF));
            } while (var_t0 < arg0);
        }
    }
}
#else
INCLUDE_ASM("span_1000", hudSetupResultsRenderState);
#endif
