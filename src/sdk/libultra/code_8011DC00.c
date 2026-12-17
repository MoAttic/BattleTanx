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

#ifdef NON_MATCHING
extern f64 D_80075DA8;

typedef struct SynthClient {
    struct SynthClient *next;
    void *previous;
    s32 (*handler)(struct SynthClient *);
    void *data;
    s32 deadline;
} SynthClient;

typedef struct SynthDriver {
    SynthClient *clients;
    u8 reserved04[0x18];
    s32 deadline, current;
    u8 reserved24[0x14];
    AudioSource *output;
    s32 voices, channels, rate, blockSize;
} SynthDriver;

u64 *func_8011DD48(u64 *commandList, s32 *commandCount, u32 outputBuffer, s16 samples) {
    SynthDriver *driver = (SynthDriver *)D_80145E10;
    SynthClient *client, *next;
    AudioSource *output;
    Acmd *cmd = (Acmd *)commandList;
    s32 remaining = samples;
    s32 delta, duration, count;
    s16 offset = 0;

    if (!driver->clients) {
        *commandCount = 0;
        return commandList;
    }
    for (;;) {
        delta = 0x7FFFFFFF;
        next = driver->clients;
        for (client = driver->clients; client; client = client->next) {
            if (client->deadline - driver->current < delta) {
                next = client;
                delta = client->deadline - driver->current;
            }
        }
        driver->deadline = next->deadline & ~15;
        if (delta >= remaining) {
            break;
        }
        duration = next->handler(next);
        next->deadline += (s32)(f32)(((f32)duration * driver->rate) / D_80075DA8 + 0.5);
    }
    while (remaining > 0) {
        count = remaining < driver->blockSize ? remaining : driver->blockSize;
        aSegment(cmd++, 0, 0);
        output = driver->output;
        output->setParameter(output, 6, (void *)outputBuffer);
        cmd = output->pull(output, (s32)&offset, count, driver->current, cmd);
        remaining -= count;
        outputBuffer += count * 4;
        driver->current += count;
    }
    *commandCount = (u64 *)cmd - commandList;
    func_8011DC98(driver);
    return (u64 *)cmd;
}
#else
INCLUDE_ASM("span_1000", func_8011DD48);
#endif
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
