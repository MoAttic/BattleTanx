#include "game/world_calls.h"
#include "include_asm.h"

#include "game/sys_80076000.h"
#include <ultra64.h>
#include "span_1000/code_800abfd0.h"
#include "shared/bt_gfx.h"
#include "shared/bt_menu_render.h"

u8 inputReadHoldFlagsB(void) {
    s32 temp_v0;

    temp_v0 = menuRepeatUpdate(0, 0);
    if (temp_v0 & 0x40) {
        D_80327D2C = 1;
    }
    D_80327D2D = 0;
    if (temp_v0 & 0x10) {
        D_80327D2D = 1;
    }
    return D_80327D2C;
}

void warningScreenOverlayDraw(Gfx **list) {
    Gfx *gfx = *list;
    u64 now;
    f32 f;
    tableSelectIndex(4);
    now = (osGetTime() * 1000000 / D_80145DA0);
    if (D_80327C35) {
        D_80327C35 = 0;
        D_80327C38 = (osGetTime() * 1000000 / D_80145DA0) + D_80327C54;
        D_80327C40 = (osGetTime() * 1000000 / D_80145DA0) + 2000000;
        D_80327C48 = (osGetTime() * 1000000 / D_80145DA0) + (D_80327C54 - 2000000);
        D_80327C50 = 0;
    }
    if (now < D_80327C38) {
        if (now <= D_80327C40) {
            f = (f32)(D_80327C40 - now) / 2000000.0f;
            f = 1.0f - f;
            D_80327C50 = f * 255.0f;
        }
        if (now >= D_80327C48) {
            f = (f32)(now - D_80327C48) / 2000000.0f;
            f = 1.0f - f;
            D_80327C50 = f * 255.0f;
        }
    }
    if (D_80327C30 == 1) {
        gfxAppendFilledRect(&gfx, 0, 0, 34, 240, 0, 0, 0, 255);
        gfxAppendFilledRect(&gfx, 0, 0, 320, 19, 0, 0, 0, 255);
        gfxAppendFilledRect(&gfx, 0, 134, 320, 134, 0, 0, 0, 255);
        gfxAppendFilledRect(&gfx, 286, 0, 34, 240, 0, 0, 0, 255);
        gfxSetTextRenderState(&gfx);
        textSetPosition(0, 150);
        textSetColor(200, 200, 200, D_80327C50);
        switch (D_80327C34) {
        case 0:
            if (now > D_80327C38) {
                D_80327C35 = 1;
                D_80327C34 = 1;
                D_80327C54 = 5000000;
            }
            textDrawLinesCentered(&gfx, D_801334C0, 5, 12, 0, 320);
            break;
        case 1:
            if (now > D_80327C38) {
                D_80327C35 = 1;
                D_80327C34 = 2;
                D_80327C54 = 5000000;
            }
            textDrawLinesCentered(&gfx, D_80133538, 3, 12, 0, 320);
            break;
        case 2:
            if (now > D_80327C38) {
                D_80327C35 = 1;
                D_80327C34 = 3;
                D_80327C54 = 5000000;
            }
            textDrawLinesCentered(&gfx, D_80133594, 3, 12, 0, 320);
            break;
        case 3:
            if (now > D_80327C38) {
                D_80327C34 = 4;
            }
            textDrawLinesCentered(&gfx, D_801335E8, 2, 12, 0, 320);
            break;
        }
    }
    *list = gfx;
}

INCLUDE_DATA("span_1000", D_800734F4);
s32 soundPlayAtVolumeB(s32 arg0, s16 arg1) {
    s32 temp_v0;

    temp_v0 = soundPlayEffectSlot(arg0, 0);
    soundSetVolume(temp_v0, arg1);
    return temp_v0;
}
