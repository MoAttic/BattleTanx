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
#ifdef NON_MATCHING
#include "game/mapped_data.h"
#include "game/mapped_calls.h"

struct ScreenshotState;
struct ScreenshotRequest;
void func_8007B9E4(struct ScreenshotState *, struct ScreenshotRequest *);
void func_8007B280(s32, s32, s32, u16);
extern s32 D_auto_80145208[9], D_auto_8014522C[9], D_auto_80145250[9], D_auto_80145274[9];
extern s32 D_auto_80328408, D_auto_8032840C;

s32 func_8007B590(s32 mode) {
    struct StageRequest {
        u8 reserved00[8];
        u8 stage;
        u8 reserved09[3];
        s32 value;
        u8 reserved10[4];
        u16 flags;
    } *stage;
    struct {
        s32 mode, stage, reserved08, selections[4];
        s32 layers[3][4][9];
        s32 players, count, settings[4], frame, values[3], limit;
        u8 reserved1F8[12];
        s32 scale, score;
        u8 reserved20C[8];
        u8 color[3], group;
        u8 reserved218[8];
    } state;
    s32 request[3];
    s32 i, layer, word;
    s32 *source;

    D_8012578C = 10;
    D_auto_801B4AD4 = 1;
    if ((u16)mode != 2 && D_80134E58 == 1 && D_80134E5C == 0) {
        stage = D_80134E78;
        D_80135674 = stage->stage;
        func_800D68D0(1);
        stage = D_80134E78;
        func_8007B280(0, D_80135674, stage->value, stage->flags);
        return 0;
    }

    state.group = 1;
    for (i = 0; i < 4; i++) {
        for (layer = 0; layer < 3; layer++) {
            source = D_auto_80145208;
            if (D_80135674) {
                source = layer == 0 ? D_auto_8014522C : (layer == 1 ? D_auto_80145250 : D_auto_80145274);
            }
            for (word = 0; word < 9; word++) {
                state.layers[layer][i][word] = source[word];
            }
        }
        state.selections[i] = (u16)mode == 2 ? 13 : D_80134020[i];
    }
    state.color[0] = 20;
    state.color[1] = state.color[2] = 51;
    D_80134E68 = 0;
    if ((u16)mode == 2) {
        state.mode = 8;
    } else {
        switch (D_80134E5C) {
        case 2: state.mode = 0; break;
        case 4: D_80134E68 = 1; state.mode = 9; break;
        case 3: state.mode = 9; break;
        default: state.mode = 2; break;
        }
    }
    state.frame = 0;
    state.values[0] = state.values[1] = state.values[2] = 0;
    state.limit = 3;
    state.settings[0] = *D_80328400;
    state.players = D_80134E58;
    state.count = D_801B4AB8 = D_803283C4;
    state.stage = D_80135674;
    state.scale = D_803283C0;
    state.settings[1] = D_80328404;
    state.settings[2] = D_auto_80328408;
    state.settings[3] = D_auto_8032840C;
    if (state.mode != 8 && (state.stage == 9 || state.stage == 17 || state.stage == 5 || state.stage == 13)) {
        state.mode = 7;
        state.selections[0] = 12;
        state.selections[1] = state.selections[2] = state.selections[3] = 13;
        state.count = D_801B4AB8 = 4;
        state.players = 1;
        state.settings[0] = 0;
        state.settings[1] = state.settings[2] = state.settings[3] = 1;
        state.score = 5;
    }
    if (D_80134E68) {
        for (i = 0; i < 4; i++) state.selections[i] = 0;
    }
    *(void **)((u8 *)&D_auto_801B4AB0 + 12) = &state;
    func_8007B9E4((struct ScreenshotState *)&state, (struct ScreenshotRequest *)request);
    if ((u8)D_auto_80125798 == 0) D_801B4AE0 = 2;
    return 0;
}
#else
INCLUDE_ASM("span_1000", func_8007B590);
#endif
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
