#include "include_asm.h"

#include "game/sys_80076000.h"
#include "shared/audio_callbacks.h"
#include "shared/bt_menu_render.h"
#include "shared/bt_span_1000_code_8007A470.h"
#include "shared/bt_span_1000_code_800F29F0.h"
#include "shared/bt_span_1000_code_8010BFDC.h"
#include <ultra64.h>

void func_8007AD2C(void) {
    u64 now;
    u64 delta;
    s32 var_s0;
    u64 cur;
    u64 prev;

    now = osGetTime();
    cur = now * 1000000ULL / D_80145DA0 / 1000000ULL;
    prev = D_801257A8 * 1000000ULL / D_80145DA0 / 1000000ULL;
    if (prev < cur) {
        D_80125788 = D_801257B4;
        D_801257B4 = 0;
        var_s0 = 0x14;
        if (func_8007C6D8() != 0) {
            var_s0 = 0x1A;
        }
        if (var_s0 < D_80125788) {
            func_800862E8();
        } else {
            func_800862B4();
        }
    } else {
        D_801257B4 += 1;
        func_800F38F4();
    }
    if (D_8012578C != 2) {
        delta = now - D_801257A8;
        D_801257A0 += delta;
        D_801257B0 = ((f32) (delta * 1000000ULL / D_80145DA0) * 30.0f) / 1000000.0f;
    }
    D_801257A8 = now;
    D_801B4AA8 = (u32) ((D_801257A0 - D_801B4AC8) * 1000000ULL / D_80145DA0 * 30ULL / 1000000ULL);
}

              /* size 0x0 */


s32 func_8007B1DC(void) {
    return D_801B4AA8;
}

s32 func_8007B1EC(f32 arg0) {
    return (s32) (arg0 * D_800710FC);
}

INCLUDE_RODATA("span_1000", D_800710FC);
INCLUDE_RODATA("span_1000", D_80071100);
INCLUDE_DATA("span_1000", D_80071104);
#include "game/sys_80076000.h"

f32 func_8007B208(s32 *r, s32 value) {
    s32 len = r[1] - r[0];
    value -= r[0];
    if (value >= len) return D_80071100;
    if (len <= 0) return D_80071100;
    if (value < 0) return 0.0f;
    return (f32)value / (f32)len;
}

u64 func_8007B268(void) {
    return D_801257A0;
}

INCLUDE_ASM("span_1000", func_8007B280);
INCLUDE_ASM("span_1000", func_8007B590);
#ifdef NON_MATCHING
#include "shared/bt_player.h"
#include "game/mapped_data.h"

typedef struct ScreenshotLayer {
    s32 x, y;
    u8 reserved08[12];
    u8 width, height;
    u8 reserved16[14];
} ScreenshotLayer;

typedef struct ScreenshotState {
    s32 mode;
    u8 reserved04[0x20];
    ScreenshotLayer layers[3][4];
    u8 reserved1D4[16];
    s32 frame;
    u8 reserved1E8[32];
    s32 scale;
    s16 score;
    u8 reserved20E[9];
    u8 group;
} ScreenshotState;

typedef struct ScreenshotRequest {
    s32 frame, active;
    s16 score;
} ScreenshotRequest;

void debugHandleScreenshot(ScreenshotState *, ScreenshotRequest *);

void func_8007B9E4(ScreenshotState *state, ScreenshotRequest *request) {
    ScreenshotLayer *layers;
    f32 width[3], height[3], x[3], y[3], scale;
    f64 delta, divisor;
    s32 i, score;

    if (state->mode != 7) {
        debugHandleScreenshot(state, request);
        return;
    }
    scale = state->scale;
    layers = &state->layers[state->group][1];
    D_auto_801B4AE4 = 0;
    for (i = 0; i < 3; i++) {
        width[i] = layers[i].width;
        height[i] = layers[i].height;
        x[i] = layers[i].x;
        y[i] = layers[i].y;
    }
    D_8012578C = 10;
    D_auto_801B4AD4 = 1;
    score = D_auto_801B4AD8 = state->score;
    debugHandleScreenshot(state, request);
    func_80079064();
    D_auto_801B4AE4 += playerGetRecord(0)->kills;
    score += playerGetRecord(0)->kills;
    while (request->active) {
        state->scale += 3;
        delta = (f32)state->scale - scale;
        divisor = delta * D_auto_80071148 / scale + D_auto_80071140;
        for (i = 0; i < 3; i++) {
            layers[i].width = width[i] + delta / scale;
            layers[i].height = height[i] / (delta / scale + D_auto_80071140);
            layers[i].x = x[i] / divisor;
            layers[i].y = y[i] / divisor;
        }
        state->frame = request->frame;
        func_80079064();
        D_8012578C = 10;
        D_auto_801B4AD4 = 1;
        debugHandleScreenshot(state, request);
        func_80079064();
        score += playerGetRecord(0)->kills;
        D_auto_801B4AE4 += playerGetRecord(0)->kills;
    }
    request->score = score;
}
#else
INCLUDE_ASM("span_1000", func_8007B9E4);
#endif
INCLUDE_ASM("span_1000", debugHandleScreenshot);
#include "shared/bt_span_1000_code_8007A470.h"
/* func_8007C298 -- does nothing.
 *
 * Two words: the return and an empty delay slot. The cartridge keeps the entry point, so
 * something calls it; what it was meant to do, if anything, is not in the image.
 */

void func_8007C298(void) {
}

#ifdef NON_MATCHING
#include "game/mapped_calls.h"
#include "game/mapped_data.h"

typedef struct Record8007C2A0A {
    u32 value00;
    u8 reserved04[0x1C8];
    s32 value1CC;
} Record8007C2A0A;

void func_8007C2A0(void *arg0) {
    Record8007C2A0A *arg0Record = arg0;
    s32 var_v0;
    u32 temp_v1;

    temp_v1 = arg0Record->value00;
    if (temp_v1 < 5U) {
        if ((temp_v1 < 3U) && (temp_v1 != 0)) {

        } else {
            goto block_5;
        }
    } else if (temp_v1 == 6) {
block_5:
        func_800A4B2C();
        func_800A66C8();
    }
    var_v0 = 0x12;
    if (arg0Record->value1CC == 1) {
        var_v0 = 0x18;
    }
    D_auto_801B4AC0 = var_v0;
    D_auto_801B4AD4 = D_auto_801B4AC0 * 5;
}
#else
INCLUDE_ASM("span_1000", func_8007C2A0);
#endif

#include "shared/bt_span_1000_code_8007A470.h"
/* func_8007C33C -- returns 11.
 *
 * A bare constant. What the eleven counts is not visible from here, so it is left as the number
 * the cartridge loads.
 */

int func_8007C33C(void) {
    return 11;
}

#ifdef NON_MATCHING
s32 func_8007C344(s32 mode) {
    u8 previous;

    D_auto_801B4BF9 = 0;
    D_auto_801B4BF8 = 1;
    func_80079064();
    func_800AB690();
    while (D_801B4AE0 != 11 && D_801B4AE0 != 13 && D_801B4AE0 != 20) {
        previous = D_801B4AE0;
        switch (previous) {
        case 0: D_801B4AE0 = func_800D11B0(); break;
        case 1: D_801B4AE0 = func_800C5848(); break;
        case 2: D_801B4AE0 = func_800CBDBC(); break;
        case 3: D_801B4AE0 = func_800C7D74(); break;
        case 4: D_801B4AE0 = func_800CA398(); break;
        case 5: D_801B4AE0 = func_800CDFFC(); break;
        case 6: D_801B4AE0 = func_800D6060(); break;
        case 7: D_801B4AE0 = func_800D89F4(); break;
        case 8: D_801B4AE0 = func_800DA9B4(); break;
        case 9: D_801B4AE0 = func_800DC93C(); break;
        case 10: D_801B4AE0 = func_800CEE2C(); break;
        case 12: D_801B4AE0 = 11; break;
        case 14: D_801B4AE0 = func_800AC070(); break;
        case 15: D_801B4AE0 = func_800B850C(); break;
        case 16: D_801B4AE0 = func_800BC214(); break;
        case 17: D_801B4AE0 = func_800BFDB4(); break;
        case 18: D_801B4AE0 = func_800C3534(); break;
        case 19: D_801B4AE0 = func_800C4AE0(); break;
        }
        func_800AB9FC(previous, (u8)D_801B4AE0);
    }
    func_80079064();
    D_auto_801B4BF8 = 0;
    D_auto_801B4AB0[1] = D_80134E58;
    return D_801B4AE0 == 11 ? 1 : (D_801B4AE0 != 20) * 2;
}
#else
INCLUDE_ASM("span_1000", func_8007C344);
#endif
