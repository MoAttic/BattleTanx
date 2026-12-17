#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800E9538.h"
#endif
#include "include_asm.h"

#include "shared/bt_span_1000_code_800A8940.h"
#include "game/sys_80076000.h"
#include "game/sys_801121E0.h"
#include "shared/bt_menu_render.h"
#include "span_1000/code_80077930.h"
#include "span_1000/code_80094704.h"




s32 func_800A8940(void) {
    u8 pattern;
    s32 i;
    s32 result;

    osCreateMesgQueue(D_802DF5B0, D_802DF5C8, 1);
    osCreateMesgQueue(D_802DF5D0, D_802DF5E8, 2);
    osCreateThread(D_802DF5F0, 5, func_800A8C88, 0, &D_802E17A0, 0x10);
    osStartThread(D_802DF5F0);
    osCreateMesgQueue(D_802DF360, D_802DF380, 4);
    osSetEventMesg(5, D_802DF360, 1);
    if (D_8000030C != 0) {
        while (osGetTime() < 0x2000000) {
        }
    }
    osContInit(D_802DF360, &pattern, D_802DF390);
    bzero(D_802E17B8, 0x18);
    bzero(D_802E17D8, 0x18);
    for (i = 0; i < 4; i++) {
        D_802DF540[i] = -1;
        D_802DF560[i] = 1;
        D_802DF570[i] = 0;
        D_802DF550[i] = -1;
        D_802E17A8[i] = -1;
    }
    D_80126714 = 0;
    for (i = 0; i < 4; i++) {
        if (((pattern >> i) & 1) && !(D_802DF390[i].errno & 8) && (D_802DF390[i].type & 4)
            && (D_802DF390[i].type & 1)) {
            D_802E17A8[D_80126714] = i;
            if (D_802DF390[i].status & 1) {
                result = func_80116C70(D_802DF360, &D_802DF3A0[i], i);
                if (result == 10) {
                    if (func_80113C40(D_802DF360, &D_802DF3A0[i], i) == 0) {
                        D_802DF540[D_80126714] = i;
                    } else {
                        D_802DF550[D_80126714] = i;
                    }
                } else if (result != 11) {
                    D_802DF550[D_80126714] = i;
                }
            }
            D_80126714++;
        }
    }
    while (osRecvMesg(D_802DF360, 0, 0) == 0) {
    }
    osSendMesg(D_802DF5B0, &D_802E17A0, 0);
    return D_80126714;
}

#ifdef NON_MATCHING
s32 func_80113958(OSPfs *);

void func_800A8C88(void *arg) {
    OSPfs *var_s1;
    s32 *var_s0;
    s32 *var_s3;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 var_s4;

loop_1:
    osRecvMesg((OSMesgQueue *) D_802DF5D0, &D_802E17A0, 1);
    osRecvMesg((OSMesgQueue *) D_802DF5B0, &D_802E17A0, 1);
    var_s4 = 0;
    if (D_802E17D0 != 0) {
        osContStartReadData((OSMesgQueue *) D_802DF360);
        osRecvMesg((OSMesgQueue *) D_802DF360, NULL, 1);
        bcopy(D_802E17D8, D_802E17B8, 24);
        osContGetReadData((OSContPad *) D_802E17D8);
        D_802E17D0 = 0;
        var_s4 = 0;
    }
    var_s1 = D_802DF3A0;
    var_s0 = D_802DF5A0;
    var_s3 = D_802DF570;
    do {
        temp_v0 = *var_s3;
        if (temp_v0 != 0) {
            temp_v0_2 = temp_v0 - 1;
            *var_s3 = temp_v0_2;
            if (temp_v0_2 != 0) {
                temp_v0_3 = *var_s0;
                if (temp_v0_3 <= 0) {
                    temp_v0_4 = temp_v0_3 + 1;
                    *var_s0 = temp_v0_4;
                    if (temp_v0_4 == 0) {
                        func_80113958(var_s1);
                        *var_s0 = D_802DF580[var_s4];
                    }
                } else {
                    temp_v0_5 = temp_v0_3 - 1;
                    *var_s0 = temp_v0_5;
                    if (temp_v0_5 == 0) {
                        func_801137F0(var_s1);
                        *var_s0 = D_802DF590[var_s4];
                    }
                }
            } else {
                func_801137F0(var_s1);
            }
        }
        var_s1++;
        var_s0++;
        var_s4 += 1;
        var_s3++;
    } while (var_s4 < 4);
    osSendMesg((OSMesgQueue *) D_802DF5B0, &D_802E17A0, 0);
    goto loop_1;
}
#else
INCLUDE_ASM("span_1000", func_800A8C88);
#endif
#include <ultra64.h>
#include "game/sys_80076000.h"
#include "game/sys_801121E0.h"
void func_800A8E9C(void)
{
    s32 message = 0;
    osSendMesg(D_802DF5D0, &message, 0);
}

#include "game/sys_80076000.h"


void func_800A8ECC(void) {
    D_802E17D0 = 1;
}


void func_800A8EE0(void) {
    while (D_802E17D0) {
    }
}
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_800A8940.h"
void func_800A8EF8(s32 slot, s32 value, s32 param, s32 period)
{
    s32 mappedSlot;
    mappedSlot = D_802DF540[slot];
    if (mappedSlot >= 0 && func_800EC644() == 0) {
        D_802DF580[mappedSlot] = (param = (param != 0) ? param : 1);
        D_802DF590[mappedSlot] = -((period > 0) ? period : 1);
        D_802DF5A0[mappedSlot] = -1;
        D_802DF570[mappedSlot] = value;
    }
}

#include "game/sys_80076000.h"
#include "span_1000/code_80077930.h"
#include "game/sys_801121E0.h"


void func_800A8FB8(s32 arg0) {
    s32 temp_s0;

    temp_s0 = D_802DF540[arg0];
    if ((temp_s0 >= 0) && (func_800EC644() == 0)) {
        D_802DF570[temp_s0] = 1;
    }
}

void func_800A9010(void) {
    s32 i;

    osRecvMesg(D_802DF5B0, &D_802E17A0, 1);
    for (i = 0; i < 4; i++) {
        if (D_802DF540[i] != -1) {
            D_802DF570[i] = 0;
            func_80113C40(D_802DF360, &D_802DF3A0[i], i);
            func_801137F0(&D_802DF3A0[i]);
        }
    }
    osSendMesg(D_802DF5B0, &D_802E17A0, 0);
}

#include "shared/bt_span_1000_code_800A8940.h"
#include "game/sys_80076000.h"
#include "game/sys_801121E0.h"
#include "span_1000/code_80077930.h"
#include "span_1000/code_80094704.h"




s32 func_800A90E0(void)
{
    s32 i;
    s32 result;

    osRecvMesg(D_802DF5B0, &D_802E17A0, 1);
    while (osRecvMesg(D_802DF360, 0, 0) == 0) {
    }
    osContStartQuery(D_802DF360);
    osRecvMesg(D_802DF360, 0, 1);
    osContGetQuery(D_802DF390);
    for (i = 0; i < 4; i++) {
        D_802DF540[i] = -1;
        D_802DF550[i] = -1;
        D_802E17A8[i] = -1;
    }
    D_80126714 = 0;
    for (i = 0; i < 4; i++) {
        if (!(D_802DF390[i].errno & 8) && (D_802DF390[i].type & 4) && (D_802DF390[i].type & 1)) {
            D_802E17A8[D_80126714] = i;
            if (D_802DF390[i].status & 1) {
                result = func_80116C70(D_802DF360, &D_802DF3A0[i], i);
                if (result == 2) {
                    D_80126710 = result;
                }
                if (result == 10) {
                    if (func_80113C40(D_802DF360, &D_802DF3A0[i], i) == 0) {
                        D_802DF540[D_80126714] = i;
                    } else {
                        D_802DF550[D_80126714] = i;
                    }
                } else if (result != 11) {
                    D_802DF550[D_80126714] = i;
                }
            }
            D_80126714++;
        }
    }
    osSendMesg(D_802DF5B0, &D_802E17A0, 0);
    return D_80126714;
}

#include "game/sys_80076000.h"
s32 func_800A933C(void)
{
    s32 stillPresent;
    s32 i;
    func_800A90E0();
    stillPresent = 1;
    for (i = 0; i < D_80134E58; i++) {
        if (D_802DF560[i] != 0 && D_802DF540[i] == -1) {
            stillPresent = 0;
            break;
        }
        D_802DF560[i] = D_802DF540[i] != -1;
    }
    return stillPresent;
}
void func_800A93C8(void)
{
    s32 i;
    func_800A90E0();
    for (i = 0; i < D_80134E58; i++) {
        D_802DF560[i] = D_802DF540[i] != -1;
    }
}

#include "shared/bt_records.h"
#include "shared/bt_externs.h"

s32 func_800A942C(void)
{
    s32 found;
    s32 i;

    found = 0;
    for (i = 0; i < D_80126714; i++) {
        if (D_802DF550[i] != -1) {
            found = D_802DF550[i] + 1;
            break;
        }
    }
    return found;
}
#include "game/sys_80076000.h"
#include "game/sys_801121E0.h"
#include "span_1000/code_80077930.h"

s32 func_800A9484(s32 channel)
{
    s32 status;

    osRecvMesg(D_802DF5B0, &D_802E17A0, 1);
    channel--;
    status = func_80116C70(D_802DF360, &D_802DF3A0[channel], channel);
    if (status == 10 && func_80113C40(D_802DF360, &D_802DF3A0[channel], channel) == 0) {
        status = 1;
    }
    osSendMesg(D_802DF5B0, &D_802E17A0, 0);
    if (status == 2) {
        D_80126710 = status;
    }
    return status;
}

#ifdef NON_MATCHING
void func_800A9564(u8 *arg0, u8 *arg1) {
    u8 *var_a0;
    u8 *var_a1;
    u8 var_a2;
    u8 var_v1;

    var_a0 = arg0;
    var_a1 = arg1;
    var_v1 = *var_a1;
    if (var_v1 != 0) {
        do {
            var_a1 += 1;
            var_a2 = 0x20;
            if ((u32) (var_v1 - 0x42) < 0x53U) {
                var_a2 = 0x2A;
            } else if ((u32) (var_v1 - 0x10) < 0x33U) {
                var_a2 = *(&D_auto_80126724 + (var_v1 & 0xFF));
            }
            *var_a0 = var_a2;
            var_v1 = *var_a1;
            var_a0 += 1;
        } while (var_v1 != 0);
    }
    *var_a0 = 0;
}
#else
INCLUDE_ASM("span_1000", func_800A9564);
#endif
#ifdef NON_MATCHING
s32 func_800A95C0(s32 arg0, void *arg1, s32 *arg2) {
    s32 var_s0;
    s32 var_s2;
    void *var_s1;

    var_s1 = arg1;
    osRecvMesg((OSMesgQueue *) D_802DF5B0, &D_802E17A0, 1);
    var_s2 = 0;
    *arg2 = 0;
loop_1:
    var_s0 = func_80116720(&D_802DF3A0[arg0 - 1], var_s2, var_s1);
    if (var_s0 == 0) {
        *arg2 += 1;
        goto block_5;
    }
    if (var_s0 == 5) {
        var_s0 = 0;
        (*(s32 *)((u8 *)(var_s1) + 0)) = 0;
        (*(s8 *)((u8 *)(var_s1) + 0xE)) = 0;
block_5:
        var_s2 += 1;
        var_s1 += 0x20;
        if (var_s2 < 0x10) {
            goto loop_1;
        }
    }
    osSendMesg((OSMesgQueue *) D_802DF5B0, &D_802E17A0, 0);
    return var_s0;
}
#else
INCLUDE_ASM("span_1000", func_800A95C0);
#endif
#ifdef NON_MATCHING
s32 func_800A96CC(s32 arg0, s32 arg1) {
    s32 temp_s0;

    osRecvMesg((OSMesgQueue *) D_802DF5B0, &D_802E17A0, 1);
    temp_s0 = func_80114C00(&D_802DF3A0[arg0 - 1], D_8012672C, D_80126730, D_80126718, &D_auto_80126728, 0x100, arg1);
    osSendMesg((OSMesgQueue *) D_802DF5B0, &D_802E17A0, 0);
    return temp_s0;
}
#else
INCLUDE_ASM("span_1000", func_800A96CC);
#endif
s32 func_800A979C(s32 channel, Unknown800A979C *state)
{
    s32 status;

    osRecvMesg(D_802DF5B0, &D_802E17A0, 1);
    channel--;
    status = func_80116110(&D_802DF3A0[channel], state->value08, state->value04, state->value0E,
                             state->value0A);
    osSendMesg(D_802DF5B0, &D_802E17A0, 0);
    return status;
}
#ifdef NON_MATCHING
s32 func_800A9850(s32 arg0, s32 arg1, s32 *arg2) {
    s32 var_s0;

    osRecvMesg((OSMesgQueue *) D_802DF5B0, &D_802E17A0, 1);
    var_s0 = func_80117DAC(&D_802DF3A0[arg0 - 1], arg1, 0, 0, 0x100, arg2);
    if ((var_s0 == 0) && (pagePayloadChecksum(arg2) != *arg2)) {
        var_s0 = -0x45;
    }
    osSendMesg((OSMesgQueue *) D_802DF5B0, &D_802E17A0, 0);
    return var_s0;
}
#else
INCLUDE_ASM("span_1000", func_800A9850);
#endif
#ifdef NON_MATCHING
s32 func_800A9920(s32 arg0, s32 arg1, s32 *arg2) {
    s32 temp_s0;
    s32 temp_v0;
    s32 var_s0;
    s32 var_v0;

    osRecvMesg((OSMesgQueue *) D_802DF5B0, &D_802E17A0, 1);
    temp_v0 = pagePayloadChecksum(arg2);
    *arg2 = temp_v0;
    temp_s0 = func_80117DAC((arg0 * 0x68) + &D_auto_802DF338, arg1, 1, 0, 0x100, arg2);
    osSendMesg((OSMesgQueue *) D_802DF5B0, &D_802E17A0, 0);
    var_v0 = temp_s0;
    if (temp_s0 == 0) {
        osRecvMesg((OSMesgQueue *) D_802DF5B0, &D_802E17A0, 1);
        var_s0 = func_80117DAC(((arg0 - 1) * 0x68) + (&D_auto_802DF338 + 0x68), arg1, 0, 0, 0x100, arg2);
        if ((var_s0 == 0) && (pagePayloadChecksum(arg2) != *arg2)) {
            var_s0 = -0x45;
        }
        osSendMesg((OSMesgQueue *) D_802DF5B0, &D_802E17A0, 0);
        var_v0 = var_s0;
        if (var_s0 == 0) {
            if (pagePayloadChecksum(arg2) != temp_v0) {
                var_s0 = -0x63;
            }
            var_v0 = var_s0;
        }
    }
    return var_v0;
}
#else
INCLUDE_ASM("span_1000", func_800A9920);
#endif
#include "game/sys_80076000.h"
#include "game/sys_801121E0.h"
#include "span_1000/code_80077930.h"

s32 func_800A9AB0(s32 channel)
{
    s32 status;

    osRecvMesg(D_802DF5B0, &D_802E17A0, 1);
    channel--;
    status = func_801181B0(&D_802DF3A0[channel]);
    osSendMesg(D_802DF5B0, &D_802E17A0, 0);
    return status;
}

#include "game/ai_commands.h"

s32 pagePayloadChecksum(const u8 *page) {
    s32 sum = 0;
    s32 i;

    for (i = 4; i < 256; i++) {
        sum += page[i];
    }
    return sum;
}
s32 func_800A9B70(s32 channel, s32 *freeBytes)
{
    s32 status;

    osRecvMesg(D_802DF5B0, &D_802E17A0, 1);
    channel--;
    status = func_80116A10(&D_802DF3A0[channel], freeBytes);
    osSendMesg(D_802DF5B0, &D_802E17A0, 0);
    return status;
}
INCLUDE_DATA("span_1000", D_800A9C14);
