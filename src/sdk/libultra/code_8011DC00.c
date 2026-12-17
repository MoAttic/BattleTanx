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
#ifdef NON_MATCHING
s32 *audioHeapAllocate(s32, s32, s32, s32, s32);
s32 func_8011E3F0(s32 *);
s32 func_8011E434(s32 *, s32 *, s32);
s32 func_8011E488(s32 *, s32 *, s32);
s32 func_8011E4DC(s32 *, s32);
s32 func_8011E564(s32 *, s32, s32);
s32 func_8011E60C(s32 *, s32);
s32 func_8011ECA4(s32 *, s32, s32 *);
s32 func_8011F810(s32 *, s32, s32);
s32 func_801214C0(void *, s32, void *, s32);

void func_8011DFE0(void *arg0, void *arg1) {
    void *sp48;
    s32 *sp5C;
    s32 *temp_v0;
    s32 *temp_v0_2;
    s32 *temp_v0_3;
    s32 *var_s0;
    s32 *var_s1;
    s32 *var_s2;
    s32 *var_s3;
    s32 *var_v1;
    s32 temp_s7;
    s32 var_s4;

    temp_s7 = (*(s32 *)((u8 *)(arg1) + 0x14));
    (*(s32 *)((u8 *)(arg0) + 0)) = 0;
    (*(s32 *)((u8 *)(arg0) + 0x20)) = 0;
    (*(s32 *)((u8 *)(arg0) + 0x1C)) = 0;
    (*(s32 *)((u8 *)(arg0) + 0x3C)) = (s32) (*(s32 *)((u8 *)(arg1) + 4));
    (*(s32 *)((u8 *)(arg0) + 0x48)) = 0xA0;
    (*(s32 *)((u8 *)(arg0) + 0x44)) = (s32) (*(s32 *)((u8 *)(arg1) + 0x18));
    (*(s32 *)((u8 *)(arg0) + 0x24)) = (s32) (*(s32 *)((u8 *)(arg1) + 0x10));
    temp_v0 = audioHeapAllocate(0, 0, temp_s7, 1, 0x1C);
    sp5C = temp_v0;
    func_8011E3F0(temp_v0);
    (*(s32 **)((u8 *)(arg0) + 0x38)) = sp5C;
    (*(s32 **)((u8 *)(arg0) + 0x34)) = audioHeapAllocate(0, 0, temp_s7, 1, 0x4C);
    (*(s32 *)((u8 *)(arg0) + 0x40)) = 1;
    func_8011E488((*(s32 **)((u8 *)(arg0) + 0x34)), audioHeapAllocate(0, 0, temp_s7, (*(s32 *)((u8 *)(arg1) + 4)), 4), (*(s32 *)((u8 *)(arg1) + 4)));
    (*(s32 **)((u8 *)(arg0) + 0x30)) = audioHeapAllocate(0, 0, temp_s7, 1, 0x20);
    func_8011E434((*(s32 **)((u8 *)(arg0) + 0x30)), audioHeapAllocate(0, 0, temp_s7, (*(s32 *)((u8 *)(arg1) + 4)), 4), (*(s32 *)((u8 *)(arg1) + 4)));
    if ((*(u8 *)((u8 *)(arg1) + 0x1C)) != 0) {
        func_801214C0(arg0, 0, arg1, temp_s7);
    } else {
        func_80120360((*(s32 **)((u8 *)(arg0) + 0x30)), 2, (*(s32 **)((u8 *)(arg0) + 0x34)));
    }
    (*(s32 *)((u8 *)(arg0) + 4)) = 0;
    (*(s32 *)((u8 *)(arg0) + 8)) = 0;
    (*(s32 *)((u8 *)(arg0) + 0x14)) = 0;
    (*(s32 *)((u8 *)(arg0) + 0x18)) = 0;
    (*(s32 *)((u8 *)(arg0) + 0xC)) = 0;
    (*(s32 *)((u8 *)(arg0) + 0x10)) = 0;
    temp_v0_2 = audioHeapAllocate(0, 0, temp_s7, (*(s32 *)((u8 *)(arg1) + 4)), 0xDC);
    var_s4 = 0;
    var_s0 = temp_v0_2;
    if ((*(s32 *)((u8 *)(arg1) + 4)) > 0) {
        var_s1 = temp_v0_2 + 0x8C / sizeof(s32);
        var_s2 = temp_v0_2 + 0x58 / sizeof(s32);
        var_s3 = temp_v0_2 + 0x10 / sizeof(s32);
        sp48 = arg0 + 4;
        do {
            func_8011C180(var_s0, sp48);
            (*(s32 *)((u8 *)(var_s0) + 8)) = 0;
            func_8011E564(var_s3, (*(s32 *)((u8 *)(arg0) + 0x24)), temp_s7);
            func_8011F810(var_s3, 1, 0);
            func_8011E4DC(var_s2, temp_s7);
            resamplerSetParameter(var_s2, 1, var_s3);
            func_8011E60C(var_s1, temp_s7);
            func_8011ECA4(var_s1, 1, var_s2);
            audioAuxAddSource((*(s32 **)((u8 *)(arg0) + 0x34)), 2, var_s1);
            (*(s32 **)((u8 *)(var_s0) + 0xC)) = (s32 *) (var_s0 + 0x8C / sizeof(s32));
            var_s4 += 1;
            var_s0 += 0xDC / sizeof(s32);
            var_s1 += 0xDC / sizeof(s32);
            var_s2 += 0xDC / sizeof(s32);
            var_s3 += 0xDC / sizeof(s32);
        } while (var_s4 < (*(s32 *)((u8 *)(arg1) + 4)));
        var_s4 = 0;
    }
    func_80121400(sp5C, 1, (*(s32 **)((u8 *)(arg0) + 0x30)));
    temp_v0_3 = audioHeapAllocate(0, 0, temp_s7, (*(s32 *)((u8 *)(arg1) + 8)), 0x1C);
    (*(s32 **)((u8 *)(arg0) + 0x2C)) = NULL;
    var_v1 = temp_v0_3;
    if ((*(s32 *)((u8 *)(arg1) + 8)) > 0) {
        do {
            var_s4 += 1;
            *var_v1 = (*(s32 **)((u8 *)(arg0) + 0x2C));
            (*(s32 **)((u8 *)(arg0) + 0x2C)) = var_v1;
            var_v1 += 0x1C / sizeof(s32);
        } while (var_s4 < (*(s32 *)((u8 *)(arg1) + 8)));
    }
    (*(s32 *)((u8 *)(arg0) + 0x28)) = temp_s7;
}
#else
INCLUDE_ASM("span_1000", func_8011DFE0);
#endif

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
