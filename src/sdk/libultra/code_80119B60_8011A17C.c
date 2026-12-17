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

#ifdef NON_MATCHING
s32 func_80119C34(void *, s32 *);
s16 func_80119D14(s32 *, void *);
s32 func_80119D9C(void *, s32, s32);
s32 func_80119EC8(void *, s32, s32);
s32 func_80119F70(void *, s32 *);
s32 func_80119FE0(void *);
s32 func_8011A0BC(s16 *, void *);
s32 func_8011A35C(s16 *);
s32 func_8011B4F0(s32, s32);
s32 func_8011B60C(s32, s16 *, s32);
s32 func_8011D6E0(s32, s32 *);
s32 func_8011D8C0(s32, s32 *, f32);
s32 func_8011DB80(s32, s32 *);
s32 sequenceReadEvent(s32 *, s16 *);
#include "sdk/audio_data.h"

ALMicroTime func_8011AB7C(void *arg0) {
    struct {
        u8 reserved48[4];
        s32 sp4C;
        s16 *sp50;
        u8 reserved54[52];
        s16 sp88;
        u8 reserved8A[30];
        f32 spA8;
        u8 reservedAC[16];
        s16 spBC;
        u8 reservedBE[2];
        s32 *spC0;
        s32 spC4;
        u8 spC8;
        u8 tail[32];
    } local;
    s32 *temp_a0;
    s32 *temp_a1;
    s32 *temp_a1_2;
    s32 *temp_a1_3;
    s32 *temp_s0;
    s32 *temp_s0_2;
    s32 *temp_s0_4;
    s32 *temp_s1;
    s32 *temp_s1_2;
    s32 *temp_s1_3;
    s32 *temp_s1_4;
    s32 *var_s1;
    s32 *var_s1_2;
    s16 temp_a2;
    s16 temp_a2_2;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_s0_5;
    s32 temp_s3;
    s32 temp_s3_2;
    s32 temp_s4;
    s32 temp_s4_2;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_s5;
    s32 var_v0;
    s32 var_v0_2;
    u16 temp_t7;
    u8 temp_s0_3;

    local.sp50 = arg0 + 0x38;
    var_s5 = arg0 + 0x48;
    do {
        temp_t7 = (*(u16 *)((u8 *)(arg0) + 0x38));
        switch (temp_t7) {
        case 0:
            temp_a0 = (*(s32 **)((u8 *)(arg0) + 0x18));
            if (temp_a0 != NULL) {
                sequenceReadEvent(temp_a0, &local.sp88);
                switch (local.sp88) {
                case 1:
                    local.sp4C = var_s5;
                    func_8011A35C(&local.sp88);
                    var_s5 = local.sp4C;
                    func_80119FE0(arg0);
                    break;
                case 3:
                    func_8011A0BC(&local.sp88, arg0);
                    func_80119FE0(arg0);
                    break;
                case 4:
                    (*(s32 *)((u8 *)(arg0) + 0x2C)) = 2;
                    local.sp88 = 0x10;
                    func_8011B60C(var_s5, &local.sp88, 0x7FFFFFFF);
                    break;
                }
            }
            break;
        case 9:
            local.spBC = 9;
            func_8011B60C(var_s5, &local.spBC, (*(s32 *)((u8 *)(arg0) + 0x5C)));
            break;
        case 5:
            temp_s0 = (*(s32 **)((u8 *)(arg0) + 0x3C));
            func_8011DB80((*(s32 *)((u8 *)(arg0) + 0x14)), temp_s0);
            func_8011D6E0((*(s32 *)((u8 *)(arg0) + 0x14)), temp_s0);
            temp_s1 = (*(s32 **)((u8 *)(temp_s0) + 0x10));
            if ((*(u8 *)((u8 *)(temp_s1) + 0x37)) != 0) {
                func_8011B1A0(arg0, temp_s1);
            }
            func_80119F70(arg0, temp_s0);
            break;
        case 6:
            temp_s0_2 = (*(s32 **)((u8 *)(arg0) + 0x3C));
            temp_s1_2 = (*(s32 **)((u8 *)(temp_s0_2) + 0x10));
            if ((*(u8 *)((u8 *)(temp_s1_2) + 0x34)) == 0) {
                (*(u8 *)((u8 *)(temp_s1_2) + 0x34)) = 1U;
            }
            temp_s3 = (*(s32 *)((u8 *)(arg0) + 0x40));
            (*(u8 *)((u8 *)(temp_s1_2) + 0x30)) = (u8) (*(u8 *)((u8 *)(arg0) + 0x44));
            (*(s32 *)((u8 *)(temp_s1_2) + 0x24)) = (s32) ((*(s32 *)((u8 *)(arg0) + 0x1C)) + temp_s3);
            audioScheduleVolume((*(s32 *)((u8 *)(arg0) + 0x14)), temp_s0_2, func_80119D14(temp_s1_2, arg0), temp_s3);
            break;
        case 22:
            temp_s4 = (*(s32 *)((u8 *)(arg0) + 0x40));
            temp_s1_3 = (*(s32 **)((u8 *)(arg0) + 0x3C));
            temp_s3_2 = (*(s32 (**)())((u8 *)arg0 + 0x74))(temp_s4, &local.spA8);
            (*(s8 *)((u8 *)(temp_s1_3) + 0x36)) = (s8) (u32) local.spA8;
            temp_a0_2 = (*(s32 *)((u8 *)(temp_s1_3) + 0x24)) - (*(s32 *)((u8 *)(arg0) + 0x1C));
            temp_a2 = func_80119D14(temp_s1_3, arg0);
            if (temp_a0_2 >= 0) {
                var_v0 = temp_a0_2;
            } else {
                var_v0 = 0x3E8;
            }
            audioScheduleVolume((*(s32 *)((u8 *)(arg0) + 0x14)), temp_s1_3 + 4, temp_a2, var_v0);
            local.spBC = 0x16;
            local.spC0 = temp_s1_3;
            local.spC4 = temp_s4;
            func_8011B60C(var_s5, &local.spBC, temp_s3_2);
            break;
        case 23:
            temp_s4_2 = (*(s32 *)((u8 *)(arg0) + 0x40));
            temp_s1_4 = (*(s32 **)((u8 *)(arg0) + 0x3C));
            temp_s0_3 = (*(u8 *)((u8 *)(arg0) + 0x44));
            temp_v0_2 = (*(s32 (**)())((u8 *)arg0 + 0x74))(temp_s4_2, &local.spA8);
            (*(f32 *)((u8 *)(temp_s1_4) + 0x2C)) = local.spA8;
            func_8011D8C0((*(s32 *)((u8 *)(arg0) + 0x14)), temp_s1_4 + 4, (*(f32 *)((u8 *)(((*(s32 *)((u8 *)(arg0) + 0x60)) + (temp_s0_3 * 0x10))) + 0xC)) * ((*(f32 *)((u8 *)(temp_s1_4) + 0x28)) * (*(f32 *)((u8 *)(temp_s1_4) + 0x2C))));
            local.spBC = 0x17;
            local.spC0 = temp_s1_4;
            local.spC4 = temp_s4_2;
            local.spC8 = temp_s0_3;
            func_8011B60C(var_s5, &local.spBC, temp_v0_2);
            break;
        case 2:
            local.sp4C = var_s5;
            func_8011A35C(local.sp50);
            break;
        case 7:
            func_8011A0BC(local.sp50, arg0);
            break;
        case 15:
            if ((*(s32 *)((u8 *)(arg0) + 0x2C)) != 1) {
                (*(s32 *)((u8 *)(arg0) + 0x2C)) = 1;
                func_80119FE0(arg0);
            }
            break;
        case 16:
            if ((*(s32 *)((u8 *)(arg0) + 0x2C)) == 2) {
                if ((*(s32 **)((u8 *)(arg0) + 0x64)) != NULL) {
                    do {
                        temp_s0_4 = (*(s32 **)((u8 *)(arg0) + 0x64)) + 4;
                        func_8011DB80((*(s32 *)((u8 *)(arg0) + 0x14)), temp_s0_4);
                        func_8011D6E0((*(s32 *)((u8 *)(arg0) + 0x14)), temp_s0_4);
                        if ((*(u8 *)((u8 *)((*(s32 **)((u8 *)(arg0) + 0x64))) + 0x37)) != 0) {
                            func_8011B1A0(arg0, (*(s32 **)((u8 *)(arg0) + 0x64)));
                        }
                        func_80119F70(arg0, temp_s0_4);
                    } while ((*(s32 **)((u8 *)(arg0) + 0x64)) != NULL);
                }
                (*(s32 *)((u8 *)(arg0) + 0x1C)) = 0;
                (*(s32 *)((u8 *)(arg0) + 0x2C)) = 0;
            }
            break;
        case 17:
            if ((*(s32 *)((u8 *)(arg0) + 0x2C)) == 1) {
                func_8011B4F0(var_s5, 0);
                func_8011B4F0(var_s5, 2);
                var_s1 = (*(s32 **)((u8 *)(arg0) + 0x64));
                if (var_s1 != NULL) {
                    do {
                        temp_s0_5 = var_s1 + 4;
                        if (func_80119EC8(arg0, temp_s0_5, 0xC350) != 0) {
                            func_80119D9C(arg0, temp_s0_5, 0xC350);
                        }
                        var_s1 = *var_s1;
                    } while (var_s1 != NULL);
                }
                (*(s32 *)((u8 *)(arg0) + 0x2C)) = 2;
                local.spBC = 0x10;
                func_8011B60C(var_s5, &local.spBC, 0x7FFFFFFF);
            }
            break;
        case 10:
            var_s1_2 = (*(s32 **)((u8 *)(arg0) + 0x64));
            (*(s16 *)((u8 *)(arg0) + 0x32)) = (s16) (*(s32 **)((u8 *)(arg0) + 0x3C));
            if (var_s1_2 != NULL) {
                do {
                    temp_a0_3 = (*(s32 *)((u8 *)(var_s1_2) + 0x24)) - (*(s32 *)((u8 *)(arg0) + 0x1C));
                    temp_a2_2 = func_80119D14(var_s1_2, arg0);
                    if (temp_a0_3 >= 0) {
                        var_v0_2 = temp_a0_3;
                    } else {
                        var_v0_2 = 0x3E8;
                    }
                    audioScheduleVolume((*(s32 *)((u8 *)(arg0) + 0x14)), var_s1_2 + 4, temp_a2_2, var_v0_2);
                    var_s1_2 = (*(s32 **)((u8 *)(var_s1_2) + 0));
                } while (var_s1_2 != NULL);
            }
            break;
        case 11:
            (*(s32 **)((u8 *)(arg0) + 0x7C)) = (s32 *) (*(s32 **)((u8 *)(arg0) + 0x3C));
            (*(s32 *)((u8 *)(arg0) + 0x80)) = (s32) (*(s32 *)((u8 *)(arg0) + 0x40));
            (*(s32 *)((u8 *)(arg0) + 0x84)) = (s32) (*(u8 *)((u8 *)(arg0) + 0x44));
            break;
        case 12:
            (*(u8 *)((u8 *)(((*(s32 *)((u8 *)(arg0) + 0x60)) + ((u8) (*(s32 **)((u8 *)(arg0) + 0x3C)) * 0x10))) + 8)) = (u8) (*(u8 *)((u8 *)(arg0) + 0x3D));
            break;
        case 13:
            temp_a1 = (*(s32 **)((u8 *)(arg0) + 0x3C));
            (*(s32 **)((u8 *)(arg0) + 0x18)) = temp_a1;
            if (temp_a1 != NULL) {
                (*(s32 *)((u8 *)(arg0) + 0x24)) = (s32) (D_80075C78 * (*(f32 *)((u8 *)(temp_a1) + 0x14)));
            } else {
                (*(s32 *)((u8 *)(arg0) + 0x24)) = 0x1E8;
            }
            temp_a1_2 = (*(s32 **)((u8 *)(arg0) + 0x20));
            if (temp_a1_2 != NULL) {
                func_80119C34(arg0, temp_a1_2);
            }
            break;
        case 14:
            temp_a1_3 = (*(s32 **)((u8 *)(arg0) + 0x3C));
            (*(s32 **)((u8 *)(arg0) + 0x20)) = temp_a1_3;
            func_80119C34(arg0, temp_a1_3);
            break;
        }
        temp_v0 = func_8011B730(var_s5, local.sp50);
        (*(s32 *)((u8 *)(arg0) + 0x28)) = temp_v0;
    } while (temp_v0 == 0);
    (*(s32 *)((u8 *)(arg0) + 0x1C)) = (s32) ((*(s32 *)((u8 *)(arg0) + 0x1C)) + temp_v0);
    return temp_v0;
}
#else
INCLUDE_ASM("span_1000", func_8011AB7C);
#endif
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
