#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800E9538.h"
#endif
#include "include_asm.h"

#ifdef NON_MATCHING
#include <ultra64.h>

typedef struct Record8011A17CA {
    u8 reserved00[0x64];
    void *value64;
} Record8011A17CA;

typedef struct Record8011A17CB {
    void *value00;
    u8 reserved04[0x2D];
    u8 value31;
    u8 value32;
    u8 reserved33[0x2];
    u8 value35;
} Record8011A17CB;

void *func_8011A17C(void *arg0, s32 arg1, s32 arg2) {
    Record8011A17CA *arg0Record = arg0;
    u8 temp_a0;
    Record8011A17CB *var_v1;

    var_v1 = arg0Record->value64;
    if (var_v1 != NULL) {
loop_2:
        if (((arg1 & 0xFF) == var_v1->value32) && ((arg2 & 0xFF) == var_v1->value31)) {
            temp_a0 = var_v1->value35;
            if ((temp_a0 != 3) && (temp_a0 != 4)) {
                return var_v1;
            }
        }
        var_v1 = var_v1->value00;
        if (var_v1 == NULL) {

            return NULL;
        }
        goto loop_2;
    }
    return NULL;
}
#else
INCLUDE_ASM("span_1000", func_8011A17C);
#endif

#ifdef NON_MATCHING
typedef struct Record8011A1F0A {
    u8 reserved00[0x64];
    s32 *value64;
    s32 *value68;
    s32 *value6C;
} Record8011A1F0A;

typedef struct Record8011A1F0B {
    s32 *value00;
    u8 reserved04[0x10];
    s32 *value14;
    u8 reserved18[0x19];
    s8 value31;
    s8 value32;
    s8 value33;
} Record8011A1F0B;

s32 *func_8011A1F0(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    Record8011A1F0A *arg0Record = arg0;
    s32 *temp_v1;

    temp_v1 = arg0Record->value6C;
    if (temp_v1 != NULL) {
        arg0Record->value6C = (s32 *) ((Record8011A1F0B *)temp_v1)->value00;
        ((Record8011A1F0B *)temp_v1)->value00 = NULL;
        if (arg0Record->value64 == NULL) {
            arg0Record->value64 = temp_v1;
        } else {
            *arg0Record->value68 = temp_v1;
        }
        arg0Record->value68 = temp_v1;
        ((Record8011A1F0B *)temp_v1)->value31 = (s8) (arg3 & 0xFF);
        ((Record8011A1F0B *)temp_v1)->value32 = (s8) (arg1 & 0xFF);
        ((Record8011A1F0B *)temp_v1)->value33 = (s8) (arg2 & 0xFF);
        ((Record8011A1F0B *)temp_v1)->value14 = temp_v1;
    }
    return temp_v1;
}
#else
INCLUDE_ASM("span_1000", func_8011A1F0);
#endif

#ifdef NON_MATCHING
ALSound *func_8011A260(ALSeqPlayer *player, u8 key, u8 velocity, u8 channel) {
    ALInstrument *instrument = player->chanState[channel].instrument;
    s32 low = 1;
    s32 high = instrument->soundCount;
    s32 mid;
    ALSound *sound;
    ALKeyMap *range;

    while (low <= high) {
        mid = (low + high) / 2;
        sound = instrument->soundArray[mid - 1];
        range = sound->keyMap;
        if (key >= range->keyMin && key <= range->keyMax &&
            velocity >= range->velocityMin && velocity <= range->velocityMax) {
            return sound;
        }
        if (key < range->keyMin || (velocity < range->velocityMin && key <= range->keyMax)) {
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }
    return NULL;
}
#else
INCLUDE_ASM("span_1000", func_8011A260);
#endif
INCLUDE_ASM("span_1000", func_8011A35C);
#include "shared/bt_span_1000_code_80119B60.h"

              /* size 0x0 */

void func_8011AB74(void) {

}

INCLUDE_ASM("span_1000", func_8011AB7C);
#ifdef NON_MATCHING
void func_8011B1A0(ALSeqPlayer *player, ALVoiceState *voice) {
    ALEventListItem *item, *next;
    s16 type;

    for (item = (ALEventListItem *)player->evtq.allocList.next; item; item = next) {
        type = item->evt.type;
        next = (ALEventListItem *)item->node.next;
        if ((type == 0x16 || type == 0x17) && item->evt.msg.osc.vs == voice) {
            player->stopOsc(item->evt.msg.osc.oscState);
            func_8011C150((ListNode *)item);
            if (next) {
                next->delta += item->delta;
            }
            func_8011C180((ListNode *)item, (ListNode *)&player->evtq.freeList);
            voice->flags &= type == 0x16 ? 0xFE : 0xFD;
            if (!voice->flags) {
                break;
            }
        }
    }
}
#else
INCLUDE_ASM("span_1000", func_8011B1A0);
#endif
#ifdef NON_MATCHING
void func_8011B2A4(void *arg0) {
    s32 var_s0;
    s32 var_s2;

    var_s0 = 0;
    var_s2 = 0;
    if ((s32) (*(u8 *)((u8 *)(arg0) + 0x34)) > 0) {
        do {
            *(s32 *)((*(s32 *)((u8 *)(arg0) + 0x60)) + var_s2) = 0;
            func_80119BB4(arg0, var_s0);
            var_s0 += 1;
            var_s2 += 0x10;
        } while (var_s0 < (s32) (*(u8 *)((u8 *)(arg0) + 0x34)));
    }
}
#else
INCLUDE_ASM("span_1000", func_8011B2A4);
#endif
#ifdef NON_MATCHING
s32 audioHeapAllocate(s32, s32, void *, s32, s32);
ALMicroTime func_8011AB7C(void *);

void func_8011B314(ALSeqPlayer *player, ALSeqpConfig *config) {
    ALHeap *heap = config->heap;
    ALVoiceState *voices;
    ALEventListItem *events;
    s32 i;

    player->bank = NULL;
    player->target = NULL;
    player->chanMask = 0xFF;
    player->uspt = 488;
    player->nextDelta = 0;
    player->state = 0;
    player->vol = 0x7FFF;
    player->drvr = (ALSynth *)D_80145E10;
    player->frameTime = 16000;
    player->curTime = 0;
    player->debugFlags = config->debugFlags;
    player->initOsc = (ALOscInit)config->initOsc;
    player->updateOsc = (ALOscUpdate)config->updateOsc;
    player->loopStart = player->loopEnd = NULL;
    player->loopCount = 0;
    player->nextEvent.type = 9;
    player->stopOsc = (ALOscStop)config->stopOsc;
    player->maxChannels = config->maxChannels;
    player->chanState = (ALChanState *)audioHeapAllocate(0, 0, heap, config->maxChannels, sizeof(ALChanState));
    func_8011B2A4(player);
    voices = (ALVoiceState *)audioHeapAllocate(0, 0, heap, (u8)config->maxVoices, sizeof(ALVoiceState));
    player->vFreeList = NULL;
    for (i = 0; i < config->maxVoices; i++) {
        voices[i].next = player->vFreeList;
        player->vFreeList = &voices[i];
    }
    player->vAllocHead = player->vAllocTail = NULL;
    events = (ALEventListItem *)audioHeapAllocate(0, 0, heap, (u8)config->maxEvents, sizeof(ALEventListItem));
    func_8011B7BC(&player->evtq, events, config->maxEvents);
    player->node.next = NULL;
    player->node.handler = func_8011AB7C;
    player->node.clientData = player;
    func_8011D450(player->drvr, player);
}
#else
INCLUDE_ASM("span_1000", func_8011B314);
#endif
