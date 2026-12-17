#include "sdk/filter_taps.h"
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "include_asm.h"

#ifdef NON_MATCHING
void audioSetFilterTaps(DelayFilter *filter) {
    s16 cutoff = filter->cutoff;
    s32 scaled = cutoff * 16384;
    s16 pole = scaled >> 15;
    s32 i;
    f64 ratio, power;

    filter->gain = 0x4000 - pole;
    filter->flags = 1;
    for (i = 0; i < 8; i++) {
        filter->coefficients[i] = 0;
    }
    filter->coefficients[i++] = pole;
    ratio = pole / 16384.0;
    power = ratio;
    for (; i < 16; i++) {
        power *= ratio;
        filter->coefficients[i] = (s32)(power * 16384.0);
    }
}

#include "sdk/audio_data.h"

#include "sdk/delay_line.h"

void func_8011E750(FilterState *filter, void *config, void *heap) {
    DelayLine *line = (DelayLine *)filter;
    s32 *preset;
    s16 *samples;
    u32 i;
    AlSynConfig *settings = config;
    s32 sampleRate = settings->outputRate;

    func_8011F7F0((struct CallbackRecord *)filter, NULL, func_801210A4, 5);
    line->pull = func_801210BC;
    line->setParameter = func_80120E48;
    switch (settings->fxType) {
    case 1: preset = D_80145E20; break;
    case 2: preset = D_auto_80145E88; break;
    case 3: preset = D_auto_80145F38; break;
    case 4: preset = D_auto_80145F60; break;
    case 5: preset = D_auto_80145F10; break;
    case 6: preset = settings->params; break;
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
            tap->filter = (DelayFilter *)audioHeapAllocate(0, 0, heap, 1, sizeof(DelayFilter));
            tap->filter->state = (void *)audioHeapAllocate(0, 0, heap, 1, 8);
            tap->filter->cutoff = cutoff;
            audioSetFilterTaps(tap->filter);
        } else {
            tap->filter = NULL;
        }
    }
}
#else
INCLUDE_ASM("span_1000", audioSetFilterTaps);
INCLUDE_ASM("span_1000", func_8011E750);
#endif
