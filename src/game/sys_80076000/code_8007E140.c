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
#ifdef NON_MATCHING
void *controllerReadMirrored(u16);
s32 func_8007D384(s32 *);
s32 func_8008B2C8(s32);
s32 func_80096920(s32, s32);
s32 func_80097B7C();
s32 func_800A3DE0(PlayerRecord *);
s32 func_800A42B0(PlayerRecord *);
s32 func_800A42BC(PlayerRecord *, s32);
s32 func_800A42C4(PlayerRecord *);
s32 func_800A5050(PlayerRecord *);
s32 func_800A66C0();
s32 func_800A6798();
s32 func_800DDC3C();
s32 func_800EC8C4();
s32 func_800ECB34();
#include "game/scene_resources.h"

s32 func_8007F2A0(void) {
    struct {
        u8 sp10;
        u8 reserved11[7];
        s8 sp18;
        u8 reserved19[31];
        s8 sp38;
        u8 reserved39[31];
        s8 sp58;
        u8 reserved59[31];
        s8 sp78;
        u8 reserved79[31];
        s32 sp98;
        u8 tail[32];
    } local;
    s32 var_a1;
    s32 var_a1_2;
    PlayerRecord *temp_a0_2;
    PlayerRecord *temp_s0;
    PlayerRecord *temp_s0_2;
    PlayerRecord *temp_v0_3;
    PlayerRecord *temp_v0_4;
    s32 temp_s0_3;
    s32 temp_s2;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_5;
    s32 temp_v0_6;
    s32 temp_v0_7;
    s32 temp_v0_8;
    s32 temp_v1;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_a0_3;
    s32 var_s0;
    s32 var_s1;
    s32 var_s1_10;
    s32 var_s1_11;
    s32 var_s1_12;
    s32 var_s1_13;
    s32 var_s1_14;
    s32 var_s1_15;
    s32 var_s1_16;
    s32 var_s1_17;
    s32 var_s1_18;
    s32 var_s1_19;
    s32 var_s1_2;
    s32 var_s1_3;
    s32 var_s1_4;
    s32 var_s1_5;
    s32 var_s1_6;
    s32 var_s1_7;
    s32 var_s1_8;
    s32 var_s1_9;
    s32 var_s3;
    s32 var_s4;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v0_4;
    s8 *var_a1_3;
    u32 temp_v1_2;
    u8 *temp_a0;

    temp_s2 = playerGetCount();
    switch (D_8012578C) {
    case 0:
        return 1;
    case 9:
        var_s1 = 0;
        func_800A66C0();
        if (temp_s2 > 0) {
            do {
                func_800A3DE0(playerGetRecord(var_s1 & 0xFFFF));
                var_s1 += 1;
            } while ((var_s1 & 0xFFFF) < temp_s2);
        }
        if (D_auto_801B4AD4 != 0) {
            if (func_800A933C() != 0) {
                D_8012578C = 3;
                D_auto_801B4AD4 = 0xFF;
                return 0;
            }
block_17:
            D_auto_801B4AD4 = 0;
            return 0;
        }
        var_s1_2 = 0;
        if (D_auto_801B4AD4 < D_80126714) {
            var_a0 = 0 & 0xFFFF;
loop_10:
            var_s1_2 += 1;
            if (!(func_80096920(var_a0, 0) & 0x10)) {
                var_a0 = var_s1_2 & 0xFFFF;
                if ((var_s1_2 & 0xFFFF) >= D_80126714) {
                    return 0;
                }
                goto loop_10;
            }
            D_8012578C = 3;
            var_v0 = 0xFF;
block_132:
            D_auto_801B4AD4 = var_v0;
            func_800A93C8();
            return 0;
        }
    default:
block_163:
        return 0;
    case 10:
        var_s1_3 = 0;
        func_800A66C0();
        if (temp_s2 > 0) {
            do {
                func_800A3DE0(playerGetRecord(var_s1_3 & 0xFFFF));
                var_s1_3 += 1;
            } while ((var_s1_3 & 0xFFFF) < temp_s2);
        }
        if (D_auto_801B4AD4 != 0) {
            if (func_800A933C() == 0) {
                goto block_17;
            }
block_28:
            D_8012578C = 4;
            D_auto_801B4AD4 = D_auto_801B4AC0 * 5;
            return 0;
        }
        var_s1_4 = 0;
        if (D_auto_801B4AD4 < D_80126714) {
            var_a0_2 = 0 & 0xFFFF;
loop_20:
            var_s1_4 += 1;
            if (!(func_80096920(var_a0_2, 0) & 0x10)) {
                var_a0_2 = var_s1_4 & 0xFFFF;
                if ((var_s1_4 & 0xFFFF) >= D_80126714) {
                    return 0;
                }
                goto loop_20;
            }
            D_8012578C = 4;
            var_v0 = D_auto_801B4AC0 * 5;
            goto block_132;
        }
        goto block_163;
    case 3:
        var_s1_5 = 0;
        func_800A66C0();
        if (temp_s2 > 0) {
            do {
                func_800A3DE0(playerGetRecord(var_s1_5 & 0xFFFF));
                var_s1_5 += 1;
            } while ((var_s1_5 & 0xFFFF) < temp_s2);
        }
        temp_v0 = func_80096920(0, 0);
        temp_v1 = D_auto_801B4AD4 - 4;
        D_auto_801B4AD4 = temp_v1;
        if (temp_v1 < 0) {
            D_auto_801B4AD4 = 0;
        }
        if (temp_v0 != 0) {
            goto block_28;
        }

        return 0;
    case 4:
        var_s1_6 = 0;
        func_800A66C0();
        if (temp_s2 > 0) {
            do {
                func_800A3DE0(playerGetRecord(var_s1_6 & 0xFFFF));
                var_s1_6 += 1;
            } while ((var_s1_6 & 0xFFFF) < temp_s2);
        }
        temp_v0_2 = D_auto_801B4AD4 - 1;
        D_auto_801B4AD4 = temp_v0_2;
        if (temp_v0_2 <= 0) {
            if (func_8007AAF4()->unk0 == 7U) {
                formatString(&local.sp18, &D_800713D0, (*(s32 *)((u8 *)(func_8007AAF4()) + 0x208)));
                formatString(&local.sp38, &D_800713E0, (((*(s32 *)((u8 *)(func_8007AAF4()) + 0x208)) - 5) / 3) + 1);
                func_800A52AC(playerGetRecord(0U), &local.sp18, &local.sp38, 0x40400000);
            }
            if (func_800EC644() == 0) {
                func_8007D2A0(func_8007AAF4()->unk4);
            }
            D_8012578C = 1;
            D_auto_801B4ADC = D_801B4AA8;
            return 0;
        }

        return 0;
    case 8:
        var_s0 = 0;
        func_800A66C0();
        func_8008B2C8(0);
        do {
            var_s0 += 1;
            if ((*(s32 *)((u8 *)(controllerReadMirrored(playerGetRecord(var_s0 & 0xFFFF)->type)) + 4)) & 0x9000) {
                func_800ECB34();
                D_80327B44 = 1;
            }
        } while ((u32) (var_s0 & 0xFFFF) < 4U);
        func_80077E94(playerGetRecord(0U) + 0x48);
        if (func_800EC8C4() < 0) {
block_134:
            D_8012578C = 0;
            return 0;
        }

        return 0;
    case 1:
        var_s1_7 = 0;
        func_800DDC3C();
        func_800A66C0();
        func_8008B2C8(0);
        do {
            (&local.sp10)[var_s1_7 & 0xFFFF] = 0;
            var_s1_7 += 1;
        } while ((u32) (var_s1_7 & 0xFFFF) < 4U);
        var_s4 = 0;
        var_s1_8 = 0;
        var_s3 = 0;
        if (temp_s2 > 0) {
            do {
                temp_v0_3 = playerGetRecord(var_s1_8 & 0xFFFF);
                if (func_800A3DE0(temp_v0_3) != 0) {
                    temp_a0 = &(&local.sp10)[temp_v0_3->team];
                    var_s4 += temp_v0_3->isAi == 0;
                    if (*temp_a0 == 0) {
                        *temp_a0 = 1;
                        var_s3 += 1;
                    }
                }
                var_s1_8 += 1;
            } while ((var_s1_8 & 0xFFFF) < temp_s2);
        }
        var_s1_9 = 0;
        if (temp_s2 > 0) {
            do {
                var_s1_9 += 1;
                if (func_800A42C4(playerGetRecord(var_s1_9 & 0xFFFF)) != 0) {
                    D_801416EC = 0;
                    D_8012578C = 2;
                    func_800A9010();
                }
            } while ((var_s1_9 & 0xFFFF) < temp_s2);
        }
        temp_v1_2 = func_8007AAF4()->unk0;
        switch (temp_v1_2) {
        case 0:
            if (func_800A6798() >= 0) {
                var_s1_10 = 0;
                if (temp_s2 > 0) {
loop_60:
                    temp_a0_2 = playerGetRecord(var_s1_10 & 0xFFFF);
                    var_s1_10 += 1;
                    if (temp_a0_2->isAi == 0) {
                        func_800A5050(temp_a0_2);
                    }
                    if ((var_s1_10 & 0xFFFF) < temp_s2) {
                        goto loop_60;
                    }
                }
block_119:
                func_800A9010();
                var_v0_2 = 6;
block_120:
                D_8012578C = var_v0_2;
                D_auto_801B4AD4 = 0x5A;
                return 0;
            }
            goto block_163;
        case 9:
            var_s1_11 = 0;
            if (temp_s2 > 0) {
                do {
                    var_s1_11 += 1;
                    if (playerGetRecord(var_s1_11 & 0xFFFF)->state == 2) {
                        D_8012578C = 5;
                        D_auto_801B4AD4 = 0x5A;
                    }
                } while ((var_s1_11 & 0xFFFF) < temp_s2);
                return 0;
            }
            goto block_163;
        case 4:
            temp_v0_4 = playerGetRecord(0U);
            if (temp_v0_4->state == 2) {
                func_800A9010();
                D_8012578C = 6;
                D_auto_801B4AD4 = 0x5A;
            }
            if (local.sp10 == 0) {
                D_8012578C = 5;
                temp_v0_4->state = 0;
                D_auto_801B4AD4 = 0x5A;
                return 0;
            }

            return 0;
        case 2:
        case 5:
        case 7:
            var_v0_2 = 5;
            if (((var_s3 < 2) | (var_s4 == 0)) != 0) {
                goto block_120;
            }
            goto block_163;
        case 3:
        case 6:
            if ((func_800A6798() >= 0) || (playerGetRecord(0U)->active == 0)) {
                var_s1_12 = 0;
                if (temp_s2 > 0) {
loop_80:
                    temp_s0 = playerGetRecord(var_s1_12 & 0xFFFF);
                    if (var_s3 == 1) {
                        if (temp_s0->active != 0) {
                            var_a1 = 2;
                        } else {
                            var_a1 = 0;
                        }
                        func_800A42BC(temp_s0, var_a1);
                    }
                    if (temp_s0->isAi == 0) {
                        func_800A5050(temp_s0);
                    }
                    var_s1_12 += 1;
                    if ((var_s1_12 & 0xFFFF) < temp_s2) {
                        goto loop_80;
                    }
                }
                goto block_119;
            }

            return 0;
        }
        break;
    case 2:
        var_s1_13 = 0;
        func_80097B7C();
        func_800A66C0();
        func_8008B2C8(1);
        if (temp_s2 > 0) {
            do {
                func_800A3DE0(playerGetRecord(var_s1_13 & 0xFFFF));
                var_s1_13 += 1;
            } while ((var_s1_13 & 0xFFFF) < temp_s2);
        }
        D_8012578C = 1;
        var_s1_14 = 0;
        if (temp_s2 > 0) {
            do {
                var_s1_14 += 1;
                if (func_800A42C4(playerGetRecord(var_s1_14 & 0xFFFF)) != 0) {
                    D_8012578C = 2;
                }
            } while ((var_s1_14 & 0xFFFF) < temp_s2);
            return 0;
        }
        goto block_163;
    case 5:
        var_s1_15 = 0;
        func_800A66C0();
        func_8008B2C8(0);
        if (temp_s2 > 0) {
            do {
                func_800A3DE0(playerGetRecord(var_s1_15 & 0xFFFF));
                var_s1_15 += 1;
            } while ((var_s1_15 & 0xFFFF) < temp_s2);
        }
        temp_v0_5 = D_auto_801B4AD4 - 1;
        D_auto_801B4AD4 = temp_v0_5;
        if (temp_v0_5 <= 0) {
            var_s1_16 = 0;
            if (temp_s2 > 0) {
                do {
                    temp_s0_2 = playerGetRecord(var_s1_16 & 0xFFFF);
                    if (func_8007AAF4()->unk0 == 9U) {
                        if (func_800A42B0(temp_s0_2) == 1) {
                            var_a1_2 = 0;
                            goto block_107;
                        }
                    } else if (func_800A42B0(temp_s0_2) == 1) {
                        var_a1_2 = 2;
block_107:
                        func_800A42BC(temp_s0_2, var_a1_2);
                    }
                    var_v0_3 = var_s1_16 & 0xFFFF;
                    if (temp_s0_2->isAi == 0) {
                        func_800A5050(temp_s0_2);
                        var_v0_3 = var_s1_16 & 0xFFFF;
                    }
                    if ((var_v0_3 == 0) && (func_8007AAF4()->unk0 == 7U)) {
                        temp_v0_6 = func_800A42B0(temp_s0_2);
                        if ((temp_v0_6 != 0) && (temp_v0_6 == 2)) {
                            if ((*(s32 *)((u8 *)(func_8007AAF4()) + 0x208)) >= 0xB) {
                                formatString(&local.sp58, &D_auto_800713EC);
                                var_a1_3 = &D_auto_800713F8;
                            } else {
                                formatString(&local.sp58, &D_80071404, (*(s32 *)((u8 *)(func_8007AAF4()) + 0x208)));
                                var_a1_3 = &D_auto_80071418;
                            }
                            formatString(&local.sp78, var_a1_3);
                            func_800A52AC(playerGetRecord(0U), &local.sp58, &local.sp78, 0x40400000);
                        }
                    }
                    var_s1_16 += 1;
                } while ((var_s1_16 & 0xFFFF) < temp_s2);
            }
            goto block_119;
        }
        goto block_163;
    case 6:
        var_s1_17 = 0;
        func_800A66C0();
        func_8008B2C8(2);
        if (temp_s2 > 0) {
            do {
                func_800A3DE0(playerGetRecord(var_s1_17 & 0xFFFF));
                var_s1_17 += 1;
            } while ((var_s1_17 & 0xFFFF) < temp_s2);
        }
        temp_v0_7 = D_auto_801B4AD4 - 1;
        D_auto_801B4AD4 = temp_v0_7;
        if (temp_v0_7 <= 0) {
            D_auto_801B4AAC = D_801B4AA8 - D_auto_801B4ADC;
            if ((func_8007AAF4()->unk0 != 7U) || (playerGetRecord(0U)->state != 2)) {
                if ((func_8007C6D8() != 0) && (playerGetRecord(0U)->state == 2)) {
                    func_800A5AA4(0, func_8007D384(&local.sp98));
                }
                D_8012578C = 7;
                D_auto_801B4AD4 = 0x7D0;
                return 0;
            }
            goto block_134;
        }

        return 0;
    case 7:
        temp_v0_8 = D_auto_801B4AD4 - 1;
        D_auto_801B4AD4 = temp_v0_8;
        if (temp_v0_8 < 0) {
            D_auto_801B4AD4 = 0;
        }
        var_s1_18 = 0;
        func_800A66C0();
        func_8008B2C8(2);
        if (temp_s2 > 0) {
            do {
                func_800A3DE0(playerGetRecord(var_s1_18 & 0xFFFF));
                var_s1_18 += 1;
            } while ((var_s1_18 & 0xFFFF) < temp_s2);
        }
        var_s1_19 = 0;
        if (D_80126714 > 0) {
            var_a0_3 = 0;
loop_142:
            temp_s0_3 = func_80096920(var_a0_3, 0);
            if (D_80134E5C == 0) {
                if (func_8007AAF4()->unk0 == 7U) {
                    var_v0_4 = temp_s0_3 & 0x30;
                    if (func_800A42B0(playerGetRecord(0U)) != 2) {
                        if (func_800A42B0(playerGetRecord(0U)) == 0) {
                            var_v0_4 = temp_s0_3 & 0x10;
                            if (temp_s0_3 & 0x20) {
                                D_auto_8012579B = 1;
                                D_8012578C = 0;
                            }
                            goto block_158;
                        }
                    } else {
                        goto block_158;
                    }
                } else {
                    if (func_800A42B0(playerGetRecord(0U)) == 2) {
                        if (func_8007AAF4()->unk4 != 0x10) {
                            var_v0_4 = temp_s0_3 & 0x10;
                            if (temp_s0_3 & 0x20) {
                                D_auto_8012579B = 1;
                                D_8012578C = 0;
                                goto block_152;
                            }
                        } else {
block_152:
                            var_v0_4 = temp_s0_3 & 0x10;
                        }
                        goto block_158;
                    }
                    if (func_800A42B0(playerGetRecord(0U)) == 0) {
                        var_v0_4 = temp_s0_3 & 0x20;
                        if (temp_s0_3 & 0x10) {
                            D_auto_8012579B = 0;
                            D_auto_80125799 = 1;
                            if (D_80134E64 == 0) {
                                func_8010D984();
                            }
                            D_8012578C = 0;
                            var_v0_4 = temp_s0_3 & 0x20;
                        }
block_158:
                        if (var_v0_4 != 0) {
                            D_auto_8012579B = 0;
                            D_8012578C = 0;
                        }
                    }
                }
                goto block_162;
            }
            if (!(temp_s0_3 & 0x20)) {
                if (!(temp_s0_3 & 0x10)) {
block_162:
                    var_s1_19 += 1;
                    var_a0_3 = var_s1_19;
                    if (var_s1_19 >= D_80126714) {
                        goto block_163;
                    }
                    goto loop_142;
                }
                D_auto_80125799 = 1;
                goto block_134;
            }
            D_auto_80125799 = 0;
            goto block_134;
        }
        goto block_163;
    }
}
#else
INCLUDE_ASM("span_1000", func_8007F2A0);
#endif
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
#ifdef NON_MATCHING
#include "game/scene_resources.h"

s32 func_80080EEC(void) {
    s32 sp14;
    u32 sp1C;
    s32 sp24;
    s32 sp2C;
    s32 sp34;
    u32 sp3C;
    s32 sp44;
    s32 sp4C;
    s32 sp54;
    u32 sp5C;
    s32 sp64;
    s32 sp6C;
    s32 sp74;
    u32 sp7C;
    s32 sp84;
    s32 sp8C;
    s32 sp94;
    u32 sp9C;
    s32 spA4;
    s32 spAC;
    s32 spB4;
    u32 spBC;
    s32 spC4;
    s32 spCC;
    void **sp10C;
    void **sp114;
    void **sp11C;
    void **sp124;
    void **sp12C;
    DrawGroup *(*sp134)[0x20];
    DrawGroup **var_v1;
    DrawGroup *var_s2_2;
    DrawGroup *var_s3_2;
    DrawItem *var_s0;
    Gfx *temp_a1;
    Gfx *temp_a1_2;
    Gfx *temp_a1_3;
    Gfx *temp_a1_4;
    Gfx *temp_a1_5;
    Gfx *temp_a1_6;
    Gfx *var_s7;
    Gfx *var_s7_2;
    Gfx *var_s7_3;
    Gfx *var_s7_4;
    Gfx *var_s7_5;
    Gfx *var_s7_6;
    PlayerRecord *temp_v0_3;
    f32 *var_s3;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 temp_v1_4;
    s32 temp_v1_5;
    s32 temp_v1_6;
    s32 var_s1;
    s32 var_s1_2;
    s32 var_s1_3;
    s32 var_s1_4;
    s32 var_s1_5;
    s32 var_s1_6;
    s32 var_s1_7;
    s32 var_s2;
    s32 var_s4_2;
    s32 var_s4_3;
    s32 var_s4_4;
    s32 var_s4_5;
    s32 var_s4_6;
    s32 var_s4_7;
    u16 *var_s4;
    u16 *var_s5;
    u16 *var_s5_2;
    u16 *var_s5_3;
    u16 *var_s5_4;
    u16 *var_s5_5;
    u16 *var_s5_6;
    u32 temp_a0;
    u32 temp_a0_2;
    u32 temp_a0_3;
    u32 temp_a0_4;
    u32 temp_a0_5;
    u32 temp_a0_6;
    void **var_v1_2;
    void **var_v1_3;
    void **var_v1_4;
    void **var_v1_5;
    void **var_v1_6;
    void *var_s0_2;
    void *var_s0_3;
    void *var_s0_4;
    void *var_s0_5;
    void *var_s0_6;
    void *var_s2_3;
    void *var_s2_4;
    void *var_s2_5;
    void *var_s2_6;
    void *var_s2_7;
    void *var_s3_3;
    void *var_s3_4;
    void *var_s3_5;
    void *var_s3_6;
    void *var_s3_7;

    temp_v0_2 = func_8007AAA0();
    var_s1 = 0;
    if (temp_v0_2 > 0) {
        var_s4 = D_801C9050;
        var_s3 = D_auto_801C8F40;
        var_s2 = 0;
        do {
            temp_v0_3 = playerGetRecord(var_s1 & 0xFFFF);
            matrixMultiply4x4(func_800A424C(temp_v0_3) + 0x48, (f32 (*)[4]) &temp_v0_3->matrix, (f32 (*)[4]) var_s3);
            var_s3 += 0x44;
            *(&D_auto_801C8F80 + var_s2) = 0;
            var_s2 += 0x44;
            var_s1 += 1;
            *var_s4 = (*(u16 *)((u8 *)(temp_v0_3) + 0xFC));
            var_s4 += 2;
        } while (var_s1 < temp_v0_2);
    }
    sp14 = -1;
    sp1C = 0;
    sp24 = func_8007AAA0();
    sp2C = 0;
    sp134 = D_801C0840;
    do {
        var_s2_2 = sp134[0][0];
        var_v1 = &sp134[0][1];
        if (var_s2_2 != NULL) {
            do {
                var_s7 = NULL;
                func_8007EEF8(var_s2_2->displayList);
                var_s1_2 = 0;
                if (sp24 > 0) {
                    var_s5 = D_801C9050;
                    var_s4_2 = 0;
                    var_s3_2 = var_s2_2;
                    do {
                        var_s0 = var_s3_2->perPlayer[0];
                        if (var_s0 != NULL) {
                            do {
                                if (var_s1_2 != sp14) {
                                    func_8007EEF8(func_800A42A4(playerGetRecord(var_s1_2 & 0xFFFF)));
                                    sp14 = var_s1_2;
                                    func_8007E8EC(D_auto_801C8F40 + var_s4_2, (s32) *var_s5);
                                }
                                temp_a0 = var_s0->matrixAddress;
                                if (temp_a0 != sp1C) {
                                    func_8007EB64(temp_a0, 2);
                                    sp1C = var_s0->matrixAddress;
                                }
                                temp_a1 = var_s0->commands;
                                if ((temp_a1 != var_s7) && (temp_a1 != NULL)) {
                                    func_8007EF64(1U, temp_a1);
                                    var_s7 = var_s0->commands;
                                }
                                func_8007EEF8(var_s0->displayList);
                                var_s0 = var_s0->next;
                            } while (var_s0 != NULL);
                        }
                        var_s5 += 2;
                        var_s4_2 += 0x44;
                        var_s1_2 += 1;
                        var_s3_2 += 4;
                    } while (var_s1_2 < sp24);
                }
                var_s2_2 = var_s2_2->next;
            } while (var_s2_2 != NULL);
            var_v1 = &sp134[0][1];
        }
        sp134 = var_v1;
        temp_v1 = sp2C + 1;
        sp2C = temp_v1;
    } while (temp_v1 < 0x20);
    sp34 = -1;
    sp3C = 0;
    sp44 = func_8007AAA0();
    sp4C = 0;
    sp12C = &D_auto_801C0B40;
    do {
        var_s2_3 = *sp12C;
        var_v1_2 = sp12C + 4;
        if (var_s2_3 != NULL) {
            do {
                var_s7_2 = NULL;
                func_8007EEF8((*(Gfx **)((u8 *)(var_s2_3) + 0)));
                var_s1_3 = 0;
                if (sp44 > 0) {
                    var_s5_2 = D_801C9050;
                    var_s4_3 = 0;
                    var_s3_3 = var_s2_3;
                    do {
                        var_s0_2 = (*(void **)((u8 *)(var_s3_3) + 4));
                        if (var_s0_2 != NULL) {
                            do {
                                if (var_s1_3 != sp34) {
                                    func_8007EEF8(func_800A42A4(playerGetRecord(var_s1_3 & 0xFFFF)));
                                    sp34 = var_s1_3;
                                    func_8007E8EC(D_auto_801C8F40 + var_s4_3, (s32) *var_s5_2);
                                }
                                temp_a0_2 = (*(u32 *)((u8 *)(var_s0_2) + 4));
                                if (temp_a0_2 != sp3C) {
                                    func_8007EB64(temp_a0_2, 2);
                                    sp3C = (*(u32 *)((u8 *)(var_s0_2) + 4));
                                }
                                temp_a1_2 = (*(Gfx **)((u8 *)(var_s0_2) + 8));
                                if ((temp_a1_2 != var_s7_2) && (temp_a1_2 != NULL)) {
                                    func_8007EF64(1U, temp_a1_2);
                                    var_s7_2 = (*(Gfx **)((u8 *)(var_s0_2) + 8));
                                }
                                func_8007EEF8((*(Gfx **)((u8 *)(var_s0_2) + 0)));
                                var_s0_2 = (*(void **)((u8 *)(var_s0_2) + 0xC));
                            } while (var_s0_2 != NULL);
                        }
                        var_s5_2 += 2;
                        var_s4_3 += 0x44;
                        var_s1_3 += 1;
                        var_s3_3 += 4;
                    } while (var_s1_3 < sp44);
                }
                var_s2_3 = (*(void **)((u8 *)(var_s2_3) + 0x14));
            } while (var_s2_3 != NULL);
            var_v1_2 = sp12C + 4;
        }
        sp12C = var_v1_2;
        temp_v1_2 = sp4C + 1;
        sp4C = temp_v1_2;
    } while (temp_v1_2 < 0x20);
    sp54 = -1;
    sp5C = 0;
    sp64 = func_8007AAA0();
    sp6C = 0;
    sp124 = &D_auto_801C0AC0;
    do {
        var_s2_4 = *sp124;
        var_v1_3 = sp124 + 4;
        if (var_s2_4 != NULL) {
            do {
                var_s7_3 = NULL;
                func_8007EEF8((*(Gfx **)((u8 *)(var_s2_4) + 0)));
                var_s1_4 = 0;
                if (sp64 > 0) {
                    var_s5_3 = D_801C9050;
                    var_s4_4 = 0;
                    var_s3_4 = var_s2_4;
                    do {
                        var_s0_3 = (*(void **)((u8 *)(var_s3_4) + 4));
                        if (var_s0_3 != NULL) {
                            do {
                                if (var_s1_4 != sp54) {
                                    func_8007EEF8(func_800A42A4(playerGetRecord(var_s1_4 & 0xFFFF)));
                                    sp54 = var_s1_4;
                                    func_8007E8EC(D_auto_801C8F40 + var_s4_4, (s32) *var_s5_3);
                                }
                                temp_a0_3 = (*(u32 *)((u8 *)(var_s0_3) + 4));
                                if (temp_a0_3 != sp5C) {
                                    func_8007EB64(temp_a0_3, 2);
                                    sp5C = (*(u32 *)((u8 *)(var_s0_3) + 4));
                                }
                                temp_a1_3 = (*(Gfx **)((u8 *)(var_s0_3) + 8));
                                if ((temp_a1_3 != var_s7_3) && (temp_a1_3 != NULL)) {
                                    func_8007EF64(1U, temp_a1_3);
                                    var_s7_3 = (*(Gfx **)((u8 *)(var_s0_3) + 8));
                                }
                                func_8007EEF8((*(Gfx **)((u8 *)(var_s0_3) + 0)));
                                var_s0_3 = (*(void **)((u8 *)(var_s0_3) + 0xC));
                            } while (var_s0_3 != NULL);
                        }
                        var_s5_3 += 2;
                        var_s4_4 += 0x44;
                        var_s1_4 += 1;
                        var_s3_4 += 4;
                    } while (var_s1_4 < sp64);
                }
                var_s2_4 = (*(void **)((u8 *)(var_s2_4) + 0x14));
            } while (var_s2_4 != NULL);
            var_v1_3 = sp124 + 4;
        }
        sp124 = var_v1_3;
        temp_v1_3 = sp6C + 1;
        sp6C = temp_v1_3;
    } while (temp_v1_3 < 0x20);
    sp74 = -1;
    sp7C = 0;
    sp84 = func_8007AAA0();
    sp8C = 0;
    sp11C = &D_auto_801C08C0;
    do {
        var_s2_5 = *sp11C;
        var_v1_4 = sp11C + 4;
        if (var_s2_5 != NULL) {
            do {
                var_s7_4 = NULL;
                func_8007EEF8((*(Gfx **)((u8 *)(var_s2_5) + 0)));
                var_s1_5 = 0;
                if (sp84 > 0) {
                    var_s5_4 = D_801C9050;
                    var_s4_5 = 0;
                    var_s3_5 = var_s2_5;
                    do {
                        var_s0_4 = (*(void **)((u8 *)(var_s3_5) + 4));
                        if (var_s0_4 != NULL) {
                            do {
                                if (var_s1_5 != sp74) {
                                    func_8007EEF8(func_800A42A4(playerGetRecord(var_s1_5 & 0xFFFF)));
                                    sp74 = var_s1_5;
                                    func_8007E8EC(D_auto_801C8F40 + var_s4_5, (s32) *var_s5_4);
                                }
                                temp_a0_4 = (*(u32 *)((u8 *)(var_s0_4) + 4));
                                if (temp_a0_4 != sp7C) {
                                    func_8007EB64(temp_a0_4, 2);
                                    sp7C = (*(u32 *)((u8 *)(var_s0_4) + 4));
                                }
                                temp_a1_4 = (*(Gfx **)((u8 *)(var_s0_4) + 8));
                                if ((temp_a1_4 != var_s7_4) && (temp_a1_4 != NULL)) {
                                    func_8007EF64(1U, temp_a1_4);
                                    var_s7_4 = (*(Gfx **)((u8 *)(var_s0_4) + 8));
                                }
                                func_8007EEF8((*(Gfx **)((u8 *)(var_s0_4) + 0)));
                                var_s0_4 = (*(void **)((u8 *)(var_s0_4) + 0xC));
                            } while (var_s0_4 != NULL);
                        }
                        var_s5_4 += 2;
                        var_s4_5 += 0x44;
                        var_s1_5 += 1;
                        var_s3_5 += 4;
                    } while (var_s1_5 < sp84);
                }
                var_s2_5 = (*(void **)((u8 *)(var_s2_5) + 0x14));
            } while (var_s2_5 != NULL);
            var_v1_4 = sp11C + 4;
        }
        sp11C = var_v1_4;
        temp_v1_4 = sp8C + 1;
        sp8C = temp_v1_4;
    } while (temp_v1_4 < 0x20);
    sp94 = -1;
    sp9C = 0;
    spA4 = func_8007AAA0();
    spAC = 0;
    sp114 = &D_auto_801C0940;
    do {
        var_s2_6 = *sp114;
        var_v1_5 = sp114 + 4;
        if (var_s2_6 != NULL) {
            do {
                var_s7_5 = NULL;
                func_8007EEF8((*(Gfx **)((u8 *)(var_s2_6) + 0)));
                var_s1_6 = 0;
                if (spA4 > 0) {
                    var_s5_5 = D_801C9050;
                    var_s4_6 = 0;
                    var_s3_6 = var_s2_6;
                    do {
                        var_s0_5 = (*(void **)((u8 *)(var_s3_6) + 4));
                        if (var_s0_5 != NULL) {
                            do {
                                if (var_s1_6 != sp94) {
                                    func_8007EEF8(func_800A42A4(playerGetRecord(var_s1_6 & 0xFFFF)));
                                    sp94 = var_s1_6;
                                    func_8007E8EC(D_auto_801C8F40 + var_s4_6, (s32) *var_s5_5);
                                }
                                temp_a0_5 = (*(u32 *)((u8 *)(var_s0_5) + 4));
                                if (temp_a0_5 != sp9C) {
                                    func_8007EB64(temp_a0_5, 2);
                                    sp9C = (*(u32 *)((u8 *)(var_s0_5) + 4));
                                }
                                temp_a1_5 = (*(Gfx **)((u8 *)(var_s0_5) + 8));
                                if ((temp_a1_5 != var_s7_5) && (temp_a1_5 != NULL)) {
                                    func_8007EF64(1U, temp_a1_5);
                                    var_s7_5 = (*(Gfx **)((u8 *)(var_s0_5) + 8));
                                }
                                func_8007EEF8((*(Gfx **)((u8 *)(var_s0_5) + 0)));
                                var_s0_5 = (*(void **)((u8 *)(var_s0_5) + 0xC));
                            } while (var_s0_5 != NULL);
                        }
                        var_s5_5 += 2;
                        var_s4_6 += 0x44;
                        var_s1_6 += 1;
                        var_s3_6 += 4;
                    } while (var_s1_6 < spA4);
                }
                var_s2_6 = (*(void **)((u8 *)(var_s2_6) + 0x14));
            } while (var_s2_6 != NULL);
            var_v1_5 = sp114 + 4;
        }
        sp114 = var_v1_5;
        temp_v1_5 = spAC + 1;
        spAC = temp_v1_5;
    } while (temp_v1_5 < 0x20);
    spB4 = -1;
    spBC = 0;
    spC4 = func_8007AAA0();
    spCC = 0;
    sp10C = &D_auto_801C09C0;
    do {
        var_s2_7 = *sp10C;
        var_v1_6 = sp10C + 4;
        if (var_s2_7 != NULL) {
            do {
                var_s7_6 = NULL;
                func_8007EEF8((*(Gfx **)((u8 *)(var_s2_7) + 0)));
                var_s1_7 = 0;
                if (spC4 > 0) {
                    var_s5_6 = D_801C9050;
                    var_s4_7 = 0;
                    var_s3_7 = var_s2_7;
                    do {
                        var_s0_6 = (*(void **)((u8 *)(var_s3_7) + 4));
                        if (var_s0_6 != NULL) {
                            do {
                                if (var_s1_7 != spB4) {
                                    func_8007EEF8(func_800A42A4(playerGetRecord(var_s1_7 & 0xFFFF)));
                                    spB4 = var_s1_7;
                                    func_8007E8EC(D_auto_801C8F40 + var_s4_7, (s32) *var_s5_6);
                                }
                                temp_a0_6 = (*(u32 *)((u8 *)(var_s0_6) + 4));
                                if (temp_a0_6 != spBC) {
                                    func_8007EB64(temp_a0_6, 2);
                                    spBC = (*(u32 *)((u8 *)(var_s0_6) + 4));
                                }
                                temp_a1_6 = (*(Gfx **)((u8 *)(var_s0_6) + 8));
                                if ((temp_a1_6 != var_s7_6) && (temp_a1_6 != NULL)) {
                                    func_8007EF64(1U, temp_a1_6);
                                    var_s7_6 = (*(Gfx **)((u8 *)(var_s0_6) + 8));
                                }
                                func_8007EEF8((*(Gfx **)((u8 *)(var_s0_6) + 0)));
                                var_s0_6 = (*(void **)((u8 *)(var_s0_6) + 0xC));
                            } while (var_s0_6 != NULL);
                        }
                        var_s5_6 += 2;
                        var_s4_7 += 0x44;
                        var_s1_7 += 1;
                        var_s3_7 += 4;
                    } while (var_s1_7 < spC4);
                }
                var_s2_7 = (*(void **)((u8 *)(var_s2_7) + 0x14));
            } while (var_s2_7 != NULL);
            var_v1_6 = sp10C + 4;
        }
        sp10C = var_v1_6;
        temp_v1_6 = spCC + 1;
        temp_v0 = temp_v1_6 < 0x20;
        spCC = temp_v1_6;
    } while (temp_v0 != 0);
    return temp_v0;
}
#else
INCLUDE_ASM("span_1000", func_80080EEC);
#endif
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

#ifdef NON_MATCHING
s32 func_80088CF0(s32, u8 *, s32, u8 *, s32, u8 *, s32, s32 *);
s32 func_8008B080();
s32 func_8008C8D0(s32, s32, u8, s32);
s32 func_800DDA08(s32, u8 *, s32);
s32 func_800EC3D0();
s32 func_8010BC08();
#include "game/scene_resources.h"

void func_80081AD0(s32 arg0, s32 *arg1) {
    s32 *sp24;
    f32 var_f0;
    s16 *var_v0;
    s16 temp_v0_6;
    s32 *var_s1;
    s32 temp_v0;
    s32 temp_v0_5;
    s32 var_s0;
    s32 var_s0_2;
    u8 *temp_s0;
    u8 *var_a1;
    u8 temp_v0_2;
    u8 temp_v0_4;
    void *temp_v0_3;
    void *temp_v1;

    sp24 = arg1;
    D_80125850 = arg0;
    temp_v0 = func_8007AAA0();
    switch (temp_v0) {
    default:
        var_f0 = D_80071490;
block_11:
        D_auto_8012585C = var_f0;
        break;
    case 2:
        var_f0 = D_auto_80071494;
        goto block_11;
    case 1:
        if ((func_800EC644() != 0) && (func_800EC3D0() != 0)) {
            var_f0 = D_auto_80071498;
        } else {
            var_f0 = D_auto_8007149C;
        }
        goto block_11;
    }
    var_a1 = NULL;
    if (D_801C9188 >= 0x9C40) {
        D_801C9188 -= 0x9C40;
        var_a1 = D_801C918C;
        D_801C918C = var_a1 + 0x9C40;
    }
    if (var_a1 != NULL) {
        func_800DDA08(0x9C40, var_a1, arg0);
        var_s0 = 0xB5;
        var_v0 = &D_auto_802D5B9A;
        do {
            *var_v0 = -1;
            var_s0 -= 1;
            var_v0 -= 2;
        } while (var_s0 >= 0);
        *D_auto_802D5A30 = -1;
        D_auto_802D5A32 = 0;
        D_auto_802D5A34 = 0;
        D_802D5A36 = 0;
        D_auto_802D5A38 = -1;
        D_auto_802D5A3A = -1;
        D_auto_802D5A3C = -1;
        D_auto_802D5A3E = -1;
        D_auto_802D5A42 = 0;
        D_auto_802D5A44 = 0;
        D_auto_802D5A40 = -1;
        D_auto_802D5A46[0] = 0;
        D_auto_802D5A48 = 0;
        D_auto_802D5A4A = 0;
        D_auto_802D5A4C = 0;
        D_auto_802D5A4E = 0;
        D_auto_802D5A50 = 0;
        D_auto_802D5A52 = 0;
        D_auto_802D5A54 = 0;
        D_auto_802D5A56 = 0;
        D_auto_802D5A58 = 0;
        D_802D5A5A = 0;
        D_auto_802D5A5C = 0;
        D_auto_802D5A5E = 0;
        D_auto_802D5A62 = 0;
        D_auto_802D5A64 = 0;
        D_auto_802D5A66 = 0;
        D_auto_802D5A68 = 0;
        D_auto_802D5A6A = 0;
        D_auto_802D5A6C = 0;
        D_auto_802D5A6E = 0;
        D_auto_802D5A70 = 0;
        D_auto_802D5A72 = 0;
        D_auto_802D5A74 = 0;
        D_802D5A76 = 0;
        D_auto_802D5A78 = 0;
        D_auto_802D5A7A = 0;
        D_auto_802D5A7C = 0;
        D_auto_802D5A7E = 0;
        D_auto_802D5A80 = 0;
        D_auto_802D5A82 = 0;
        D_auto_802D5A84 = 0;
        D_auto_802D5A86 = 0;
        D_auto_802D5A88 = 0;
        D_auto_802D5A8A = 0;
        D_auto_802D5A8C = 0;
        D_802D5A8E = 0;
        D_auto_802D5AE8 = 0;
        D_auto_802D5AEA = 0;
        D_auto_802D5AEC = 0;
        D_auto_802D5AEE = 0;
        D_auto_802D5AAC = 0;
        D_auto_802D5AAE = 0;
        D_auto_802D5AB0 = 0;
        D_auto_802D5AB4 = 0;
        D_auto_802D5AB8 = 0;
        D_auto_802D5A5E = 0;
        D_auto_802D5AB2 = 0;
        D_auto_802D5AB6 = 0;
        (*(s16 *)((u8 *)(&D_802D5AC0) + 0)) = 0;
        D_auto_802D5ABA = 0;
        D_auto_802D5ABC = 0;
        D_auto_802D5ABE = 0;
        (*(s16 *)((u8 *)(&D_802D5AC0) + 2)) = 0;
        D_auto_802D5ACE = 0;
        D_auto_802D5AD0 = 0;
        D_auto_802D5AC8 = 0;
        D_auto_802D5ACA = 0;
        D_auto_802D5ACC = 0;
        D_auto_802D5AD4 = 0;
        D_auto_802D5AD6 = 0;
        D_auto_802D5AD8 = 0;
        D_auto_802D5ADA = 0;
        D_auto_802D5ADC = 0;
        D_auto_802D5ADE = 0;
        D_auto_802D5AE0 = 0;
        D_auto_802D5AE2 = 0;
        D_auto_802D5AE4 = 0;
        D_auto_802D5AF2 = 0;
        D_auto_802D5AF4 = 0;
        if ((D_auto_80135775 != 0) || (D_auto_80135776 != 0)) {
            D_auto_802D5A60 = 0;
        }
        if (arg0 == 0x10) {
            D_auto_802D5B96 = 0;
        }
        var_s0_2 = 0;
        if (func_800EC644() != 0) {
            D_auto_802D5B98 = 0;
            D_auto_802D5B9A = 0;
loop_24:
            temp_v1 = func_800A68C0(func_800ECB68(var_s0_2));
            temp_v0_2 = (*(u8 *)((u8 *)(temp_v1) + 0x3D));
            var_s0_2 += 1;
            if (temp_v0_2 != 0xFF) {
                (&D_auto_802D5B98 - 0x66)[temp_v0_2] = 0;
                (&D_auto_802D5B98 - 0x7A)[(*(u8 *)((u8 *)(temp_v1) + 0x3D))] = 0;
                (&D_auto_802D5B98 - 0xA2)[(*(u8 *)((u8 *)(temp_v1) + 0x3D))] = 0;
                (&D_auto_802D5B98 - 0x8E)[(*(u8 *)((u8 *)(temp_v1) + 0x3D))] = 0;
                (&D_auto_802D5B98 - 0x16)[(*(u8 *)((u8 *)(temp_v1) + 0x3D))] = 0;
                (&D_auto_802D5B98 - 0x52)[(*(u8 *)((u8 *)(temp_v1) + 0x3D))] = 0;
                (&D_auto_802D5B98 - 0x3E)[(*(u8 *)((u8 *)(temp_v1) + 0x3D))] = 0;
            }
            if (var_s0_2 < 2) {
                goto loop_24;
            }
        } else {
            var_s1 = sp24;
            do {
                temp_v0_3 = func_800A68C0(*var_s1);
                temp_v0_4 = (*(u8 *)((u8 *)(temp_v0_3) + 0x3D));
                var_s0_2 += 1;
                if (temp_v0_4 != 0xFF) {
                    *((temp_v0_4 * 2) + &D_auto_802D5B32) = 0;
                    *(((*(u8 *)((u8 *)(temp_v0_3) + 0x3D)) * 2) + &D_auto_802D5B1E) = 0;
                    *(((*(u8 *)((u8 *)(temp_v0_3) + 0x3D)) * 2) + (&D_auto_802D5B32 - 0x3C)) = 0;
                    *(((*(u8 *)((u8 *)(temp_v0_3) + 0x3D)) * 2) + (&D_auto_802D5B32 - 0x28)) = 0;
                    *(((*(u8 *)((u8 *)(temp_v0_3) + 0x3D)) * 2) + (&D_auto_802D5B32 + 0x50)) = 0;
                    *(((*(u8 *)((u8 *)(temp_v0_3) + 0x3D)) * 2) + (&D_auto_802D5B32 + 0x14)) = 0;
                    *(((*(u8 *)((u8 *)(temp_v0_3) + 0x3D)) * 2) + (&D_auto_802D5B32 + 0x28)) = 0;
                }
                var_s1 += 4;
            } while (var_s0_2 < 4);
        }
        D_801C9170 = (Scene *) D_801C918C;
        temp_s0 = func_800805C0();
        temp_v0_5 = func_80088CF0(arg0, D_801C918C, D_801C9188, D_803DA800, 0x25800, temp_s0, func_800805D0(), sp24);
        if (temp_v0_5 >= 0) {
            func_8010BC08();
            if (D_80125854 != 0) {
                func_80085460();
            } else {
                func_80085468();
            }
            D_801C918C = &D_801C918C[temp_v0_5];
            D_801C9188 -= temp_v0_5;
            temp_v0_6 = func_80086AE8();
            D_80125858 = (s32) temp_v0_6;
            D_801C9178 = (s32) temp_v0_6;
            D_801C9174 = temp_v0_6 * temp_v0_6;
            if (D_auto_80135775 != 0) {
                func_8008C8D0(0, 0, D_auto_80135775, 0);
            }
            func_8008B080();
        }
    }
}
#else
INCLUDE_ASM("span_1000", func_80081AD0);
#endif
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
#ifdef NON_MATCHING
static Gfx *sceneFrameCommands(Gfx *key, SceneModelPart *part, s32 frame) {
    if (!part->animation) {
        return NULL;
    }
    if (frame < 0) {
        u32 tick = D_801B4AA0;
        if (frame != -1) {
            tick >>= 1;
        }
        frame = tick % ((u32)part->animation >> 11);
    }
    return key + (part->animation & 0x7FF) + frame;
}

void func_80082AA8(Scene *scene, s32 model, void *view, s32 layer, s32 frame,
                   u8 mask, Gfx *source, s32 count, Gfx *override) {
    s32 players = func_8007AAA0();
    s32 i, player;
    u8 *group;
    SceneModelPart *part;
    Gfx *list;
    Gfx *key;

    if (model == -1 || !mask) {
        return;
    }
    if (!source) {
        for (player = 0; player < players; player++) {
            if (mask & (1 << player)) {
                func_800824E4(scene, model, view, NULL, layer, frame, player);
            }
        }
        return;
    }
    group = scene->modelGroups + *(u16 *)(scene->modelRefs + model * 12 + 2) * 4;
    for (i = 0; i < *group; i++) {
        part = &scene->modelParts[*(u16 *)(group + 2) + i];
        list = (Gfx *)(scene->parts + part->part * 8);
        if (count) {
            list = func_8008067C(source, count, list);
        }
        key = override ? override : (Gfx *)(scene->frames + part->frame * 8);
        for (player = 0; player < players; player++) {
            if (mask & (1 << player)) {
                func_80080728(key, list, view, NULL,
                              override ? NULL : sceneFrameCommands(key, part, frame), player, layer);
            }
        }
    }
}
#else
INCLUDE_ASM("span_1000", func_80082AA8);
#endif
#ifdef NON_MATCHING
void func_80082D60(void *table, s32 model, s32 view, s32 fixed, s32 layer,
                   s32 frame, s32 source, s32 count, s32 mask) {
    Scene *scene = table;
    u8 *group;
    SceneModelPart *part;
    Gfx *key;
    Gfx *list;
    s32 i, player;

    if (model == -1) {
        return;
    }
    group = scene->modelGroups + *(u16 *)(scene->modelRefs + model * 12 + 2) * 4;
    for (i = 0; i < (count > 0 ? *group : 1); i++) {
        part = &scene->modelParts[*(u16 *)(group + 2) + i];
        list = (Gfx *)(scene->parts + part->part * 8);
        if (count > 0) {
            list = func_8008067C((Gfx *)source, count, list);
        }
        key = (Gfx *)(scene->frames + part->frame * 8);
        for (player = 0; player < 4; player++) {
            if (mask & (1 << player)) {
                func_80080728(key, list, (void *)view, (void *)fixed,
                              sceneFrameCommands(key, part, frame), player, layer);
            }
        }
    }
}
#else
INCLUDE_ASM("span_1000", func_80082D60);
#endif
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
