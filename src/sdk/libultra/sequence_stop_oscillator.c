#include "sdk/sequence_events.h"
#include "sdk/voice_lists.h"
#include "sdk/libultra.h"

void func_8011B1A0(ALSeqPlayer *player, ALVoiceState *voice) {
    ALEventListItem *item, *next;
    s16 type;

    for (item = (ALEventListItem *)player->evtq.allocList.next; item; item = next) {
        type = item->evt.type;
        next = (ALEventListItem *)item->node.next;
        if ((type == 0x16 || type == 0x17) && item->evt.msg.osc.vs == voice) {
            player->stopOsc(item->evt.msg.osc.oscState);
            func_8011C150((struct ListNode *)item);
            if (next) {
                next->delta += item->delta;
            }
            func_8011C180((struct ListNode *)item, (struct ListNode *)&player->evtq.freeList);
            if (type == 0x16) {
                voice->flags &= 0xFE;
            } else {
                voice->flags &= 0xFD;
            }
            if (!voice->flags) {
                break;
            }
        }
    }
}
