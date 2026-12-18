#include "shared/bt_span_1000_code_8011dc00.h"

void noopStub8011DC00(void) {
}

#include <ultra64.h>
#include "game/mapped_data.h"
#include "game/sys_80076000.h"
#include "sdk/libultra.h"

typedef struct Record8011DC08A {
    u8 reserved00[0x44];
    s32 value44;
} Record8011DC08A;

s32 audioDurationToSamples(void *arg0, s32 arg1) {
    Record8011DC08A *arg0Record = arg0;
    f32 samples = (((f64) ((f32) arg1 * (f32) arg0Record->value44) / D_80075DA0) + 0.5);

    return (s32)samples & ~0xF;
}
