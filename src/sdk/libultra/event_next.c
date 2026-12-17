#include "ultra64.h"
#include "sdk/voice_lists.h"
#include "sdk/libultra.h"
#include "game/mapped_calls.h"

typedef struct Record8011B730A {
    u8 reserved00[0x8];
    void *value08;
} Record8011B730A;

typedef struct Record8011B730B {
    u8 reserved00[0x8];
    s32 value08;
} Record8011B730B;

s32 func_8011B730(void *arg0, s16 *arg1) {
    Record8011B730A *arg0Record = arg0;
    s32 delta;
    s32 mask;
    s32 result;
    u8 *node;

    mask = osSetIntMask(1);
    node = arg0Record->value08;
    if (node != NULL) {
        audioUnlinkNode((ListNode *)node);
        audioCopyBytes(node + 0xC, arg1, 0x10);
        audioLinkNode((ListNode *)node, arg0);
        delta = ((Record8011B730B *)node)->value08;
    } else {
        *arg1 = -1;
        delta = 0;
    }
    result = delta;
    osSetIntMask(mask);
    return result;
}
