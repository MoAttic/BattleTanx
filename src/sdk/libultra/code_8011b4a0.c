#include "sdk/audio_calls.h"
#include <ultra64.h>
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "game/sys_80076000.h"
#include "sdk/libultra.h"

f32 floatPowInt(s32 arg0) {
    f32 factor;
    f32 result;

    result = 1.0f;
    if (arg0 >= 0) {
        factor = D_80075C80;
    } else {
        factor = D_80075C84;
        arg0 = -arg0;
    }
    while (arg0 != 0) {
        if (arg0 & 1) {
            result *= factor;
        }
        factor *= factor;
        arg0 >>= 1;
    }
    return result;
}

typedef struct Record8011B4F0A {
    u8 reserved00[0x8];
    void *value08;
} Record8011B4F0A;

typedef struct Record8011B4F0B {
    void *value00;
    u8 reserved04[0x4];
    s32 value08;
    s16 value0C;
} Record8011B4F0B;

typedef struct Record8011B4F0C {
    u8 reserved00[0x8];
    s32 value08;
} Record8011B4F0C;

void eventListRemoveMatching(void *arg0, s16 arg1) {
    Record8011B4F0A *arg0Record = arg0;
    u8 reserved[12];
    s32 mask;
    u8 tail[4];
    Record8011B4F0C *next;
    Record8011B4F0B *event;

    mask = osSetIntMask(1);
    event = arg0Record->value08;
    if (event != NULL) {
        do {
            next = event->value00;
            if (arg1 == event->value0C) {
                if (next != NULL) {
                    next->value08 = (s32) (next->value08 + event->value08);
                }
                audioUnlinkNode(event);
                audioLinkNode(event, arg0);
            }
            event = next;
        } while (next != NULL);
    }
    osSetIntMask(mask);
}
