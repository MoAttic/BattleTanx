#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800E9538.h"
#endif
#include "include_asm.h"

#ifdef NON_MATCHING
#include <ultra64.h>

typedef struct Record801207B0A {
    u8 reserved00[0x10];
    f32 value10;
    f32 value14;
    u8 reserved18[0x4];
    f32 value1C;
} Record801207B0A;

f32 func_801207B0(void *arg0, s32 arg1) {
    Record801207B0A *arg0Record = arg0;
    f32 var_f2;
    f64 temp_f0;

    arg0Record->value14 = (f32) (arg0Record->value14 + (arg0Record->value10 * (f32) arg1));
    temp_f0 = (f64) arg0Record->value14;
    if (temp_f0 > 2.0) {
        arg0Record->value14 = (f32) (temp_f0 - 4.0);
    } else {
        arg0Record->value14 = (f32) temp_f0;
    }
    var_f2 = arg0Record->value14;
    if (var_f2 < 0.0f) {
        var_f2 = -var_f2;
    }
    return arg0Record->value1C * (f32) ((f64) var_f2 - 1.0);
}
#else
INCLUDE_ASM("span_1000", func_801207B0);
#endif

#ifdef NON_MATCHING
typedef struct Record80120858A {
    s32 value00;
    s32 value04;
    s32 value08;
    s32 value0C;
    s32 value10;
} Record80120858A;

typedef struct Record80120858B {
    u8 reserved00[0x2];
    s16 value02;
    u8 reserved04[0x24];
    s32 value28;
    s32 value2C;
} Record80120858B;

typedef struct Record80120858C {
    u8 reserved00[0x4];
    s32 value04;
} Record80120858C;

void *func_80120858(void *arg0, s32 arg1, s32 arg2, void *arg3) {
    Record80120858A *arg3Record = arg3;
    Record80120858B *arg0Record = arg0;
    Record80120858C *sp18;
    void *sp24;
    s32 temp_v0;
    void *temp_v1;

    temp_v0 = arg1 & 0xFFFF;
    arg3Record->value04 = (s32) ((temp_v0 << 0x10) | ((arg2 * 2) & 0xFFFF));
    arg3Record->value00 = (s32) (temp_v0 | 0x08000000);
    arg3Record->value08 = 0x0B000020;
    temp_v1 = arg3 + 0x10;
    arg3Record->value0C = osVirtualToPhysical(arg0 + 8);
    sp24 = temp_v1 + 8;
    arg3Record->value10 = (s32) (((arg0Record->value2C & 0xFF) << 0x10) | 0x0E000000 | (arg0Record->value02 & 0xFFFF));
    sp18 = temp_v1;
    sp18->value04 = osVirtualToPhysical(arg0Record->value28);
    arg0Record->value2C = 0;
    return sp24;
}
#else
INCLUDE_ASM("span_1000", func_80120858);
#endif

#ifdef NON_MATCHING
void *func_80120910(void *arg0, u32 arg1, s32 arg2, s32 arg3, void *arg4) {
    s32 sp24;
    u32 sp28;
    s32 sp2C;
    void *sp30;
    void *sp3C;
    void *sp44;
    u32 sp4C;
    s32 temp_a2;
    s32 temp_t3;
    s32 temp_t6;
    u32 temp_a3;
    u32 temp_t1;
    u32 temp_v0;
    u32 var_a1;
    void *temp_s0;
    void *temp_s0_2;
    void *temp_s0_3;
    void *temp_s0_4;
    void *temp_s0_5;
    void *var_s0;

    var_a1 = arg1;
    temp_v0 = (*(u32 *)((u8 *)(arg0) + 0x14));
    temp_t6 = (*(s32 *)((u8 *)(arg0) + 0x1C)) * 2;
    temp_t1 = temp_v0 + temp_t6;
    if (var_a1 < temp_v0) {
        var_a1 += temp_t6;
    }
    temp_a2 = arg3 * 2;
    temp_a3 = temp_a2 + var_a1;
    temp_s0 = arg4 + 8;
    if (temp_t1 < temp_a3) {
        (*(s32 *)((u8 *)(arg4) + 0)) = 0x08000000;
        temp_t3 = ((s32) (temp_t1 - var_a1) >> 1) * 2;
        temp_s0_2 = arg4 + 8;
        (*(s32 *)((u8 *)(arg4) + 4)) = (s32) ((arg2 << 0x10) | (temp_t3 & 0xFFFF));
        (*(s32 *)((u8 *)(arg4) + 8)) = 0x06000000;
        sp44 = temp_s0_2;
        sp24 = temp_t3;
        sp4C = temp_t1;
        sp28 = temp_a3;
        sp2C = temp_a2;
        temp_s0_3 = temp_s0_2 + 8;
        (*(u32 *)((u8 *)(temp_s0_2) + 4)) = osVirtualToPhysical((void *) var_a1);
        (*(s32 *)((u8 *)(temp_s0_2) + 8)) = 0x08000000;
        temp_s0_4 = temp_s0_3 + 8;
        (*(s32 *)((u8 *)(temp_s0_3) + 4)) = (s32) (((temp_t3 + arg2) << 0x10) | ((((s32) (temp_a3 - temp_t1) >> 1) * 2) & 0xFFFF));
        (*(s32 *)((u8 *)(temp_s0_3) + 8)) = 0x06000000;
        sp3C = temp_s0_4;
        temp_s0_5 = temp_s0_4 + 8;
        (*(u32 *)((u8 *)(temp_s0_4) + 4)) = osVirtualToPhysical((void *) (*(u32 *)((u8 *)(arg0) + 0x14)));
        (*(s32 *)((u8 *)(temp_s0_5) + 4)) = (s32) (temp_a2 & 0xFFFF);
        (*(s32 *)((u8 *)(temp_s0_4) + 8)) = 0x08000000;
        var_s0 = temp_s0_5 + 8;
    } else {
        (*(s32 *)((u8 *)(arg4) + 0)) = 0x08000000;
        (*(s32 *)((u8 *)(arg4) + 4)) = (s32) ((arg2 << 0x10) | (temp_a2 & 0xFFFF));
        (*(s32 *)((u8 *)(arg4) + 8)) = 0x06000000;
        sp30 = temp_s0;
        var_s0 = temp_s0 + 8;
        (*(u32 *)((u8 *)(temp_s0) + 4)) = osVirtualToPhysical((void *) var_a1);
    }
    return var_s0;
}
#else
INCLUDE_ASM("span_1000", func_80120910);
#endif
#ifdef NON_MATCHING
void *func_80120A98(void *arg0, u32 arg1, s32 arg2, s32 arg3, void *arg4) {
    s32 sp24;
    u32 sp28;
    s32 sp2C;
    void *sp34;
    void *sp3C;
    void *sp44;
    u32 sp4C;
    s32 temp_a2;
    s32 temp_t6;
    s32 temp_t6_2;
    u32 temp_a3;
    u32 temp_a3_2;
    u32 temp_t1;
    u32 temp_v0;
    u32 var_a1;
    u32 var_a3;
    void *temp_s0;
    void *temp_s0_2;
    void *temp_s0_3;
    void *temp_s0_4;
    void *var_s0;

    var_a1 = arg1;
    temp_v0 = (*(u32 *)((u8 *)(arg0) + 0x14));
    temp_t6 = (*(s32 *)((u8 *)(arg0) + 0x1C)) * 2;
    temp_t1 = temp_v0 + temp_t6;
    if (var_a1 < temp_v0) {
        var_a1 += temp_t6;
    }
    temp_a2 = arg3 * 2;
    temp_a3 = temp_a2 + var_a1;
    temp_s0 = arg4 + 8;
    if (temp_t1 < temp_a3) {
        temp_t6_2 = ((s32) (temp_t1 - var_a1) >> 1) * 2;
        (*(s32 *)((u8 *)(arg4) + 0)) = (s32) ((arg2 & 0xFFFF) | 0x08000000);
        temp_s0_2 = arg4 + 8;
        (*(u32 *)((u8 *)(arg4) + 4)) = (u32) (temp_t6_2 & 0xFFFF);
        (*(s32 *)((u8 *)(arg4) + 8)) = 0x04000000;
        sp44 = temp_s0_2;
        sp24 = temp_t6_2;
        sp4C = temp_t1;
        sp28 = temp_a3;
        sp2C = temp_a2;
        temp_s0_3 = temp_s0_2 + 8;
        (*(u32 *)((u8 *)(temp_s0_2) + 4)) = osVirtualToPhysical((void *) var_a1);
        (*(s32 *)((u8 *)(temp_s0_2) + 8)) = (s32) (((sp24 + arg2) & 0xFFFF) | 0x08000000);
        temp_s0_4 = temp_s0_3 + 8;
        (*(s32 *)((u8 *)(temp_s0_3) + 4)) = (s32) ((((s32) (temp_a3 - temp_t1) >> 1) * 2) & 0xFFFF);
        (*(s32 *)((u8 *)(temp_s0_3) + 8)) = 0x04000000;
        sp3C = temp_s0_4;
        var_s0 = temp_s0_4 + 8;
        (*(u32 *)((u8 *)(temp_s0_4) + 4)) = osVirtualToPhysical((void *) (*(u32 *)((u8 *)(arg0) + 0x14)));
        var_a3 = temp_a2 & 0xFFFF;
    } else {
        temp_a3_2 = temp_a2 & 0xFFFF;
        (*(u32 *)((u8 *)(arg4) + 4)) = temp_a3_2;
        (*(s32 *)((u8 *)(arg4) + 0)) = (s32) ((arg2 & 0xFFFF) | 0x08000000);
        (*(s32 *)((u8 *)(arg4) + 8)) = 0x04000000;
        sp28 = temp_a3_2;
        sp34 = temp_s0;
        var_s0 = temp_s0 + 8;
        var_a3 = temp_a3_2;
        (*(u32 *)((u8 *)(temp_s0) + 4)) = osVirtualToPhysical((void *) var_a1);
    }
    (*(s32 *)((u8 *)(var_s0) + 0)) = 0x08000000;
    (*(u32 *)((u8 *)(var_s0) + 4)) = var_a3;
    return var_s0 + 8;
}
#else
INCLUDE_ASM("span_1000", func_80120A98);
#endif
#ifdef NON_MATCHING
typedef struct DelayResampler {
    u8 reserved00[0x14];
    void *state;
    u8 reserved18[8];
    f32 fraction;
    s32 flags;
} DelayResampler;

typedef struct DelayTap {
    s32 input, output;
    s16 feedForward, feedback, gain, reserved0E;
    f32 rate, phase;
    s32 offset;
    f32 depth;
    s16 *filter;
    DelayResampler *resampler;
} DelayTap;

void *func_80120C24(void *delay, DelayTap *tap, s32 destination, s32 count, void *commands) {
    u32 base = ((u32 *)delay)[6];
    f32 ratio, samples;
    s32 length, consumed, skip;
    u32 address;
    u32 *cmd;

    if (!tap->resampler) {
        return func_80120A98(delay, base - tap->output * 2, destination, count, commands);
    }
    length = tap->output - tap->input;
    ratio = 1.0 - (s32)(func_801207B0(tap, count) / length * 32768.0f) / 32768.0f;
    samples = tap->resampler->fraction + ratio * count;
    consumed = (s32)samples;
    tap->resampler->fraction = samples - consumed;
    address = base - (tap->output - tap->offset) * 2;
    skip = (address & 7) >> 1;
    cmd = func_80120A98(delay, address - skip * 2, 0x280, consumed + skip, commands);
    *cmd++ = 0x08000000 | (0x280 + skip * 2);
    *cmd++ = ((u32)destination << 16) | ((count * 2) & 0xFFFF);
    *cmd++ = 0x05000000 | ((u32)(tap->resampler->flags & 255) << 16) |
        ((s32)(ratio * 32768.0f) & 0xFFFF);
    *cmd++ = osVirtualToPhysical(tap->resampler->state);
    tap->resampler->flags = 0;
    tap->offset += consumed - count;
    return cmd;
}
#else
INCLUDE_ASM("span_1000", func_80120C24);
#endif
#ifdef NON_MATCHING
#include "sdk/audio_filters.h"

typedef struct DelayLine {
    AudioSource *input;
    u8 reserved04[16];
    u32 start, cursor;
    s32 length;
    DelayTap *taps;
    u8 count;
} DelayLine;

void func_8011E6B0(void *);

s32 func_80120E48(DelayLine *line, s32 parameter, s32 *value) {
    s32 index = parameter - 2;
    DelayTap *tap = &line->taps[index / 8];
    f32 frequency;

    switch (index & 7) {
    case 0: tap->input = *value & ~7; break;
    case 1: tap->output = *value & ~7; break;
    case 2: tap->feedback = *value; break;
    case 3: tap->feedForward = *value; break;
    case 4: tap->gain = *value; break;
    case 5:
        frequency = (f32)*value / 1000.0f;
        tap->rate = (2.0 * frequency) / *(s32 *)(D_80145E10 + 0x44);
        break;
    case 6:
        tap->depth = (u32)(tap->output - tap->input) * ((f32)*value / D_auto_80075E90);
        break;
    case 7:
        if (tap->filter) {
            tap->filter[0] = *value;
            func_8011E6B0(tap->filter);
        }
        break;
    }
    return 0;
}
#else
INCLUDE_ASM("span_1000", func_80120E48);
#endif
#ifdef NON_MATCHING
#include "sdk/audio_filters.h"

s32 func_801210A4(FilterState *filter, s32 parameter, void *value) {
    if (parameter == 1) {
        filter->input = value;
    }
    return 0;
}
#else
INCLUDE_ASM("span_1000", func_801210A4);
#endif
#ifdef NON_MATCHING
static u32 *delayMix(u32 *cmd, s16 gain, u32 source, u32 destination) {
    *cmd++ = 0x0C000000 | (u16)gain;
    *cmd++ = (source << 16) | destination;
    return cmd;
}

void *func_801210BC(DelayLine *line, s32 buffer, s32 count, s32 offset, Acmd *commands) {
    u32 *cmd;
    u32 input, output, previous = 0;
    u32 source = 0, destination = 0x140, swap;
    s32 i;
    DelayTap *tap;

    cmd = (u32 *)line->input->pull(line->input, buffer, count, offset, commands);
    *cmd++ = 0x08000000;
    *cmd++ = (u16)(count * 2);
    cmd = delayMix(cmd, -9597, 0x6C0, 0x6C0);
    cmd = delayMix(cmd, 0x5A82, 0x800, 0x6C0);
    cmd = func_80120910(line, line->cursor, 0x6C0, count, cmd);
    *cmd++ = 0x02000800;
    *cmd++ = count * 2;
    for (i = 0; i < line->count; i++) {
        tap = &line->taps[i];
        input = line->cursor - tap->input * 2;
        output = line->cursor - tap->output * 2;
        if (input == previous) {
            swap = source;
            source = destination;
            destination = swap;
        } else {
            cmd = func_80120A98(line, input, source, count, cmd);
        }
        cmd = func_80120C24(line, tap, destination, count, cmd);
        if (tap->feedForward) {
            cmd = delayMix(cmd, tap->feedForward, source, destination);
            if (!tap->resampler && !tap->filter) {
                cmd = func_80120910(line, output, destination, count, cmd);
            }
        }
        if (tap->feedback) {
            cmd = delayMix(cmd, tap->feedback, destination, source);
            cmd = func_80120910(line, input, source, count, cmd);
        }
        if (tap->filter) cmd = func_80120858(tap->filter, destination, count, cmd);
        if (!tap->resampler) cmd = func_80120910(line, output, destination, count, cmd);
        if (tap->gain) cmd = delayMix(cmd, tap->gain, destination, 0x800);
        previous = line->cursor + tap->output * 2;
    }
    line->cursor += count * 2;
    if (line->cursor > line->start + line->length * 2) {
        line->cursor -= line->length * 2;
    }
    *cmd++ = 0x0A000800;
    *cmd++ = 0x06C00000 | (u16)(count * 2);
    return cmd;
}
#else
INCLUDE_ASM("span_1000", func_801210BC);
#endif
