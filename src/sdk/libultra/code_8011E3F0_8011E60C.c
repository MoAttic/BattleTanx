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
#include "game/mapped_calls.h"
#include "sdk/libultra.h"
#include "span_1000/code_8007963C.h"

typedef struct Record8011E60CA {
    u8 reserved00[0x14];
    s32 value14;
    s16 value18;
    s16 value1A;
    s16 value1C;
    s16 value1E;
    s16 value20;
    s16 value22;
    s16 value24;
    s16 value26;
    s16 value28;
    u8 reserved2A[0x4];
    s16 value2E;
    s32 value30;
    s32 value34;
    s32 value38;
    s32 value3C;
    s32 value40;
    s32 value44;
    s32 value48;
} Record8011E60CA;

void func_8011E60C(void *arg0, s32 arg1) {
    Record8011E60CA *arg0Record = arg0;
    func_8011F7F0((struct CallbackRecord *)arg0, &func_8011F29C, &func_8011ECA4, 4);
    arg0Record->value14 = audioHeapAllocate(0, 0, arg1, 1, 0x50);
    arg0Record->value38 = 1;
    arg0Record->value48 = 0;
    arg0Record->value1A = 1;
    arg0Record->value28 = 1;
    arg0Record->value2E = 1;
    arg0Record->value1C = 1;
    arg0Record->value1E = 1;
    arg0Record->value20 = 0;
    arg0Record->value22 = 0;
    arg0Record->value26 = 1;
    arg0Record->value24 = 0;
    arg0Record->value30 = 0;
    arg0Record->value34 = 0;
    arg0Record->value18 = 0;
    arg0Record->value3C = 0;
    arg0Record->value40 = 0;
    arg0Record->value44 = 0;
}
#else
INCLUDE_ASM("span_1000", func_8011E60C);
#endif

#ifdef NON_MATCHING
void func_8011E6B0(void *arg0) {
    f64 temp_f2;
    f64 var_f0;
    s32 temp_v1;
    s32 var_a1;
    s32 var_a1_2;
    void *var_a2;
    void *var_a2_2;

    temp_v1 = (s32) ((*(s16 *)((u8 *)(arg0) + 0)) << 0xE) >> 0xF;
    (*(s16 *)((u8 *)(arg0) + 2)) = (s16) (0x4000 - (s16) temp_v1);
    (*(s32 *)((u8 *)(arg0) + 0x2C)) = 1;
    var_a1 = 0;
    var_a2 = arg0;
    do {
        var_a1 += 1;
        var_a2 += 2;
        (*(s16 *)((u8 *)(var_a2) + 6)) = 0;
    } while (var_a1 < 8);
    var_a1_2 = var_a1 + 1;
    (*(s16 *)((u8 *)(var_a2) + 8)) = (s16) temp_v1;
    temp_f2 = (f64) (s16) temp_v1 / 16384.0;
    var_a2_2 = var_a2 + 2;
    var_f0 = temp_f2;
    if (var_a1_2 < 0x10) {
        do {
            var_f0 *= temp_f2;
            var_a1_2 += 1;
            var_a2_2 += 2;
            (*(s16 *)((u8 *)(var_a2_2) + 6)) = (s16) (s32) (var_f0 * 16384.0);
        } while (var_a1_2 < 0x10);
    }
}
#else
INCLUDE_ASM("span_1000", func_8011E6B0);
#endif
#ifdef NON_MATCHING
#include "sdk/audio_data.h"

#include "sdk/delay_line.h"

void func_8011E750(FilterState *filter, void *config, void *heap) {
    DelayLine *line = (DelayLine *)filter;
    s32 *preset;
    s16 *samples;
    u32 i;
    s32 sampleRate = *(s32 *)((u8 *)config + 0x18);

    func_8011F7F0((struct CallbackRecord *)filter, NULL, func_801210A4, 5);
    line->pull = func_801210BC;
    line->setParameter = func_80120E48;
    switch (*((u8 *)config + 0x1C)) {
    case 1: preset = D_80145E20; break;
    case 2: preset = D_auto_80145E88; break;
    case 3: preset = D_auto_80145F38; break;
    case 4: preset = D_auto_80145F60; break;
    case 5: preset = D_auto_80145F10; break;
    case 6: preset = *(s32 **)((u8 *)config + 0x20); break;
    default: preset = D_auto_80145F88; break;
    }

    line->count = *preset++;
    line->length = *preset++;
    line->taps = (DelayTap *)audioHeapAllocate(0, 0, heap, line->count, sizeof(DelayTap));
    samples = (s16 *)audioHeapAllocate(0, 0, heap, line->length, sizeof(s16));
    line->start = line->cursor = (u32)samples;
    for (i = 0; i < (u32)line->length; i++) {
        samples[i] = 0;
    }
    for (i = 0; i < line->count; i++) {
        DelayTap *tap = &line->taps[i];
        s32 frequency, depth, cutoff;

        tap->input = *preset++;
        tap->output = *preset++;
        tap->feedback = *preset++;
        tap->feedForward = *preset++;
        tap->gain = *preset++;
        frequency = *preset++;
        depth = *preset++;
        cutoff = *preset++;
        if (frequency) {
            tap->rate = 2.0 * (frequency / 1000.0f) / sampleRate;
            tap->phase = 1.0f;
            tap->offset = 0;
            tap->depth = ((f32)depth / D_auto_80075DC8) * (u32)(tap->output - tap->input);
            tap->resampler = (DelayResampler *)audioHeapAllocate(0, 0, heap, 1, 0x34);
            tap->resampler->state = (void *)audioHeapAllocate(0, 0, heap, 1, 0x20);
            tap->resampler->fraction = 0.0f;
            tap->resampler->flags = 1;
        } else {
            tap->resampler = NULL;
        }
        if (cutoff) {
            tap->filter = (s16 *)audioHeapAllocate(0, 0, heap, 1, 0x30);
            *(void **)(tap->filter + 20) = (void *)audioHeapAllocate(0, 0, heap, 1, 8);
            tap->filter[0] = cutoff;
            func_8011E6B0(tap->filter);
        } else {
            tap->filter = NULL;
        }
    }
}
#else
INCLUDE_ASM("span_1000", func_8011E750);
#endif
