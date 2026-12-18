#include <ultra64.h>
#include "sdk/libultra.h"
#include "sdk/voice_lists.h"

void audioVoiceMoveToLameList(s32 base, struct ListNode *entry) {
    AlSynth *synth = (AlSynth *)base;

    audioUnlinkNode(entry);
    audioLinkNode(entry, (ListNode *)&synth->pLameList);
}

void audioReclaimLameList(void *driver) {
    AlSynth *synth = driver;
    struct ListNode *entry;

    while ((entry = (ListNode *)synth->pLameList.next) != NULL) {
        audioUnlinkNode(entry);
        audioLinkNode(entry, (ListNode *)&synth->pFreeList);
    }
}

void updatePoolFree(s32 *entry) {
    UpdatePool *pool = (UpdatePool *)audioSynthDriver;

    *entry = (s32)pool->free;
    pool->free = entry;
}

s32 *audioAllocateUpdate(void) {
    UpdatePool *pool = (UpdatePool *)audioSynthDriver;
    s32 *result = NULL;
    s32 *entry = pool->free;

    if (entry) {
        result = entry;
        pool->free = (s32 *)*entry;
        *entry = 0;
    }
    return result;
}
