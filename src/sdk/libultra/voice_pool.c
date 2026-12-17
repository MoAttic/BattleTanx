#include "sdk/voice_pool.h"
#include "sdk/voice_lists.h"

s32 audioSelectVoice(AlSynth *synth, AudioVoice **result, s16 priority) {
    AudioVoice *voice;
    AlLink *retired;
    s32 stolen = 0;

    retired = &synth->pLameList;
    if ((voice = (AudioVoice *)retired->next) != NULL) {
        *result = voice;
        audioUnlinkNode((struct ListNode *)voice);
        audioLinkNode((struct ListNode *)voice, (struct ListNode *)&synth->pAllocList);
    } else if ((voice = (AudioVoice *)synth->pFreeList.next) != NULL) {
        *result = voice;
        audioUnlinkNode((struct ListNode *)voice);
        audioLinkNode((struct ListNode *)voice, (struct ListNode *)&synth->pAllocList);
    } else {
        for (voice = (AudioVoice *)synth->pAllocList.next; voice; voice = (AudioVoice *)voice->node.next) {
            if (priority >= voice->owner->priority && !voice->offset) {
                *result = voice;
                priority = voice->owner->priority;
                stolen = 1;
            }
        }
    }
    return stolen;
}
