#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800E9538.h"
#include "shared/bt_externs.h"
#include "game/frame_lists.h"
#include "shared/bt_span_1000_code_8008011C.h"
#include "shared/bt_span_1000_code_80078E30.h"
#endif
#include "include_asm.h"

#include "shared/audio_callbacks.h"
#include "shared/bt_common_types_d507c48987bb.h"
#include "shared/bt_span_1000_code_8007C700.h"



              /* size 0x0 */

void func_8007E140(void *arg0) {
    D_801257D0 = arg0;
}

#include "game/frame_lists.h"

#ifdef NON_MATCHING
#include <ultra64.h>
#include "game/sys_80076000.h"

u16 *func_8007E150(s16 index) {
    u16 *pixels = NULL;

    if (index != -1) {
        FrameLists *frame = D_801257D0;
        pixels = frame->pixels + index * frame->stride;
    }
    return pixels;
}
#else
INCLUDE_ASM("span_1000", func_8007E150);
#endif

#ifdef NON_MATCHING
s16 frameFindPixelBuffer(u16 *pixels) {
    FrameLists *frame = D_801257D0;
    s16 i;

    if (pixels == NULL) {
        return -1;
    }
    for (i = 0; i < 3; i++) {
        if (frame->pixels + i * frame->stride == pixels) {
            break;
        }
    }
    return i;
}
#else
INCLUDE_ASM("span_1000", frameFindPixelBuffer);
#endif

#ifdef NON_MATCHING
s32 frameFindFreeBuffer(void) {
    FrameLists *frame = D_801257D0;
    s16 i;

    for (i = 0; i < 3; i++) {
        if (i != frame->displayed && i != frame->queued && i != frame->rendering) {
            return i;
        }
    }
    return -1;
}
#else
INCLUDE_ASM("span_1000", frameFindFreeBuffer);
#endif

#ifdef NON_MATCHING
void frameAcquireBuffer(void) {
    FrameLists *frame = D_801257D0;

    while (frame->available != -1 || frameFindFreeBuffer() == -1) {
    }
    frame->available = frameFindFreeBuffer();
}
#else
INCLUDE_ASM("span_1000", frameAcquireBuffer);
#endif

#ifdef NON_MATCHING
void *func_8007E320(s32 *arg0, void *arg1) {
    s16 temp_a0;
    s32 var_v1;
    void *temp_s0;
    void *temp_s2;
    void *temp_s2_2;

    temp_s2_2 = arg1 + 8;
    (*(s32 *)((u8 *)(arg1) + 0)) = 0xE9000000;
    (*(s32 *)((u8 *)(arg1) + 4)) = 0;
    (*(s32 *)((u8 *)(arg1) + 8)) = 0xB8000000;
    (*(s32 *)((u8 *)(temp_s2_2) + 4)) = 0;
    temp_s0 = D_801257D0 + ((*(u16 *)((u8 *)(D_801257D0) + 0xD0)) * 0x48);
    osWritebackDCacheAll();
    (*(s32 *)((u8 *)(temp_s0) + 0x30)) = (s32) *arg0;
    temp_s2 = temp_s2_2 + 8;
    (*(s32 *)((u8 *)(temp_s0) + 0x34)) = (s32) (((s32) (temp_s2 - *arg0) >> 3) * 8);
    temp_a0 = (*(s16 *)((u8 *)(D_801257D0) + 0xC0));
    (*(void **)((u8 *)(D_801257D0) + 0xD4)) = temp_s0;
    if (temp_a0 != -1) {
        var_v1 = (*(s32 *)((u8 *)(D_801257D0) + 0xCC)) + (temp_a0 * (*(s32 *)((u8 *)(D_801257D0) + 0xC8)) * 2);
    } else {
        var_v1 = 0;
    }
    (*(s32 *)((u8 *)((*(void **)((u8 *)(D_801257D0) + 0xD4))) + 0x40)) = var_v1;
    osSendMesg(func_80078F60(), (void *)0x29D, 1);
    return temp_s2;
}
#else
INCLUDE_ASM("span_1000", func_8007E320);
#endif
#include <ultra64.h>
#include "game/sys_80076000.h"
#include "shared/bt_records.h"
#include "shared/bt_externs.h"

u32 func_8007E41C(s32 source, u8 flags, u16 perspNorm) {
    Unknown8007E41C_1 *state = D_801257D0;
    u32 matrix;

    matrix = 0;
    if (state->valueE8 < ((Unknown8007E41C *)(state->valueD0 * sizeof(Unknown8007E41C) + (u8 *)state->valueA0))->value04 + 0xC000) {
        u32 *cmd;
        u32 *normCmd;

        normCmd = state->valueD8;
        state->valueD8 = normCmd + 2;
        normCmd[0] = 0xBC00000E;
        normCmd[1] = perspNorm;
        matrixPackFixed(source, state->valueE8);
        cmd = state->valueD8;
        state->valueD8 = cmd + 2;
        cmd[0] = (flags << 16) | 0x01000040;
        cmd[1] = state->valueE8 - 0x80000000;
        matrix = state->valueE8;
        state->valueE8 = matrix + 0x40;
    }
    return matrix;
}
u32 func_8007E4F4(u32 source, u8 flags, u16 perspNorm)
{
    Unknown8007E41C_1 *state = D_801257D0;
    u32 matrix = 0;

    if (state->valueE8 < ((Unknown8007E41C *)(state->valueD0 * sizeof(Unknown8007E41C) + (u8 *)state->valueA0))->value04 + 0xC000) {
        u32 *cmd;
        u32 *persp;

        persp = state->valueDC;
        state->valueDC = persp + 2;
        persp[0] = 0xBC00000E;
        persp[1] = perspNorm;
        matrixPackFixed(source, state->valueE8);
        cmd = state->valueDC;
        state->valueDC = cmd + 2;
        cmd[0] = (flags << 16) | 0x01000040;
        cmd[1] = state->valueE8 - 0x80000000;
        matrix = state->valueE8;
        state->valueE8 = matrix + 0x40;
    }
    return matrix;
}
#ifdef NON_MATCHING
void func_8007E5CC(void *arg0, s32 arg1) {
    s32 var_a2;
    u32 temp_a1;
    void *temp_s0;
    void *temp_v1;

    temp_s0 = D_801257D0;
    var_a2 = (*(s32 *)((u8 *)(arg0) + 0x40));
    if (var_a2 == 0) {
        temp_a1 = (*(u32 *)((u8 *)(temp_s0) + 0xE8));
        if (temp_a1 < (u32) ((*(s32 *)((u8 *)((temp_s0 + (((*(u16 *)((u8 *)(temp_s0) + 0xD0)) * 0x18) + 0x90))) + 0x14)) + 0xC000)) {
            matrixPackFixed(temp_a1, var_a2);
            var_a2 = (*(s32 *)((u8 *)(temp_s0) + 0xE8));
            (*(s32 *)((u8 *)(arg0) + 0x40)) = var_a2;
            (*(s32 *)((u8 *)(temp_s0) + 0xE8)) = (s32) ((*(s32 *)((u8 *)(temp_s0) + 0xE8)) + 0x40);
            goto block_3;
        }
    } else {
block_3:
        temp_v1 = (*(void **)((u8 *)(temp_s0) + 0xD8));
        (*(void **)((u8 *)(temp_s0) + 0xD8)) = (void *) (temp_v1 + 8);
        (*(s32 *)((u8 *)(temp_v1) + 0)) = (s32) (((arg1 & 0xFF) << 0x10) | 0x01000040);
        (*(s32 *)((u8 *)(temp_v1) + 4)) = (s32) (var_a2 - 0x80000000);
    }
}
#else
INCLUDE_ASM("span_1000", func_8007E5CC);
#endif
void func_8007E694(Unknown8007E694_1 *matrix, u8 params) {
    Unknown8007E694 *ctx = D_801257D0;
    Unknown8007E41C *bank = &ctx->value90[ctx->valueD0];
    u32 addr = matrix->value40;
    u32 *cmd;

    if (addr == 0) {
        if (ctx->valueE8 >= bank->value14 + 0xC000) {
            return;
        }
        matrixPackFixed(matrix, ctx->valueE8);
        addr = ctx->valueE8;
        matrix->value40 = addr;
        ctx->valueE8 += 0x40;
    }
    cmd = ctx->valueDC;
    ctx->valueDC = cmd + 2;
    cmd[0] = (params << 16) | 0x01000040;
    cmd[1] = addr - 0x80000000;
}
void func_8007E75C(Unknown8007E75C_1 *source, u8 flags) {
    Unknown8007E75C *state = D_801257D0;
    Unknown8007E41C *bank = &state->value90[state->valueD0];
    u32 matrix = source->value40;
    u32 *cmd;

    if (matrix == 0) {
        if (state->valueE8 >= bank->value14 + 0xC000) {
            return;
        }
        matrixPackFixed(source, state->valueE8);
        matrix = state->valueE8;
        source->value40 = matrix;
        state->valueE8 += 0x40;
    }
    cmd = state->valueD8;
    state->valueD8 = cmd + 2;
    cmd[0] = (flags << 16) | 0x01000040;
    cmd[1] = matrix - 0x80000000;
}
void func_8007E824(Unknown8007E694_1 *matrix, u8 params) {
    u32 addr = matrix->value40;
    Unknown8007E694 *ctx = D_801257D0;
    Unknown8007E41C *bank = &ctx->value90[ctx->valueD0];
    u32 *cmd;

    if (addr == 0) {
        if (ctx->valueE8 >= bank->value14 + 0xC000) {
            return;
        }
        matrixPackFixed(matrix, ctx->valueE8);
        addr = ctx->valueE8;
        matrix->value40 = addr;
        ctx->valueE8 += 0x40;
    }
    cmd = ctx->valueDC;
    ctx->valueDC = cmd + 2;
    cmd[0] = (params << 16) | 0x01000040;
    cmd[1] = addr - 0x80000000;
}
#ifdef NON_MATCHING
s32 func_8007E8EC(void *view, s32 perspNorm) {
    s32 var_a2;
    s32 var_v0;
    u32 temp_a1;
    void *temp_s0;
    void *temp_v1;
    void *temp_v1_2;

    temp_s0 = D_801257D0;
    var_a2 = (*(s32 *)((u8 *)(view) + 0x40));
    if (var_a2 == 0) {
        temp_a1 = (*(u32 *)((u8 *)(temp_s0) + 0xE8));
        var_v0 = temp_a1 < (u32) ((*(s32 *)((u8 *)((temp_s0 + (((*(u16 *)((u8 *)(temp_s0) + 0xD0)) * 0x18) + 0x90))) + 0x14)) + 0xC000);
        if (var_v0 != 0) {
            matrixPackFixed(temp_a1, var_a2);
            var_a2 = (*(s32 *)((u8 *)(temp_s0) + 0xE8));
            (*(s32 *)((u8 *)(view) + 0x40)) = var_a2;
            (*(s32 *)((u8 *)(temp_s0) + 0xE8)) = (s32) ((*(s32 *)((u8 *)(temp_s0) + 0xE8)) + 0x40);
            goto block_3;
        }
    } else {
block_3:
        temp_v1 = (*(void **)((u8 *)(temp_s0) + 0xD8));
        (*(void **)((u8 *)(temp_s0) + 0xD8)) = (void *) (temp_v1 + 8);
        (*(s32 *)((u8 *)(temp_v1) + 0)) = 0xBC00000E;
        (*(s32 *)((u8 *)(temp_v1) + 4)) = (s32) (perspNorm & 0xFFFF);
        temp_v1_2 = (*(void **)((u8 *)(temp_s0) + 0xD8));
        (*(void **)((u8 *)(temp_s0) + 0xD8)) = (void *) (temp_v1_2 + 8);
        var_v0 = var_a2 - 0x80000000;
        (*(s32 *)((u8 *)(temp_v1_2) + 0)) = 0x01030040;
        (*(s32 *)((u8 *)(temp_v1_2) + 4)) = var_v0;
    }
    return var_v0;
}
#else
INCLUDE_ASM("span_1000", func_8007E8EC);
#endif
void func_8007E9C8(Unknown8007E9C8_1 *proj, u16 perspNorm) {
    Unknown8007E9C8 *state = D_801257D0;
    Unknown8007E41C *bank = &state->value90[state->valueD0];
    u32 matrix = proj->value40;
    u32 *cmd;
    u32 *cmd2;

    if (matrix == 0) {
        if (state->valueE8 >= bank->value14 + 0xC000) {
            return;
        }
        matrixPackFixed(proj, state->valueE8);
        matrix = state->valueE8;
        proj->value40 = matrix;
        state->valueE8 += 0x40;
    }
    cmd = state->valueDC;
    state->valueDC = cmd + 2;
    cmd[0] = 0xBC00000E;
    cmd[1] = perspNorm;
    cmd2 = state->valueDC;
    state->valueDC = cmd2 + 2;
    cmd2[0] = 0x01030040;
    cmd2[1] = matrix - 0x80000000;
}

#ifdef NON_MATCHING
s32 func_8007EAA4(s32 params) {
    FrameLists *frame = D_801257D0;
    Gfx *command = frame->lists[0]++;
    u32 address = frame->slots[frame->index].words[5];

    command->words.w0 = 0x01000040U | ((u32)(u8)params << 16);
    command->words.w1 = address - 0x80000000U;
    return address;
}
#else
INCLUDE_ASM("span_1000", func_8007EAA4);
#endif

#ifdef NON_MATCHING
s32 func_8007EB04(s32 params) {
    FrameLists *frame = D_801257D0;
    Gfx *command = frame->lists[1]++;
    u32 address = frame->slots[frame->index].words[5];

    command->words.w0 = 0x01000040U | ((u32)(u8)params << 16);
    command->words.w1 = address - 0x80000000U;
    return address;
}
#else
INCLUDE_ASM("span_1000", func_8007EB04);
#endif

void func_8007EB64(u32 address, s32 params) {
    FrameLists *frame = D_801257D0;
    Gfx *command = frame->lists[0]++;

    command->words.w0 = 0x01000040U | ((u32)(u8)params << 16);
    command->words.w1 = address - 0x80000000U;
}
void func_8007EBA0(u32 address, s32 params) {
    FrameLists *frame = D_801257D0;
    Gfx *command = frame->lists[0]++;

    command->words.w0 = 0x01000040U | ((u32)(u8)params << 16);
    command->words.w1 = address - 0x80000000U;
}
void func_8007EBDC(u32 matrix, u8 flags, u16 perspNorm)
{
    Unknown8007EBDC *state = D_801257D0;
    u32 *cmd;
    u32 *cmd2;

    cmd = state->valueD8;
    state->valueD8 = cmd + 2;
    cmd[0] = 0xBC00000E;
    cmd[1] = perspNorm;
    cmd2 = state->valueD8;
    state->valueD8 = cmd2 + 2;
    cmd2[0] = (flags << 16) | 0x01000040;
    cmd2[1] = matrix - 0x80000000;
}
u32 func_8007EC38(u32 source, u8 flags) {
    Unknown8007E41C_1 *state = D_801257D0;
    u32 matrix;
    u32 cursor;

    cursor = state->valueE8;
    matrix = 0;
    if (((Unknown8007E41C *)(state->valueD0 * sizeof(Unknown8007E41C) + (u8 *)state->valueA0))->value04 + 0xC000 > cursor) {
        u32 *cmd;

        matrixPackFixed(source, cursor);
        cmd = state->valueD8;
        state->valueD8 = cmd + 2;
        cmd[0] = (flags << 16) | 0x01000040;
        cmd[1] = state->valueE8 - 0x80000000;
        matrix = state->valueE8;
        state->valueE8 = matrix + 0x40;
    }
    return matrix;
}
u32 func_8007ECE8(s32 source, s32 flags)
{
    u32 matrix = 0;
    u32 cursor;
    u32 *command;
    Unknown8007ECE8 *state;

    state = D_801257D0;
    do {
        cursor = state->valueE8;
        if (cursor >= (state->valueD0 + state->value90)->value14 + 0xC000) {
            break;
        }
        matrixPackFixed(source, cursor);
        command = state->valueDC;
        state->valueDC = command + 2;
        command[0] = ((flags & 0xFF) << 16) | 0x01000040;
        command[1] = state->valueE8 - 0x80000000U;
        matrix = state->valueE8;
        state->valueE8 = matrix + 0x40;
    } while (0);
    return matrix;
}
u32 func_8007ED98(s32 source, s32 flags)
{
    u32 matrix = 0;
    u32 cursor;
    u32 *command;
    Unknown8007ECE8 *state;

    state = D_801257D0;
    do {
        cursor = state->valueE8;
        if (cursor >= (state->valueD0 + state->value90)->value14 + 0xC000) {
            break;
        }
        matrixPackFixed(source, cursor);
        command = state->valueD8;
        state->valueD8 = command + 2;
        command[0] = ((flags & 0xFF) << 16) | 0x01000040;
        command[1] = state->valueE8 - 0x80000000U;
        matrix = state->valueE8;
        state->valueE8 = matrix + 0x40;
    } while (0);
    return matrix;
}
u32 func_8007EE48(u32 source, u8 flags) {
    Unknown8007E41C_1 *state = D_801257D0;
    u32 matrix;
    u32 cursor;

    cursor = state->valueE8;
    matrix = 0;
    if (((Unknown8007E41C *)(state->valueD0 * sizeof(Unknown8007E41C) + (u8 *)state->valueA0))->value04 + 0xC000 > cursor) {
        u32 *cmd;

        matrixPackFixed(source, cursor);
        cmd = state->valueDC;
        state->valueDC = cmd + 2;
        cmd[0] = (flags << 16) | 0x01000040;
        cmd[1] = state->valueE8 - 0x80000000;
        matrix = state->valueE8;
        state->valueE8 = matrix + 0x40;
    }
    return matrix;
}
void func_8007EEF8(Gfx *displayList) {
    FrameLists *frame = D_801257D0;
    Gfx *command = frame->lists[0]++;

    command->words.w0 = 0x06000000U;
    command->words.w1 = (u32)displayList;
}
void func_8007EF1C(void *displayList) {
    FrameLists *frame = D_801257D0;
    Gfx *command = frame->lists[1]++;

    command->words.w0 = 0x06000000U;
    command->words.w1 = (u32)displayList;
}
void func_8007EF40(void *displayList) {
    FrameLists *frame = D_801257D0;
    Gfx *command = frame->lists[2]++;

    command->words.w0 = 0x06000000U;
    command->words.w1 = (u32)displayList;
}
#ifdef NON_MATCHING
#include "game/frame_lists.h"

void func_8007EF64(u32 count, const Gfx *commands) {
    FrameLists *frame = D_801257D0;

    while (count--) {
        *frame->lists[0]++ = *commands++;
    }
}
#else
INCLUDE_ASM("span_1000", func_8007EF64);
#endif

#ifdef NON_MATCHING
void frameAppendCommands(s32 count, Gfx *commands) {
    FrameLists *frame = D_801257D0;

    while (count-- != 0) {
        *frame->lists[1]++ = *commands++;
    }
}
#else
INCLUDE_ASM("span_1000", frameAppendCommands);
#endif

FrameSlot *func_8007F00C(void) {
    FrameLists *frame = D_801257D0;

    return &frame->slots[frame->index];
}
#include "shared/audio_callbacks.h"
#include "shared/bt_common_types_d507c48987bb.h"
#include "shared/bt_span_1000_code_8007EBA0.h"



              /* size 0x0 */

void *func_8007F030(void) {
    return D_801257D0 + 0xD8;
}

s32 func_8007F040(void) {
    FrameLists *frame = D_801257D0;
    s32 count = frame->count;

    frame->count = 0;
    frame->index ^= 1;
    return count;
}
#include "shared/audio_callbacks.h"
#include "shared/bt_common_types_d507c48987bb.h"
#include "shared/bt_span_1000_code_8007EBA0.h"

void *frameGetState(void) {
    return D_801257D0 + 0xD8;
}

#ifdef NON_MATCHING
void frameSetBuffer(s32 slot, void *pixels) {
    FrameLists *frame = D_801257D0;

    switch (slot) {
    case 0:
        frame->displayed = frameFindPixelBuffer(pixels);
        break;
    case 1:
        frame->queued = frameFindPixelBuffer(pixels);
        break;
    case 2:
        frame->rendering = frameFindPixelBuffer(pixels);
        break;
    case 3:
        frame->available = frameFindPixelBuffer(pixels);
        break;
    }
}
#else
INCLUDE_ASM("span_1000", frameSetBuffer);
#endif

#ifdef NON_MATCHING
void *frameGetBuffer(s32 slot) {
    FrameLists *frame = D_801257D0;
    s16 index;

    switch (slot) {
    case 0:
        index = frame->displayed;
        break;
    case 1:
        index = frame->queued;
        break;
    case 2:
        index = frame->rendering;
        break;
    case 3:
        index = frame->available;
        break;
    default:
        return NULL;
    }
    if (index == -1) {
        return NULL;
    }
    return frame->pixels + index * frame->stride;
}
#else
INCLUDE_ASM("span_1000", frameGetBuffer);
#endif

INCLUDE_ASM("span_1000", func_8007F29C);
INCLUDE_ASM("span_1000", func_8007F2A0);
#include "shared/bt_span_1000_code_8007EBA0.h"












#include "shared/bt_span_1000_code_8007A470.h"
#include "shared/bt_span_1000_code_8008011C.h"
#include "span_1000/code_8007EBA0.h"


                                /* extern */
                                /* extern */
                                /* extern */
                         /* extern */
                         /* extern */
                         /* extern */
                        /* extern */
                           /* extern */

/* Initialize resources and game objects. */
void func_8007FF68(void) {
    s32 temp_v0;
    s32 temp_v0_4;
    s32 var_s1;
    PlayerRecord *player;
    AttachedCamera *camera;
    temp_v0 = func_8007AAA0();
    var_s1 = 0;
    if (temp_v0 > 0) {
        do {
            player = playerGetRecord(var_s1 & 0xFFFF);
            camera = func_800A424C(player);
            var_s1 += 1;
            camera->view.fixed = 0;
            player->matrix.fixed = 0;
        } while ((var_s1 & 0xFFFF) < temp_v0);
    }
    temp_v0_4 = func_800821C0();
    if (temp_v0_4 != 0) {
        func_8008228C(temp_v0_4);
        if (func_80081A30() & 0xFF) {
            func_80083394(temp_v0_4);
            return;
        }
        func_80083F04(temp_v0_4);
    }
}

#include "shared/bt_common_types_d507c48987bb.h"
#include "shared/bt_span_1000_code_8007EBA0.h"
#include "shared/bt_span_1000_code_800F45C8.h"
#include "shared/bt_gfx.h"
#undef F3DEX_GBI_2

#include "span_1000/code_8007EBA0.h"
#include "game/sys_80076000.h"




s32 func_8008001C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4) {
    u32 next;
    D_801B6C00 = (void *)(D_801B4C00 + (D_801257F5 << 10));
    if (arg4) {
        func_800F4DFC(&D_801B6C00, 0x22, 0x13, 0xFC, 0x72,
                      arg0 & 0xFF, arg1 & 0xFF, arg2 & 0xFF, arg3 & 0xFF);
    } else {
        func_800F4DFC(&D_801B6C00, 0, 0, 0x140, 0xF0,
                      arg0 & 0xFF, arg1 & 0xFF, arg2 & 0xFF, arg3 & 0xFF);
    }
    gSPEndDisplayList(D_801B6C00++);
    func_8007EF40((s32)(D_801B4C00 + (D_801257F5 << 10)));
    next = (D_801257F5 + 1) & 7;
    D_801257F5 = next;
    return next;
}

void func_8008011C(u8 red, u8 green, u8 blue, u8 alpha, s32 viewport)
{
    Gfx *command;

    D_801B6C00 = (Gfx *)(D_801B4C00 + D_801257F5 * 0x400);
    switch (func_8007AAA0()) {
    case 1:
        func_800F4DFC(&D_801B6C00, 0, 0, 320, 240, red, green, blue, alpha);
        break;
    case 2:
        switch (viewport) {
        case 0:
            func_800F4DFC(&D_801B6C00, 0, 0, 320, 119, red, green, blue, alpha);
            break;
        case 1:
            func_800F4DFC(&D_801B6C00, 0, 121, 320, 240, red, green, blue, alpha);
            break;
        }
        break;
    case 3:
        switch (viewport) {
        case 0:
            func_800F4DFC(&D_801B6C00, 0, 0, 320, 119, red, green, blue, alpha);
            break;
        case 1:
            func_800F4DFC(&D_801B6C00, 0, 121, 159, 240, red, green, blue, alpha);
            break;
        case 2:
            func_800F4DFC(&D_801B6C00, 161, 121, 320, 240, red, green, blue, alpha);
            break;
        }
        break;
    case 4:
        switch (viewport) {
        case 0:
            func_800F4DFC(&D_801B6C00, 0, 0, 159, 119, red, green, blue, alpha);
            break;
        case 1:
            func_800F4DFC(&D_801B6C00, 161, 0, 320, 119, red, green, blue, alpha);
            break;
        case 2:
            func_800F4DFC(&D_801B6C00, 0, 121, 159, 240, red, green, blue, alpha);
            break;
        case 3:
            func_800F4DFC(&D_801B6C00, 161, 121, 320, 240, red, green, blue, alpha);
            break;
        }
        break;
    }
    command = D_801B6C00++;
    gSPEndDisplayList(command);
    func_8007EF40(D_801B4C00 + D_801257F5 * 0x400);
    D_801257F5 = (D_801257F5 + 1) & 7;
}

#ifdef NON_MATCHING
void func_800803A4(void) {
    s32 var_a1;
    s32 var_a2;
    s32 var_a3;
    s32 var_s0;
    s32 var_s1;
    s32 var_v0;
    u8 temp_a3;
    void *temp_v1;

    func_8008B48C();
    func_80080EEC();
    func_80081934();
    func_80081788();
    func_800F5B6C();
    var_s1 = 0;
    if (D_801257F3 != 0) {
        D_801B6C00 = (D_801257F5 << 0xA) + D_801B4C00;
        var_a1 = 0x22;
        if (D_801257F4 != 0) {
            var_a2 = 0x13;
            var_a3 = 0xFC;
            var_v0 = 0x72;
        } else {
            var_a1 = 0;
            var_a2 = 0;
            var_a3 = 0x140;
            var_v0 = 0xF0;
        }
        func_800F4DFC(&D_801B6C00, var_a1, var_a2, var_a3, var_v0, (s32) D_801257F0, (s32) D_801257F1, (s32) D_801257F2, (s32) D_801257F3);
        temp_v1 = D_801B6C00;
        D_801B6C00 = temp_v1 + 8;
        (*(s32 *)((u8 *)(temp_v1) + 0)) = 0xB8000000;
        (*(s32 *)((u8 *)(temp_v1) + 4)) = 0;
        func_8007EF40((D_801257F5 << 0xA) + D_801B4C00);
        D_801257F5 = (D_801257F5 + 1) & 7;
        var_s1 = 0;
    }
    var_s0 = 0;
loop_6:
    if (var_s1 < func_8007AAA0()) {
        temp_a3 = D_801257E3[var_s0];
        if (temp_a3 != 0) {
            func_8008011C(D_801257E0[var_s0], D_801257E1[var_s0], D_801257E2[var_s0], temp_a3, var_s1);
        }
        var_s0 += 4;
        var_s1 += 1;
        goto loop_6;
    }
}
#else
INCLUDE_ASM("span_1000", func_800803A4);
#endif
#include "game/sys_80076000.h"
#include "shared/audio_callbacks.h"
#include "shared/bt_span_1000_code_8008011C.h"
#include "span_1000/code_8008011C.h"

void func_8008054C(u8 arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4) {
    D_801257F0 = arg0;
    D_801257F1 = arg1;
    D_801257F2 = arg2;
    D_801257F3 = arg3;
    D_801257F4 = arg4;
}

void func_80080580(s8 arg0, s8 arg1, s8 arg2, s8 arg3, s32 arg4) {
    s32 temp_v0;

    temp_v0 = arg4 * 4;
    D_801257E0[temp_v0] = arg0;
    D_801257E1[temp_v0] = arg1;
    D_801257E2[temp_v0] = arg2;
    D_801257E3[temp_v0] = arg3;
}

unsigned char *func_800805C0(void) {
    return (unsigned char *)D_801B6C20;
}

/*
 * Returns the constant 0x12320.  The value is built with lui plus ori into
 * $v0, which is how a 32-bit integer constant too large for one immediate is
 * loaded, so the return type is int rather than anything narrower.
 */

int func_800805D0(void) {
    return 0x12320;
}

#ifdef NON_MATCHING
void func_800805DC(void) {
    D_801B6C10 = 0;
    D_801B6C14 = 0;
    D_801B6C18 = 0;
    D_801B6C1C = 0;
    bzero(D_801C0840, 0x380);
    bzero(D_801C0840 + 0x2680, 0x80);
    D_80125800 = 0;
    D_80125802 = (D_80125802 + 1) % 3;
}
#else
INCLUDE_ASM("span_1000", func_800805DC);
#endif
#include "shared/bt_gfx.h"
#include "game/sys_80076000.h"
Gfx *func_8008067C(Gfx *src, s32 count, Gfx *next) {
    Gfx *dst;
    if (D_80125800 + count + 1 > 0x400) {
        return next;
    } else {
        s16 used = D_80125800;
        D_80125800 += count + 1;
        dst = &D_801C2F40[D_80125802][used];
        bcopy(src, dst, count * sizeof(Gfx));
        {
            Gfx *g = dst + count;
            gSPBranchList(g, next);
        }
        return dst;
    }
}

#ifdef NON_MATCHING
s32 func_80080728(Gfx *key, Gfx *list, void *view, void *fixed, Gfx *commands,
                  s32 player, s32 layer) {
    FrameSlot *slot = func_8007F00C();
    FrameState *state = func_8007F030();
    ViewMatrix *matrix = view;
    DrawGroup **head;
    DrawGroup *group;
    DrawItem *item;
    u32 bucket;

    if (matrix) {
        if (!matrix->fixed) {
            if ((u32)state->matrices >= slot->words[5] + 0xC000) {
                return -1;
            }
            matrixPackFixed(matrix, state->matrices);
            matrix->fixed = state->matrices++;
        }
        fixed = matrix->fixed;
    }
    bucket = (((u32)key >> 2) * 17) & 31;
    head = &D_801C0840[layer][bucket];
    group = *head;
    while (group && group->displayList != key) {
        group = group->next;
    }
    if (!group) {
        if (D_801B6C14 == 300) {
            return -1;
        }
        group = &D_auto_801BEC20[D_801B6C14++];
        group->next = *head;
        *head = group;
        group->displayList = key;
        group->perPlayer[0] = group->perPlayer[1] = 0;
        group->perPlayer[2] = group->perPlayer[3] = 0;
    }
    if (D_801B6C10 == 2048) {
        return -1;
    }
    item = &D_801B6C20[D_801B6C10++];
    item->next = group->perPlayer[player];
    group->perPlayer[player] = item;
    item->displayList = list;
    item->matrixAddress = (u32)fixed;
    item->commands = commands;
    return 0;
}
#else
INCLUDE_ASM("span_1000", func_80080728);
#endif
#ifdef NON_MATCHING
#include "game/billboard.h"

s32 func_80080910(u32 key, s32 commands, void *position, f32 scaleX, f32 scaleY,
                  u16 angle, s32 player, s32 layer) {
    u32 bucket = ((key >> 2) * 17) & 31;
    BillboardGroup **head = &D_auto_801C2EC0[layer][bucket];
    BillboardGroup *group = *head;
    BillboardItem *item;
    f32 *coords = position;

    while (group && group->key != key) {
        group = group->next;
    }
    if (!group) {
        if (D_801B6C1C == 32) {
            return -1;
        }
        group = &D_auto_801C2BC0[D_801B6C1C++];
        group->next = *head;
        *head = group;
        group->key = key;
        bzero(group->perPlayer, sizeof(group->perPlayer));
    }
    if (D_801B6C18 == 256) {
        return -1;
    }
    item = &D_auto_801C0BC0[D_801B6C18++];
    item->next = group->perPlayer[player];
    group->perPlayer[player] = item;
    item->position[0] = coords[0];
    item->position[1] = coords[1];
    item->position[2] = coords[2];
    item->scaleX = scaleX;
    item->scaleY = scaleY;
    item->angle = angle;
    item->commands = commands;
    return 0;
}
#else
INCLUDE_ASM("span_1000", func_80080910);
#endif

#include "game/sys_80076000.h"
#include "span_1000/code_8007EBA0.h"
#include "span_1000/code_800A27D0.h"
void func_80080AA8(s32 layer, ViewMatrix *views, u16 *perspNorms)
{
    s32 lastPlayer;
    u32 lastMatrix;
    s32 playerCount;
    s32 bucketIndex;
    DrawGroup *group;
    DrawItem *item;
    Gfx *lastCommands;
    s32 player;

    lastPlayer = -1;
    lastMatrix = 0;
    playerCount = func_8007AAA0();
    for (bucketIndex = 0; bucketIndex < 32; bucketIndex++) {
        for (group = D_801C0840[layer][bucketIndex]; group != 0; group = group->next) {
            lastCommands = 0;
            func_8007EEF8(group->displayList);
            for (player = 0; player < playerCount; player++) {
                for (item = group->perPlayer[player]; item != 0; item = item->next) {
                    if (player != lastPlayer) {
                        func_8007EEF8(func_800A42A4(playerGetRecord((u16)player)));
                        lastPlayer = player;
                        func_8007E8EC(&views[player], perspNorms[player]);
                    }
                    if (item->matrixAddress != lastMatrix) {
                        func_8007EB64(item->matrixAddress, 2);
                        lastMatrix = item->matrixAddress;
                    }
                    if (item->commands != lastCommands && item->commands != 0) {
                        func_8007EF64(1, item->commands);
                        lastCommands = item->commands;
                    }
                    func_8007EEF8(item->displayList);
                }
            }
        }
    }
}

#ifdef NON_MATCHING
void func_80080C60(s32 bucket, void *matrices, u16 *indices) {
    FrameSlot *slot = func_8007F00C();
    FrameState *state = func_8007F030();
    AttachedCamera *camera = NULL;
    ViewMatrix *views = matrices;
    EffectMatrix16 scale, model;
    BillboardGroup *group;
    BillboardItem *item;
    PlayerRecord *record;
    Vec3f position;
    s32 count = func_8007AAA0();
    s32 last = -1;
    s32 i, player;

    for (i = 0; i < 32; i++) {
        for (group = D_auto_801C2EC0[bucket][i]; group; group = group->next) {
            func_8007EEF8((Gfx *)group->key);
            for (player = 0; player < count; player++) {
                for (item = group->perPlayer[player]; item; item = item->next) {
                    if (player != last) {
                        record = playerGetRecord(player);
                        camera = func_800A424C(record);
                        func_8007EEF8((Gfx *)func_800A42A4(record));
                        last = player;
                        func_8007E8EC(&views[player], indices[player]);
                    }
                    func_800A7650(scale.m);
                    scale.m[0][0] = item->scaleX;
                    scale.m[1][1] = item->scaleY;
                    if (item->angle) {
                        func_800A82B8(&scale, &model, item->angle);
                    } else {
                        model = scale;
                    }
                    func_800A7D10((f32 (*)[4])&camera->view, (Vec3f *)item->position, &position);
                    func_800A76A0(&model, &position);
                    if ((u32)state->matrices >= slot->words[5] + 0xC000) {
                        return;
                    }
                    matrixPackFixed(&model, state->matrices);
                    func_8007EB64((u32)state->matrices++, 2);
                    func_8007EEF8((Gfx *)item->commands);
                }
            }
        }
    }
}
#else
INCLUDE_ASM("span_1000", func_80080C60);
#endif
INCLUDE_ASM("span_1000", func_80080EEC);
#ifdef NON_MATCHING
s32 func_80081788(void) {
    func_80080AA8(4, D_auto_801C8F40, D_801C9050);
    return 0;
}
#else
INCLUDE_ASM("span_1000", func_80081788);
#endif
#include "game/sys_80076000.h"
#include "shared/bt_player.h"
#include "span_1000/code_8007EBA0.h"
void func_80081934(void)
{
    s32 count = func_8007AAA0();
    u16 i;
    for (i = 0; i < count; i++) {
        PlayerRecord *player = playerGetRecord(i);
        func_800A424C(player);
        memcpy(D_801C9058[i].matrix, player->matrix.matrix, sizeof(player->matrix.matrix));
        D_801C9058[i].fixed = 0;
    }
    func_80080C60(0, D_801C9058, D_801C9050);
}

#include "shared/bt_span_1000_code_8008011C.h"
#include "shared/audio_callbacks.h"
#include "game/sys_80076000.h"

s32 func_80081A30(void) {
    return (s32) D_80125854;
}

              /* size 0x0 */

void func_80081A40(s32 arg0) {
    D_80125854 = (u8) arg0;
}

int func_80081A50(void) {
    D_801C918C = D_801C9190;
    D_801C9188 = 0xF8240;
}

u8 *func_80081A78(s32 size)
{
    u8 *result;
    size = (size + 7) & ~7;
    if (D_801C9188 < size) {
        return 0;
    }
    result = D_801C918C;
    D_801C9188 -= size;
    D_801C918C = result + size;
    return result;
}

#include "shared/bt_span_1000_code_8008011C.h"
#include "shared/audio_callbacks.h"
#include "span_1000/code_8008011C.h"



              /* size 0x0 */


s32 func_80081AC0(void) {
    return D_80125850;
}

INCLUDE_ASM("span_1000", func_80081AD0);
#include "game/sys_80076000.h"
#include "shared/audio_callbacks.h"
#include "shared/bt_span_1000_code_8008011C.h"
#include "shared/bt_span_1000_code_80091A60.h"
#include "span_1000/code_8008011C.h"



                 /* size 0x0 */


Scene *func_800821C0(void) {
    return D_801C9170;
}

s32 func_800821D0(struct PolygonPoint *a, struct PolygonPoint *b, s32 mode)
{
    f32 dy;
    f32 dx;
    switch (mode) {
    case 2:
        dy = a->x - b->x;
        dx = a->y - b->y;
        if (D_800714A0 < dy * dy + dx * dx) {
            return 1;
        }
        return 0;
    case 3:
        dy = a->x - b->x;
        dx = a->y - b->y;
        if (D_800714A4 < dy * dy + dx * dx) {
            return 2;
        }
        if (D_800714A8 < dy * dy + dx * dx) {
            return 1;
        }
        return 0;
    default:
        return 0;
    }
}

#ifdef NON_MATCHING
void func_8008228C(Scene *scene) {
    s32 count = func_8007AAA0();
    s32 i;
    SceneView *view;
    AttachedCamera *camera;
    f32 dx, dy, dz, distance, scale;

    for (i = 0; i < count; i++) {
        camera = func_800A424C(playerGetRecord(i));
        view = &scene->views[i];
        view->x = camera->eye.x;
        view->z = camera->eye.z;
        dx = camera->at.x - camera->eye.x;
        dz = camera->at.z - camera->eye.z;
        distance = sqrtf(dx * dx + dz * dz);
        dy = camera->at.y - camera->eye.y;
        if (distance < (dy < 0.0f ? -dy : dy)) {
            view->disableCulling = 1;
        } else {
            scale = count == 3 && i == 0 ? D_800714AC : D_auto_8012585C;
            func_80094060((ViewCone *)view, camera->eye.x, camera->eye.z,
                          dz / distance, dx / distance, scale, i);
        }
        view->mode = D_auto_800714B0 < camera->eye.y;
    }
}
#else
INCLUDE_ASM("span_1000", func_8008228C);
#endif

#include "game/sys_80076000.h"
s32 func_80082458(SceneModelPart *owner, s32 index) {
    if (index >= 0) {
        return (owner->animation & 0x7FF) + index;
    }
    if (index == -1) {
        return (owner->animation & 0x7FF) + D_801B4AA0 % (owner->animation >> 11);
    }
    return (owner->animation & 0x7FF) + (D_801B4AA0 >> 1) % (owner->animation >> 11);
}

#ifdef NON_MATCHING
void func_800824E4(Scene *level, s32 arg1, void *arg2, void *arg3, s32 arg4, s32 arg5, s32 index) {
    f32 sp20;
    f32 sp24;
    Gfx *commands;
    u32 frame;
    SceneModelPart *temp_a2;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f4;
    f32 temp_f6;
    f32 temp_f6_2;
    s32 var_a0;
    s32 var_condition_bit;
    s32 var_s0;
    u8 temp_a1;
    void *temp_s2;
    void *temp_v1;
    void *var_a0_2;
    void *var_a1;

    if (arg1 != -1) {
        temp_v1 = level->modelRefs + (arg1 * 0xC);
        if (arg2 != NULL) {
            sp24 = (*(f32 *)((u8 *)(arg2) + 0x30));
            sp20 = (*(f32 *)((u8 *)(arg2) + 0x38));
        } else {
            sp24 = (f32) (*(s32 *)((u8 *)(arg3) + 0x18)) / D_800714B4;
            sp20 = (f32) (*(s32 *)((u8 *)(arg3) + 0x1C)) / D_800714B4;
        }
        temp_a1 = (*(u8 *)((u8 *)(temp_v1) + 0));
        if (temp_a1 != 2) {
            if (temp_a1 != 3) {
                var_a0 = 0;
            } else {
                temp_f6 = level->views[index].x - sp24;
                temp_f0 = level->views[index].z - sp20;
                temp_f4 = (temp_f6 * temp_f6) + (temp_f0 * temp_f0);
                if (D_auto_800714BC < temp_f4) {
                    var_a0 = 2;
                } else {
                    var_condition_bit = D_auto_800714C0 < temp_f4;
                    goto block_11;
                }
            }
        } else {
            temp_f6_2 = level->views[index].x - sp24;
            temp_f0_2 = level->views[index].z - sp20;
            var_condition_bit = D_auto_800714B8 < ((temp_f6_2 * temp_f6_2) + (temp_f0_2 * temp_f0_2));
block_11:
            var_a0 = 0;
            if (var_condition_bit) {
                var_a0 = 1;
            }
        }
        temp_s2 = level->modelGroups + (((*(u16 *)((u8 *)(temp_v1) + 2)) + var_a0) * 4);
        var_s0 = 0;
        if ((s32) (*(u8 *)((u8 *)(temp_s2) + 0)) > 0) {
            do {
                temp_a2 = &level->modelParts[(*(u16 *)((u8 *)(temp_s2) + 2)) + var_s0];
                var_a0_2 = level->frames + (temp_a2->frame * 8);
                var_a1 = level->parts + (temp_a2->part * 8);
                commands = 0;
                if (temp_a2->animation != 0) {
                    frame = arg5;
                    if (arg5 < 0) {
                        frame = D_801B4AA0;
                        if (arg5 != -1) {
                            frame >>= 1;
                        }
                        frame %= (u32)temp_a2->animation >> 11;
                    }
                    commands = (Gfx *)var_a0_2 + (temp_a2->animation & 0x7FF) + frame;
                }
                func_80080728(var_a0_2, var_a1, arg2, arg3, commands, index,
                              arg4);
                var_s0 += 1;
            } while (var_s0 < (s32) (*(u8 *)((u8 *)(temp_s2) + 0)));
        }
    }
}
#else
INCLUDE_ASM("span_1000", func_800824E4);
#endif
#ifdef NON_MATCHING
void func_800827AC(Scene *arg0, s32 arg1, void *arg2, void *arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    f32 sp20;
    f32 sp24;
    Gfx *commands;
    u32 frame;
    SceneModelPart *temp_a2;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f4;
    f32 temp_f6;
    f32 temp_f6_2;
    s32 var_a0;
    s32 var_condition_bit;
    s32 var_s0;
    u8 temp_a1;
    void *temp_s1;
    void *temp_v1;
    void *var_a0_2;
    void *var_a1;

    if (arg1 != -1) {
        temp_v1 = arg0->modelRefs + (arg1 * 0xC);
        if (arg2 != NULL) {
            sp24 = (*(f32 *)((u8 *)(arg2) + 0x30));
            sp20 = (*(f32 *)((u8 *)(arg2) + 0x38));
        } else {
            sp24 = (f32) (*(s32 *)((u8 *)(arg3) + 0x18)) / D_800714C4;
            sp20 = (f32) (*(s32 *)((u8 *)(arg3) + 0x1C)) / D_800714C4;
        }
        temp_a1 = (*(u8 *)((u8 *)(temp_v1) + 0));
        if (temp_a1 != 2) {
            if (temp_a1 != 3) {
                var_a0 = 0;
            } else {
                temp_f6 = arg0->views[arg7].x - sp24;
                temp_f0 = arg0->views[arg7].z - sp20;
                temp_f4 = (temp_f6 * temp_f6) + (temp_f0 * temp_f0);
                if (D_auto_800714CC < temp_f4) {
                    var_a0 = 2;
                } else {
                    var_condition_bit = D_auto_800714D0 < temp_f4;
                    goto block_11;
                }
            }
        } else {
            temp_f6_2 = arg0->views[arg7].x - sp24;
            temp_f0_2 = arg0->views[arg7].z - sp20;
            var_condition_bit = D_auto_800714C8 < ((temp_f6_2 * temp_f6_2) + (temp_f0_2 * temp_f0_2));
block_11:
            var_a0 = 0;
            if (var_condition_bit) {
                var_a0 = 1;
            }
        }
        temp_s1 = arg0->modelGroups + (((*(u16 *)((u8 *)(temp_v1) + 2)) + var_a0) * 4);
        var_s0 = 0;
        if ((s32) (*(u8 *)((u8 *)(temp_s1) + 0)) > 0) {
            do {
                temp_a2 = &arg0->modelParts[(*(u16 *)((u8 *)(temp_s1) + 2)) + var_s0];
                var_a0_2 = arg0->frames + (temp_a2->frame * 8);
                var_a1 = arg0->parts + (temp_a2->part * 8);
                commands = 0;
                if (temp_a2->animation != 0) {
                    frame = arg6;
                    if (arg6 < 0) {
                        frame = D_801B4AA0;
                        if (arg6 != -1) {
                            frame >>= 1;
                        }
                        frame %= (u32)temp_a2->animation >> 11;
                    }
                    commands = (Gfx *)var_a0_2 + (temp_a2->animation & 0x7FF) + frame;
                }
                func_80080728(var_a0_2, var_a1, arg2, arg3, commands, arg7,
                              var_s0 == *(u8 *)temp_s1 - 1 ? arg5 : arg4);
                var_s0 += 1;
            } while (var_s0 < (s32) (*(u8 *)((u8 *)(temp_s1) + 0)));
        }
    }
}
#else
INCLUDE_ASM("span_1000", func_800827AC);
#endif
INCLUDE_ASM("span_1000", func_80082AA8);
INCLUDE_ASM("span_1000", func_80082D60);
#ifdef NON_MATCHING
void func_800830DC(void *arg0, s32 arg1, void *arg2, f32 arg3, f32 arg4, u16 arg5, Gfx *arg6, s32 arg7, s32 arg8, u8 arg9) {
    Gfx *temp_s4;
    s32 temp_s6;
    s32 temp_s7;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_s1;
    s32 var_s1_2;
    s32 var_v0;
    s32 var_v0_2;
    void *temp_a2;
    void *temp_s3;

    if (arg1 != -1) {
        temp_s3 = (*(s32 *)((u8 *)(arg0) + 0x574)) + ((*(u16 *)((u8 *)(((*(s32 *)((u8 *)(arg0) + 0x570)) + (arg1 * 0xC))) + 2)) * 4);
        if (arg7 > 0) {
            var_s1 = 0;
            if ((s32) (*(u8 *)((u8 *)(temp_s3) + 0)) > 0) {
                temp_s7 = arg9 & 0xFF;
loop_4:
                var_s0 = 0;
                temp_s4 = func_8008067C(arg6, arg7, (*(s32 *)((u8 *)(arg0) + 0x580)) + ((*(s32 *)((u8 *)(((*(s32 *)((u8 *)(arg0) + 0x578)) + (((*(u16 *)((u8 *)(temp_s3) + 2)) + var_s1) * 0xC))) + 4)) * 8));
                var_v0 = temp_s7 >> 0;
                do {
                    if (var_v0 & 1) {
                        func_80080910((*(s32 *)((u8 *)(arg0) + 0x57C)) + (*(s32 *)((*(s32 *)((u8 *)(arg0) + 0x578)) + (((*(u16 *)((u8 *)(temp_s3) + 2)) + var_s1) * 0xC)) * 8), temp_s4, arg2, arg3, arg4, arg5 & 0xFFFF, var_s0, arg8);
                    }
                    var_s0 += 1;
                    var_v0 = temp_s7 >> var_s0;
                } while (var_s0 < 4);
                var_s1 += 1;
                if (var_s1 < (s32) (*(u8 *)((u8 *)(temp_s3) + 0))) {
                    goto loop_4;
                }
            }
        } else {
            var_s0_2 = 0;
            temp_s6 = arg9 & 0xFF;
            var_v0_2 = temp_s6 >> 0;
            do {
                if (var_v0_2 & 1) {
                    var_s1_2 = 0;
                    if ((s32) (*(u8 *)((u8 *)(temp_s3) + 0)) > 0) {
                        do {
                            temp_a2 = (*(s32 *)((u8 *)(arg0) + 0x578)) + (((*(u16 *)((u8 *)(temp_s3) + 2)) + var_s1_2) * 0xC);
                            func_80080910((*(s32 *)((u8 *)(arg0) + 0x57C)) + ((*(s32 *)((u8 *)(temp_a2) + 0)) * 8), (*(s32 *)((u8 *)(arg0) + 0x580)) + ((*(s32 *)((u8 *)(temp_a2) + 4)) * 8), arg2, arg3, arg4, arg5 & 0xFFFF, var_s0_2, arg8);
                            var_s1_2 += 1;
                        } while (var_s1_2 < (s32) (*(u8 *)((u8 *)(temp_s3) + 0)));
                    }
                }
                var_s0_2 += 1;
                var_v0_2 = temp_s6 >> var_s0_2;
            } while (var_s0_2 < 4);
        }
    }
}
#else
INCLUDE_ASM("span_1000", func_800830DC);
#endif

#ifdef NON_MATCHING
typedef struct Record8008332CA {
    u8 reserved00[0x20];
    f32 value20;
    f32 value24;
} Record8008332CA;

s32 func_8008332C(s32 arg0, s32 arg1, f32 arg2, f32 arg3) {
    f32 temp_f0;
    f32 temp_f2;
    s32 var_v0;
    Record8008332CA *temp_a0;

    temp_a0 = arg0 + ((arg1 * 0x2C) + 0x584);
    temp_f2 = temp_a0->value24 - arg2;
    temp_f0 = temp_a0->value20 - arg3;
    var_v0 = 1;
    if (!(((temp_f2 * temp_f2) + (temp_f0 * temp_f0)) < (f32) D_801C9174)) {
        var_v0 = 0;
    }
    return var_v0;
}
#else
INCLUDE_ASM("span_1000", func_8008332C);
#endif
