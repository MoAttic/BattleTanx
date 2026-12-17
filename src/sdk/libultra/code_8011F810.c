#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/audio_filters.h"
#include <PR/libaudio.h>

typedef struct Decoder {
    AudioSource source;
    u8 reserved0C[12];
    void *history;
    u32 start, end, count;
    ALWaveTable *wave;
    s32 bookSize;
    u8 reserved30[8];
    s32 position, partial, first;
    u8 *cursor;
} Decoder;

void func_8011B830(u8 *, void *, s32);
Acmd *func_8011FEBC(AudioSource *, s32, s32, s32, Acmd *);
Acmd *func_8011F9E4(AudioSource *, s32, s32, s32, Acmd *);

void func_8011F810(Decoder *decoder, s32 parameter, ALWaveTable *wave) {
    ALADPCMBook *book;
    ALADPCMloop *loop;

    if (parameter == 5) {
        decoder->wave = wave;
        decoder->position = 0;
        decoder->cursor = wave->base;
        if (wave->type == 0) {
            decoder->source.pull = func_8011FEBC;
            wave->len = wave->len / 9 * 9;
            book = wave->waveInfo.adpcmWave.book;
            decoder->bookSize = book->order * 16 * book->npredictors;
        } else if (wave->type == 1) {
            decoder->source.pull = func_8011F9E4;
        } else {
            return;
        }
        loop = wave->waveInfo.adpcmWave.loop;
        if (loop) {
            decoder->start = loop->start;
            decoder->end = loop->end;
            decoder->count = loop->count;
            if (wave->type == 0) {
                func_8011B830((u8 *)loop->state, decoder->history, 32);
            }
        } else {
            decoder->start = decoder->end = decoder->count = 0;
        }
    } else if (parameter == 4) {
        decoder->partial = decoder->position = 0;
        decoder->first = 1;
        wave = decoder->wave;
        if (wave) {
            decoder->cursor = wave->base;
            if (wave->type <= 1 && wave->waveInfo.adpcmWave.loop) {
                decoder->count = wave->waveInfo.adpcmWave.loop->count;
            }
        }
    }
}
#else
INCLUDE_ASM("span_1000", func_8011F810);
#endif
INCLUDE_ASM("span_1000", func_8011F9E4);
