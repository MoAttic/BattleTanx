#include "ultra64.h"
#include "sdk/voice_lists.h"
#include "sdk/libultra.h"
#include "game/mapped_calls.h"

typedef struct Record8011B59CA {
    u8 reserved00[0x8];
    ListNode *value08;
} Record8011B59CA;

void eventListFlush(void *arg0) {
    Record8011B59CA *arg0Record = arg0;
    ListNode *previous;
    s32 mask;
    ListNode *node;

    mask = osSetIntMask(1);
    node = arg0Record->value08;
    if (node != NULL) {
        do {
            previous = node->prev;
            audioUnlinkNode(node);
            audioLinkNode(node, arg0);
            node = previous;
        } while (previous != NULL);
    }
    osSetIntMask(mask);
}
