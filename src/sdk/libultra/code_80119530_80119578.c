#include "include_asm.h"

#ifdef NON_MATCHING
#include <ultra64.h>
#include "game/mapped_data.h"

#include "sdk/audio_filters.h"

u32 sequenceReadVarLen(SequenceCursor *sequence) {
    u32 value = 0;
    u8 byte;

    do {
        byte = *sequence->cursor++;
        value = (value << 7) + (byte & 0x7F);
    } while (byte & 0x80);
    return value;
}
#else
INCLUDE_ASM("span_1000", sequenceReadVarLen);
#endif
INCLUDE_ASM("span_1000", func_801195C4);
INCLUDE_ASM("span_1000", func_80119748);
INCLUDE_ASM("span_1000", func_80119868);

#ifdef NON_MATCHING
typedef struct Record8011994CA {
    u8 reserved00[0x18];
    s16 value18;
} Record8011994CA;

f32 func_8011994C(void *arg0, s32 arg1, s32 arg2) {
    Record8011994CA *arg0Record = arg0;
    f32 var_f10;

    var_f10 = (f32) arg2;
    if (arg2 < 0) {
        var_f10 += 4294967296.0f;
    }
    return (f32) ((f64) ((f32) arg1 * var_f10) / ((f64) (f32) arg0Record->value18 * D_80075A38));
}
#else
INCLUDE_ASM("span_1000", func_8011994C);
#endif


#ifdef NON_MATCHING
s32 sequencePeekDelta(SequenceCursor *sequence, u32 *delta) {
    u8 *saved = sequence->cursor;

    if (saved >= sequence->start + sequence->length) {
        return 0;
    }
    *delta = sequenceReadVarLen(sequence);
    sequence->cursor = saved;
    return 1;
}
#else
INCLUDE_ASM("span_1000", sequencePeekDelta);
#endif
#ifdef NON_MATCHING
u32 sequenceReadWord(SequenceCursor *sequence) {
    u32 value = (u32)*sequence->cursor++ << 24;

    value |= (u32)*sequence->cursor++ << 16;
    value |= (u32)*sequence->cursor++ << 8;
    return value | *sequence->cursor++;
}
#else
INCLUDE_ASM("span_1000", sequenceReadWord);
#endif
#ifdef NON_MATCHING
#include "sdk/audio_filters.h"

s16 func_80119A48(SequenceCursor *sequence) {
    u16 high = *sequence->cursor++;

    return (high << 8) | *sequence->cursor++;
}
#else
INCLUDE_ASM("span_1000", func_80119A48);
#endif
INCLUDE_ASM("span_1000", func_80119A78);
#ifdef NON_MATCHING
s32 func_80119B50(SequenceCursor *sequence) {
    return sequence->division;
}
#else
INCLUDE_ASM("span_1000", func_80119B50);
#endif
