#include "sdk/audio_calls.h"
#include "include_asm.h"

#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "shared/bt_span_1000_code_80119530.h"
#include "game/sys_8011c210.h"
#include <ultra64.h>

typedef struct Record8011A0BCA {
    u8 reserved00[0x8];
    u8 value08;
    u8 value09;
} Record8011A0BCA;

typedef struct Record8011A0BCB {
    u8 reserved00[0x18];
    void *value18;
    u8 reserved1C[0x8];
    s32 value24;
} Record8011A0BCB;

typedef struct Record8011A0BCC {
    u8 reserved00[0x7];
    u8 value07;
    u8 value08;
    u8 value09;
} Record8011A0BCC;

typedef struct Record8011A0BCD {
    u8 reserved00[0x14];
    f32 value14;
} Record8011A0BCD;

void sequenceHandleTempoEvent(void *arg0, void *arg1) {
    Record8011A0BCA *arg0Record = arg0;
    Record8011A0BCB *arg1Record = arg1;
    Record8011A0BCD *temp_a2;
    Record8011A0BCC *temp_v0;

    if ((arg0Record->value08 == 0xFF) && (temp_v0 = (Record8011A0BCC *)((u8 *)arg0 + 4), (arg0Record->value09 == 0x51))) {
        temp_a2 = arg1Record->value18;
        if (temp_a2 != NULL) {
            arg1Record->value24 = (s32) ((f32) ((temp_v0->value07 << 0x10) | (temp_v0->value08 << 8) | temp_v0->value09) * temp_a2->value14);
            return;
        }
        arg1Record->value24 = 0x1E8;
    }
}
#else
INCLUDE_ASM("span_1000", sequenceHandleTempoEvent);
#endif
