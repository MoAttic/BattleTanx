#ifndef SDK_DELAY_LINE_H
#define SDK_DELAY_LINE_H

#include "sdk/audio_filters.h"

f32 func_801207B0(void *tap, s32 count);
void func_8011E6B0(void *filter);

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

typedef struct DelayLine {
    AudioSource *input;
    void *(*pull)(struct DelayLine *, s32, s32, s32, Acmd *);
    u8 reserved08[12];
    u32 start, cursor;
    s32 length;
    DelayTap *taps;
    u8 count;
    u8 reserved25[3];
    s32 (*setParameter)(struct DelayLine *, s32, s32 *);
} DelayLine;

void *func_80120858(void *filter, s32 destination, s32 count, void *commands);
void *func_80120910(void *line, u32 address, s32 source, s32 count, void *commands);
void *func_80120A98(void *line, u32 address, s32 destination, s32 count, void *commands);
void *func_80120C24(void *line, DelayTap *tap, s32 destination, s32 count, void *commands);
s32 func_80120E48(DelayLine *line, s32 parameter, s32 *value);
void *func_801210BC(DelayLine *line, s32 buffer, s32 count, s32 offset, Acmd *commands);

#endif
