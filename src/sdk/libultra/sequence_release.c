#include "sdk/voice_lists.h"
#include "sdk/libultra.h"
#include "sdk/sequence_events.h"
#include "game/mapped_calls.h"
#include "game/sys_8011C210.h"

void func_80119D9C(ALSeqPlayer *player, ALVoice *voice, s32 delta) {
    ALEvent event;
    s32 reserved;
    ALVoiceState *state = voice->clientPrivate;
    ALEventListItem *item, *next;

    if (!state->envPhase) {
        for (item = (ALEventListItem *)player->evtq.allocList.next; item; item = next) {
            next = (ALEventListItem *)item->node.next;
            if (item->evt.type == 6 && item->evt.msg.vol.voice == voice) {
                if (next) {
                    next->delta += item->delta;
                }
                func_8011C150((struct ListNode *)&item->node);
                func_8011C180((struct ListNode *)&item->node, (struct ListNode *)&player->evtq.freeList);
            }
        }
    }
    state->velocity = 0;
    state->envPhase = 3;
    state->envGain = 0;
    state->envEndTime = player->curTime + delta;
    func_8011D950(player->drvr, voice, 0);
    audioScheduleVolume((struct AudioClock *)player->drvr, (struct AudioParameter *)voice, 0, delta);
    event.type = 5;
    event.msg.note.voice = voice;
    func_8011B60C((u8 *)&player->evtq, &event.type, delta);
}
