#ifndef SDK_VOICE_LISTS_H
#define SDK_VOICE_LISTS_H

#include <ultra64.h>

#include "sdk/audio_links.h"

typedef struct UpdatePool {
    u8 reserved[0x2C];
    s32 *free;
} UpdatePool;

void audioVoiceMoveToLameList(s32 base, struct ListNode *entry);
void audioReclaimLameList(void *driver);
void updatePoolFree(s32 *entry);
s32 *audioAllocateUpdate(void);

#endif
