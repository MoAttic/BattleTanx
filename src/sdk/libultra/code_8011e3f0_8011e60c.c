#include "sdk/audio_calls.h"
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "sdk/libultra.h"
#include "span_1000/code_8007963c.h"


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

void callbackSetupSource4(void *arg0, s32 arg1) {
    Record8011E60CA *arg0Record = arg0;
    callbackRecordSetup((struct CallbackRecord *)arg0, &audioVoiceUpdateEnvelope, &callbackSourceCommand, 4);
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
