#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"

#include "sdk/audio_data.h"
#include "shared/bt_span_1000_code_80119b60.h"

s32 audioHeapAllocate(s32, s32, void *, s32, s32);
ALMicroTime func_8011AB7C(void *);

void func_8011B314(ALSeqPlayer *player, ALSeqpConfig *config) {
    ALEvent event;
    ALHeap *heap = config->heap;
    ALVoiceState *voices;
    ALEventListItem *events;
    s32 i;

    /* IDO reserves one event on the stack even though no fields are read. */
    (void)&event;

    player->bank = NULL;
    player->target = NULL;
    player->drvr = (ALSynth *)D_80145E10;
    player->chanMask = 0xFF;
    player->uspt = 488;
    player->nextDelta = 0;
    player->state = 0;
    player->vol = 0x7FFF;
    player->debugFlags = config->debugFlags;
    player->frameTime = 16000;
    player->curTime = 0;
    player->initOsc = (ALOscInit)config->initOsc;
    player->updateOsc = (ALOscUpdate)config->updateOsc;
    player->stopOsc = (ALOscStop)config->stopOsc;
    player->loopStart = NULL;
    player->loopEnd = NULL;
    player->loopCount = 0;
    player->nextEvent.type = 9;
    player->maxChannels = config->maxChannels;
    player->chanState = (ALChanState *)audioHeapAllocate(0, 0, heap, config->maxChannels, sizeof(ALChanState));
    func_8011B2A4(player);
    voices = (ALVoiceState *)audioHeapAllocate(0, 0, heap, config->maxVoices, sizeof(ALVoiceState));
    player->vFreeList = NULL;
    for (i = 0; i < config->maxVoices; i++) {
        (voices + i)->next = player->vFreeList;
        player->vFreeList = voices + i;
    }
    player->vAllocTail = player->vAllocHead = NULL;
    events = (ALEventListItem *)audioHeapAllocate(0, 0, heap, config->maxEvents, sizeof(ALEventListItem));
    func_8011B7BC(&player->evtq, events, config->maxEvents);
    player->node.next = NULL;
    player->node.handler = func_8011AB7C;
    player->node.clientData = player;
    func_8011D450((ALSynth *)D_80145E10, player);
}
