#include "include_asm.h"

#ifdef NON_MATCHING
#include "sdk/device_state.h"

void __osLeoResume(void);
void __osLeoAbnormalResume(void);
#include "sdk/system_data.h"

s32 __osLeoInterrupt(void) {
    s32 sp3C;
    s32 sp38;
    s32 sp34;
    void *sp30;
    void *sp2C;
    u32 sp28;
    s32 *sp24;
    u32 temp_t9;
    void *temp_t0;
    void *temp_t3;
    void *temp_t7;

    temp_t7 = &D_803C6044->transferInfo;
    sp3C = 0;
    sp30 = temp_t7;
    temp_t0 = temp_t7 + ((*(u16 *)((u8 *)(D_803C6044) + 0x1A)) * 0x24);
    sp2C = temp_t0 + 0x18;
    sp38 = D_A4600010;
    if (sp38 & 1) {
        D_80145DB0 &= ~0x800;
        (*(s32 *)((u8 *)(temp_t0) + 0x18)) = 0x1D;
        __osLeoResume();
        goto block_59;
    }
    sp38 = D_A4600010;
    if (sp38 & 3) {
        do {
            sp38 = D_A4600010;
        } while (sp38 & 3);
    }
    sp3C = D_auto_A5000508;
    if (sp3C & 0x02000000) {
        sp38 = D_A4600010;
        if (sp38 & 3) {
            do {
                sp38 = D_A4600010;
            } while (sp38 & 3);
        }
        D_A5000510 = (*(s32 *)((u8 *)(sp30) + 0x10)) | 0x01000000;
        (*(s32 *)((u8 *)(sp2C) + 0)) = 0;
        return 0;
    }
    if ((*(s32 *)((u8 *)(sp30) + 0)) == 2) {
        goto block_59;
    }
    if (sp3C & 0x08000000) {
        sp38 = D_A4600010;
        if (sp38 & 3) {
            do {
                sp38 = D_A4600010;
            } while (sp38 & 3);
        }
        sp3C = D_auto_A5000508;
        (*(s32 *)((u8 *)(sp2C) + 0)) = 0x16;
        __osLeoResume();
        D_A4600010 = 2;
        D_80145DB0 |= 0x100401;
        goto block_59;
    }
    if ((*(s32 *)((u8 *)(sp30) + 0)) == 1) {
        if (!(sp3C & 0x40000000)) {
            if (((*(s32 *)((u8 *)(sp30) + 8)) + 1) != ((*(u16 *)((u8 *)(sp30) + 4)) * 0x55)) {
                (*(s32 *)((u8 *)(sp2C) + 0)) = 0x18;
                __osLeoAbnormalResume();
            } else {
                D_A4600010 = 2;
                D_80145DB0 |= 0x100401;
                (*(s32 *)((u8 *)(sp2C) + 0)) = 0;
                __osLeoResume();
            }
        } else {
            (*(s32 *)((u8 *)(sp2C) + 4)) = (s32) ((*(s32 *)((u8 *)(sp2C) + 4)) + (*(s32 *)((u8 *)(sp2C) + 0xC)));
            (*(s32 *)((u8 *)(sp30) + 8)) = (s32) ((*(s32 *)((u8 *)(sp30) + 8)) + 1);
            osEPiRawStartDma(D_803C6044, 1, 0x05000400, (*(s32 *)((u8 *)(sp2C) + 4)), (*(s32 *)((u8 *)(sp2C) + 0xC)));
        }
        goto block_59;
    }
    if ((*(s32 *)((u8 *)(sp30) + 0)) == 0) {
        if ((*(u16 *)((u8 *)(sp30) + 4)) == 3) {
            if (((*(u32 *)((u8 *)(sp2C) + 0x10)) + 0x11) < (*(s32 *)((u8 *)(sp30) + 8))) {
                (*(s32 *)((u8 *)(sp2C) + 0)) = 0;
                __osLeoAbnormalResume();
                goto block_59;
            }
            if (!(sp3C & 0x40000000)) {
                (*(s32 *)((u8 *)(sp2C) + 0)) = 0x17;
                __osLeoAbnormalResume();
                goto block_59;
            }
            goto block_27;
        }
        (*(s32 *)((u8 *)(sp2C) + 4)) = (s32) ((*(s32 *)((u8 *)(sp2C) + 4)) + (*(s32 *)((u8 *)(sp2C) + 0xC)));
block_27:
        sp34 = D_A5000510;
        if (((sp34 & 0x200000) && (sp34 & 0x400000)) || (sp34 & 0x02000000)) {
            if ((u32) (*(u32 *)((u8 *)(sp2C) + 0x10)) >= 4U) {
                if (((*(u16 *)((u8 *)(sp30) + 4)) != 3) || ((*(s32 *)((u8 *)(sp30) + 8)) >= 0x53)) {
                    (*(s32 *)((u8 *)(sp2C) + 0)) = 0x17;
                    __osLeoAbnormalResume();
                    goto block_59;
                }
                goto block_35;
            }
            temp_t9 = (*(u32 *)((u8 *)(sp2C) + 0x10));
            sp28 = temp_t9;
            (*(s32 *)((u8 *)((sp2C + (temp_t9 * 4))) + 0x14)) = (s32) ((*(s32 *)((u8 *)(sp30) + 8)) + 1);
block_35:
            (*(u32 *)((u8 *)(sp2C) + 0x10)) = (u32) ((*(u32 *)((u8 *)(sp2C) + 0x10)) + 1);
            goto block_36;
        }
block_36:
        if (sp3C & 0x10000000) {
            if ((*(s32 *)((u8 *)(sp30) + 8)) != 0x57) {
                (*(s32 *)((u8 *)(sp2C) + 0)) = 0x18;
                __osLeoAbnormalResume();
            }
            if (((*(u16 *)((u8 *)(sp30) + 4)) == 2) && ((*(u16 *)((u8 *)(sp30) + 6)) == 0)) {
                (*(u16 *)((u8 *)(sp30) + 6)) = 1U;
                (*(s32 *)((u8 *)(sp30) + 8)) = -1;
                (*(s32 *)((u8 *)(sp30) + 0x40)) = (s32) ((*(s32 *)((u8 *)(sp30) + 0x40)) - (*(s32 *)((u8 *)(sp30) + 0x48)));
                (*(s32 *)((u8 *)(sp2C) + 0)) = 0x16;
            } else {
                D_A4600010 = 2;
                D_80145DB0 |= 0x100401;
                (*(s32 *)((u8 *)(sp30) + 0)) = 2;
                (*(s32 *)((u8 *)(sp2C) + 0)) = 0;
            }
            osEPiRawStartDma(D_803C6044, 0, 0x05000000, (*(s32 *)((u8 *)(sp2C) + 8)), (*(s32 *)((u8 *)(sp2C) + 0xC)) * 4);
            goto block_59;
        }
        if (((*(s32 *)((u8 *)(sp30) + 8)) == -1) && ((*(u16 *)((u8 *)(sp30) + 4)) == 2) && ((*(u16 *)((u8 *)(sp30) + 6)) == 1)) {
            sp24 = sp30 + 0x18;
            if ((*(s32 *)((u8 *)(sp30) + 0x28)) == 0) {
                temp_t3 = (*(void **)((u8 *)(sp30) + 0x20));
                if (((*(s32 *)((u8 *)(temp_t3) + 0xC)) | ((*(s32 *)((u8 *)(temp_t3) + 0)) | (*(s32 *)((u8 *)(temp_t3) + 4)) | (*(s32 *)((u8 *)(temp_t3) + 8)))) != 0) {
                    (*(s32 *)((u8 *)(sp30) + 0x18)) = 0x18;
                    __osLeoAbnormalResume();
                    goto block_59;
                }
            }
            *sp24 = 0;
            __osLeoResume();
            goto block_51;
        }
block_51:
        (*(s32 *)((u8 *)(sp30) + 8)) = (s32) ((*(s32 *)((u8 *)(sp30) + 8)) + 1);
        if (sp3C & 0x40000000) {
            if ((*(s32 *)((u8 *)(sp30) + 8)) >= 0x55) {
                (*(s32 *)((u8 *)(sp2C) + 0)) = 0x18;
                __osLeoAbnormalResume();
                goto block_59;
            }
            osEPiRawStartDma(D_803C6044, 0, 0x05000400, (*(s32 *)((u8 *)(sp2C) + 4)), (*(s32 *)((u8 *)(sp2C) + 0xC)));
            (*(s32 *)((u8 *)(sp2C) + 0)) = 0;
            return 1;
        }
        if ((*(s32 *)((u8 *)(sp30) + 8)) < 0x55) {
            (*(s32 *)((u8 *)(sp2C) + 0)) = 0x18;
            __osLeoAbnormalResume();
        }
        goto block_59;
    }
    (*(s32 *)((u8 *)(sp2C) + 0)) = 4;
    __osLeoAbnormalResume();
block_59:
    return 1;
}
#else
INCLUDE_ASM("span_1000", __osLeoInterrupt);
#endif
#ifdef NON_MATCHING

void __osLeoAbnormalResume(void) {
    __OSTranxInfo *transfer = &D_803C6044->transferInfo;
    volatile u32 *status = (volatile u32 *)0xA4600010;
    volatile u32 *control = (volatile u32 *)0xA5000510;

    while (*status & 3) {}
    *control = transfer->bmCtlShadow | 0x10000000;
    while (*status & 3) {}
    *control = transfer->bmCtlShadow;
    __osLeoResume();
    *status = 2;
    D_80145DB0 |= 0x100401;
}
#else
INCLUDE_ASM("span_1000", __osLeoAbnormalResume);
#endif
#ifdef NON_MATCHING
void __osLeoResume(void) {
    EventBinding *binding = &D_auto_803C7540[OS_EVENT_PI];
    OSMesgQueue *queue = binding->queue;
    s32 slot;

    if (queue == NULL || queue->validCount >= queue->msgCount) {
        return;
    }
    slot = (queue->first + queue->validCount) % queue->msgCount;
    queue->msg[slot] = binding->message;
    queue->validCount++;
    if (queue->mtqueue->next != NULL) {
        __osEnqueueThread(&D_801460F8, __osPopThread(&queue->mtqueue));
    }
}
#else
INCLUDE_ASM("span_1000", __osLeoResume);
#endif
