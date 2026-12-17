#include "include_asm.h"

#include "shared/bt_span_1000_code_8011DC00.h"

              /* size 0x0 */

void func_8011DC00(void) {

}

#ifdef NON_MATCHING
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
    return (s32) (f32) (((f64) ((f32) arg1 * (f32) arg0Record->value44) / D_80075DA0) + 0.5) & ~0xF;
}
#else
INCLUDE_ASM("span_1000", audioDurationToSamples);
#endif

#ifdef NON_MATCHING
#include "sdk/libultra.h"
#include <ultra64.h>
void func_8011C150(ListNode *node);
void func_8011DC60(s32 arg0, ListNode *arg1) {
    func_8011C150(arg1);
    func_8011C180(arg1, arg0 + 0x14);
}
#else
INCLUDE_ASM("span_1000", func_8011DC60);
#endif

#ifdef NON_MATCHING
typedef struct Record8011DC98A {
    u8 reserved00[0x14];
    s32 value14;
} Record8011DC98A;

void func_8011DC98(void *arg0) {
    Record8011DC98A *arg0Record = arg0;
    s32 var_s0;

    var_s0 = arg0Record->value14;
    if (var_s0 != 0) {
        do {
            func_8011C150(var_s0);
            func_8011C180(var_s0, arg0 + 4);
            var_s0 = arg0Record->value14;
        } while (var_s0 != 0);
    }
}
#else
INCLUDE_ASM("span_1000", func_8011DC98);
#endif

#ifdef NON_MATCHING
typedef struct Record8011DCF8A {
    u8 reserved00[0x2C];
    s32 *value2C;
} Record8011DCF8A;

void func_8011DCF8(s32 *arg0) {
    *arg0 = ((Record8011DCF8A *)D_80145E10)->value2C;
    ((Record8011DCF8A *)D_80145E10)->value2C = arg0;
}
#else
INCLUDE_ASM("span_1000", func_8011DCF8);
#endif

#ifdef NON_MATCHING
typedef struct Record8011DD10A {
    u8 reserved00[0x2C];
    s32 *value2C;
} Record8011DD10A;

s32 *func_8011DD10(void) {
    s32 *temp_a0;
    s32 *var_v1;

    var_v1 = NULL;
    temp_a0 = ((Record8011DD10A *)D_80145E10)->value2C;
    if (temp_a0 != NULL) {
        var_v1 = temp_a0;
        ((Record8011DD10A *)D_80145E10)->value2C = (s32 *) *temp_a0;
        *temp_a0 = NULL;
    }
    return var_v1;
}
#else
INCLUDE_ASM("span_1000", func_8011DD10);
#endif

#include "shared/bt_span_1000_code_8011DC00.h"

              /* size 0x0 */

void func_8011DD40(void) {

}

INCLUDE_ASM("span_1000", func_8011DD48);
INCLUDE_ASM("span_1000", func_8011DFE0);

#ifdef NON_MATCHING
s32 audioAuxAddSource(AudioBufferList *list, s32 parameter, void *buffer) {
    if (parameter == 2) {
        list->buffers[list->count++] = buffer;
    }
    return 0;
}
#else
INCLUDE_ASM("span_1000", audioAuxAddSource);
#endif

#ifdef NON_MATCHING
Acmd *audioAuxPull(AudioBufferList *list, s32 offset, s32 samples, s32 time, Acmd *commands) {
    void **buffers = list->buffers;
    s32 i;

    aClearBuffer(commands++, AUX_LEFT, samples * 2);
    aClearBuffer(commands++, AUX_RIGHT, samples * 2);
    for (i = 0; i < list->count; i++) {
        AudioSource *source = buffers[i];

        commands = source->pull(source, offset, samples, time, commands);
    }
    return commands;
}
#else
INCLUDE_ASM("span_1000", audioAuxPull);
#endif
