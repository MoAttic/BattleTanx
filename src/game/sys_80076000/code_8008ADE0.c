#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800E9538.h"
#include "shared/bt_externs.h"
#include "span_1000/code_8008F4EC.h"
#include "shared/bt_span_1000_code_8008011C.h"
#include "shared/bt_span_1000_code_8010BFDC.h"
#include "include_asm.h"

#include <ultra64.h>
s32 func_8008ADE0(s32 arg0) {
    switch (arg0) {
    case 2:
    case 4:
    case 12:
    case 13:
    case 17:
    case 24:
    case 27:
    case 29:
    case 30:
    case 34:
        return 0;
    default:
        return 1;
    }
}

INCLUDE_DATA("span_1000", D_800719E4);
#ifdef NON_MATCHING
void *func_8008AE18(s32 group, s32 kind, s32 size) {
    s16 index = D_802C13E0;
    EffectSlot *slot;

    if (index != -1) {
        slot = &D_802C3A30[index];
        D_802C13E0 = slot->header.next;
        if ((u8)group == 1) {
            slot->header.next = D_802C13E2;
            D_802C13E2 = index;
        } else {
            slot->header.next = D_802C13F6;
            D_802C13F6 = index;
        }
    } else {
        index = (u8)group ? D_802C13F4 : D_802C3A28;
        while (index != -1 && func_8008ADE0(D_802C3A30[index].header.kind)) {
            index = D_802C3A30[index].header.next;
        }
        if (index == -1) {
            return NULL;
        }
        slot = &D_802C3A30[index];
    }
    slot->header.kind = kind;
    slot->header.serial = D_80125C40++;
    return slot;
}
#else
INCLUDE_ASM("span_1000", func_8008AE18);
#endif

#ifdef NON_MATCHING
void *effectTakeFreeSlot(void) {
    EffectSlot *slot;

    if (D_802C13E0 == -1) {
        return NULL;
    }
    slot = &D_802C3A30[D_802C13E0];
    D_802C13E0 = slot->header.next;
    return slot;
}
#else
INCLUDE_ASM("span_1000", effectTakeFreeSlot);
#endif
#include "shared/bt_span_1000_code_8008B1F0.h"
#include "game/sys_80076000.h"



void func_8008B030(EffectSlot *node)
{
    s16 oldHead;

    oldHead = D_802C13E0;
    D_802C13E0 = node - D_802C3A30;
    node->header.next = oldHead;
}

void func_8008B080(void) {
    s16 index;

    index = D_802C13E0;
    while (index != -1) {
        index = D_802C3A30[index].header.next;
    }

    index = D_802C13F4;
    while (index != -1) {
        index = D_802C3A30[index].header.next;
    }

    index = D_802C13E2;
    while (index != -1) {
        index = D_802C3A30[index].header.next;
    }

    index = D_802C3A28;
    while (index != -1) {
        index = D_802C3A30[index].header.next;
    }

    index = D_802C13F6;
    while (index != -1) {
        index = D_802C3A30[index].header.next;
    }
}
#include "shared/bt_span_1000_code_8008B1F0.h"
#include "game/sys_80076000.h"



void func_8008B1F0(void) {
    s16 index;
    s32 next;

    for (index = D_802C13E2; index != -1; index = next) {
        next = D_802C3A30[index].header.next;
        D_802C3A30[index].header.next = D_802C13F4;
        D_802C13F4 = index;
        D_802C13E2 = next;
    }
    for (index = D_802C13F6; index != -1; index = next) {
        next = D_802C3A30[index].header.next;
        D_802C3A30[index].header.next = D_802C3A28;
        D_802C3A28 = index;
        D_802C13F6 = next;
    }
}

#ifdef NON_MATCHING
void func_8008B2C8(s32 mode) {
    s16 *link;
    s16 id;
    EffectSlot *slot;
    s32 action;

    func_8008B1F0();
    link = &D_802C13F4;
    while (*link != -1) {
        slot = &D_802C3A30[*link];
        action = 0;
        if (!D_80125C44[mode][slot->header.kind]) {
            link = &slot->header.next;
            continue;
        }
        D_802C3800[slot->header.kind].update(slot, &action);
        id = *link;
        slot = &D_802C3A30[id];
        switch (action) {
        case 2:
            slot->header.serial = 0;
            *link = slot->header.next;
            slot->header.next = D_802C13E0;
            D_802C13E0 = id;
            break;
        case 1:
            *link = slot->header.next;
            slot->header.next = D_802C3A28;
            D_802C3A28 = id;
            break;
        case 0:
            link = &slot->header.next;
            break;
        }
    }
    func_8008B1F0();
}
#else
INCLUDE_ASM("span_1000", func_8008B2C8);
#endif

#include "shared/bt_span_1000_code_8008B1F0.h"
#include "game/sys_80076000.h"



void func_8008B48C(void)
{
    s32 index;
    EffectSlot *effect;

    for (index = D_802C13F4; index != -1; index = D_802C3A30[index].header.next) {
        effect = &D_802C3A30[index];
        if (D_802C3800[effect->header.kind].draw) {
            D_802C3800[effect->header.kind].draw(effect);
        }
    }
    for (index = D_802C3A28; index != -1; index = D_802C3A30[index].header.next) {
        effect = &D_802C3A30[index];
        if (D_802C3800[effect->header.kind].draw) {
            D_802C3800[effect->header.kind].draw(effect);
        }
    }
    for (index = D_802C13E2; index != -1; index = D_802C3A30[index].header.next) {
        effect = &D_802C3A30[index];
        if (D_802C3800[effect->header.kind].draw) {
            D_802C3800[effect->header.kind].draw(effect);
        }
    }
    for (index = D_802C13F6; index != -1; index = D_802C3A30[index].header.next) {
        effect = &D_802C3A30[index];
        if (D_802C3800[effect->header.kind].draw) {
            D_802C3800[effect->header.kind].draw(effect);
        }
    }
}

#ifdef NON_MATCHING
static void effectNotifyList(s16 id) {
    EffectSlot *slot;
    QueryCallback callback;

    while (id != -1) {
        slot = &D_802C3A30[id];
        callback = D_802C3804[slot->header.kind].callback;
        if (callback) {
            callback((struct QueryResult *)slot, NULL, 4, NULL, NULL);
        }
        id = slot->header.next;
    }
}

void func_8008B66C(void) {
    effectNotifyList(D_802C13F4);
    effectNotifyList(D_802C3A28);
    effectNotifyList(D_802C13E2);
    effectNotifyList(D_802C13F6);
}
#else
INCLUDE_ASM("span_1000", func_8008B66C);
#endif

#ifdef NON_MATCHING
void func_8008B89C(void *object) {
    EffectSlot *slot = object;
    s16 index = slot - D_802C3A30;
    s16 *link = &D_802C3A28;
    s16 next;

    while (*link != index && *link != -1) {
        link = &D_802C3A30[*link].header.next;
    }
    if (*link == -1) {
        link = &D_802C13F6;
        while (*link != index && *link != -1) {
            link = &D_802C3A30[*link].header.next;
        }
    }
    if (*link != -1) {
        next = D_802C3A30[*link].header.next;
        D_802C3A30[*link].header.next = D_802C13E2;
        D_802C13E2 = *link;
        *link = next;
    }
}
#else
INCLUDE_ASM("span_1000", func_8008B89C);
#endif

#ifdef NON_MATCHING
#include "game/effect_callbacks.h"

void func_8008B9E8(void) {
    s32 i;

    bzero(D_802C3800, 46 * sizeof(EffectKind));
    bzero(D_802C3A30, 1024 * sizeof(EffectSlot));
    D_802C3800[1].update = (EffectUpdate)func_8008C9E4;
    D_802C3800[1].draw = (EffectDraw)func_8008CDB0;
    D_802C3800[1].event = (EffectEvent)func_8008CE9C;
    D_802C3800[22].update = (EffectUpdate)func_8008D768;
    D_802C3800[22].event = (EffectEvent)func_8008E228;
    D_802C3800[22].draw = (EffectDraw)func_8008DDCC;
    D_802C3800[2].update = (EffectUpdate)func_8008CF40;
    D_802C3800[2].draw = (EffectDraw)func_8008D588;
    D_802C3800[34].update = (EffectUpdate)func_8008E480;
    D_802C3800[34].draw = (EffectDraw)func_8008EBA0;
    D_802C3800[12].update = (EffectUpdate)func_800F0DE0;
    D_802C3800[12].draw = (EffectDraw)func_800F0E4C;
    D_802C3800[35].update = (EffectUpdate)func_800F16E4;
    D_802C3800[35].draw = (EffectDraw)func_800F1708;
    D_802C3800[36].update = (EffectUpdate)func_800F1CA0;
    D_802C3800[13].update = (EffectUpdate)func_800F1670;
    D_802C3800[24].update = (EffectUpdate)func_800F2614;
    D_802C3800[24].draw = (EffectDraw)func_800F26B4;
    D_802C3800[14].update = (EffectUpdate)func_800F2AE4;
    D_802C3800[14].draw = (EffectDraw)func_800F2D58;
    D_802C3800[15].update = (EffectUpdate)func_800F3490;
    D_802C3800[15].draw = (EffectDraw)func_800F3770;
    D_802C3800[25].update = (EffectUpdate)func_800F2ED4;
    D_802C3800[25].draw = (EffectDraw)func_800F2EFC;
    D_802C3800[32].update = (EffectUpdate)func_800F30C8;
    D_802C3800[32].draw = (EffectDraw)videoInterpolateFadeColor;
    D_802C3800[38].update = (EffectUpdate)func_800ED994;
    D_802C3800[28].update = (EffectUpdate)func_8010D59C;
    D_802C3800[39].draw = (EffectDraw)func_800EDE64;
    D_802C3800[42].draw = (EffectDraw)func_800EEE58;
    D_802C3800[40].update = (EffectUpdate)func_800EE164;
    D_802C3800[39].update = (EffectUpdate)func_800EDC64;
    D_802C3800[42].update = (EffectUpdate)func_800EDC64;
    D_802C3800[40].draw = (EffectDraw)func_800EE28C;
    D_802C3800[41].update = (EffectUpdate)func_800EE75C;
    D_802C3800[41].draw = (EffectDraw)func_800EE8B4;
    D_802C3800[41].event = (EffectEvent)func_800EECA0;
    D_802C3800[8].update = (EffectUpdate)func_8008EC80;
    D_802C3800[8].draw = (EffectDraw)func_8008EE04;
    D_802C3800[17].update = (EffectUpdate)func_8008FB1C;
    D_802C3800[17].draw = (EffectDraw)func_8008FC9C;
    D_802C3800[5].update = (EffectUpdate)func_80092734;
    D_802C3800[5].event = (EffectEvent)func_8009345C;
    D_802C3800[23].update = (EffectUpdate)func_800F2010;
    D_802C3800[23].event = (EffectEvent)func_800F2478;
    D_802C3800[18].update = (EffectUpdate)func_8008FD6C;
    D_802C3800[18].event = (EffectEvent)func_80090BE0;
    D_802C3800[0].update = (EffectUpdate)func_8009E3A4;
    D_802C3800[0].draw = (EffectDraw)func_8009EDAC;
    D_802C3800[0].event = (EffectEvent)func_8009F5E0;
    D_802C3800[26].update = (EffectUpdate)func_800A04F0;
    D_802C3800[26].draw = (EffectDraw)func_800A05A0;
    D_802C3800[26].event = (EffectEvent)func_800A0B8C;
    D_802C3800[27].update = (EffectUpdate)func_800A16C0;
    D_802C3800[27].draw = (EffectDraw)D_auto_800A0CE0;
    D_802C3800[27].event = (EffectEvent)func_800A2EA4;
    D_802C3800[3].update = (EffectUpdate)func_800913AC;
    if (func_8007AAF4()->unk0 != 8) {
        D_802C3800[3].draw = (EffectDraw)func_80090F94;
    }
    D_802C3800[3].event = (EffectEvent)func_800916B8;
    D_802C3800[6].update = (EffectUpdate)func_800EF440;
    D_802C3800[6].draw = (EffectDraw)func_800EF380;
    D_802C3800[6].event = (EffectEvent)func_800EFFC8;
    D_802C3800[4].update = (EffectUpdate)func_80093EF8;
    D_802C3800[4].draw = (EffectDraw)func_80093F34;
    D_802C3800[19].update = (EffectUpdate)func_80091D04;
    D_802C3800[19].draw = (EffectDraw)func_80091D10;
    D_802C3800[7].update = (EffectUpdate)func_800788EC;
    D_802C3800[7].event = (EffectEvent)func_80078D90;
    D_802C3800[30].update = (EffectUpdate)func_8010DF90;
    D_802C3800[29].update = (EffectUpdate)func_8010DC0C;
    D_802C3800[29].event = (EffectEvent)func_8010DDD4;
    D_802C3800[29].draw = (EffectDraw)func_8010D9B0;
    D_802C3800[9].update = (EffectUpdate)func_8009201C;
    D_802C3800[9].event = (EffectEvent)func_80093A5C;
    D_802C3800[33].update = (EffectUpdate)func_800F03B4;
    D_802C3800[33].event = (EffectEvent)func_800F0CF0;
    D_802C3800[33].draw = (EffectDraw)func_800F0294;
    D_802C3800[10].update = (EffectUpdate)func_800DD9E8;
    D_802C3800[10].draw = (EffectDraw)D_auto_800DD8B8;
    D_802C3800[11].update = (EffectUpdate)func_800E6754;
    D_802C3800[16].update = (EffectUpdate)D_auto_800ECC10;
    D_802C3800[16].event = (EffectEvent)func_800ED810;
    D_802C3800[20].event = (EffectEvent)func_800A74AC;
    D_802C3800[21].event = (EffectEvent)func_800A739C;
    D_802C3800[21].draw = (EffectDraw)func_800A6BE0;
    D_802C3800[21].update = (EffectUpdate)func_800A6900;
    D_802C3800[31].event = (EffectEvent)func_800A7614;
    D_802C3800[31].update = (EffectUpdate)func_800A7548;
    D_802C3800[43].update = (EffectUpdate)func_8010BEFC;
    D_802C3800[43].draw = (EffectDraw)func_8010CAE8;
    D_802C3800[45].update = (EffectUpdate)func_8010CC44;
    D_802C3800[45].draw = (EffectDraw)func_8010D388;

    D_802C3800[11].draw = NULL;
    D_802C3800[11].event = NULL;
    D_802C3800[44].update = NULL;
    D_802C3800[44].draw = NULL;
    func_80093D30();
    func_800A68E0();
    func_800EE4BC();
    for (i = 0; i < 1023; i++) {
        D_802C3A30[i].header.next = i + 1;
    }
    D_802C3A30[1023].header.next = -1;
    D_802C3A28 = -1;
    D_802C13F4 = -1;
    D_802C13E2 = -1;
    D_802C13F6 = -1;
    D_802C13E0 = 0;
    D_80125C40 = 0;
}
#else
INCLUDE_ASM("span_1000", func_8008B9E8);
#endif
#ifdef NON_MATCHING
void func_8008C09C(EffectSortEntry *entries, s32 count) {
    EffectSortEntry temp;
    s32 pivot;
    s32 left = 1;
    s32 right = count - 1;

    if (count < 2) {
        return;
    }
    if (count == 2) {
        if (entries[1].key < entries[0].key) {
            temp = entries[0];
            entries[0] = entries[1];
            entries[1] = temp;
        }
        return;
    }
    pivot = entries[0].key;
    while (left < right) {
        if (entries[left].key <= pivot) {
            left++;
        } else if (entries[right].key >= pivot) {
            right--;
        } else {
            temp = entries[left];
            entries[left] = entries[right];
            entries[right] = temp;
        }
    }
    if (entries[left].key >= pivot) {
        left--;
    }
    temp = entries[left];
    entries[left] = entries[0];
    entries[0] = temp;
    func_8008C09C(entries, left);
    func_8008C09C(entries + left + 1, count - left - 1);
}
#else
INCLUDE_ASM("span_1000", func_8008C09C);
#endif

#include "shared/bt_span_1000_code_8008B1F0.h"
#include "shared/audio_callbacks.h"
#include "span_1000/code_8008B48C.h"



              /* size 0x0 */


void func_8008C2DC(s32 arg0) {
    D_802C13F0 = arg0;
}

#ifdef NON_MATCHING
#include "shared/bt_span_1000_code_800F29F0.h"


static void effectCollectList(s16 id) {
    EffectSlot *slot;
    EffectSortEntry *entry;
    QueryCallback callback;
    PositionReport report;
    s32 dx, dz;

    while (id != -1) {
        slot = &D_802C3A30[id];
        report.valid = 0;
        callback = D_802C3804[slot->header.kind].callback;
        if (callback) {
            callback((struct QueryResult *)slot, NULL, 2, NULL, &report);
        }
        if (report.valid && D_auto_802C37FC != 768) {
            entry = &D_auto_802C13F8[D_auto_802C37FC++];
            entry->slot = slot;
            entry->serial = slot->header.serial;
            if (report.valid == 2) {
                entry->key = -1;
            } else {
                dx = D_auto_802C13EC - report.x;
                dz = D_auto_802C13E8 - report.z;
                entry->key = dx * dx + dz * dz;
            }
        }
        id = slot->header.next;
    }
}

void func_8008C2EC(void *position, s32 radius) {
    Vec3f *origin = position;
    u8 *color;

    D_auto_802C13EC = origin->x;
    D_auto_802C37FC = 0;
    D_auto_802C37F8 = 0;
    D_auto_802C13E8 = origin->z;
    effectCollectList(D_802C13F4);
    effectCollectList(D_802C3A28);
    func_8008C09C(D_auto_802C13F8, D_auto_802C37FC);
    D_auto_802C13E4 = 0;
    while (D_auto_802C13E4 < D_auto_802C37FC && D_auto_802C13F8[D_auto_802C13E4].key == -1) {
        D_auto_802C13E4++;
    }
    if (radius > 2000) {
        func_800F2E50(-1, -1, -1, 12, -1);
        if (!func_800EC644()) {
            color = D_auto_801259DC[func_8007AAF4()->unk4];
            func_800F3014(-30, -38, 0, color[0], color[1], color[2], 240, 0);
        }
    }
}
#else
INCLUDE_ASM("span_1000", func_8008C2EC);
#endif

#ifdef NON_MATCHING
typedef struct EffectRadius {
    PointZX origin;
    s32 squared;
    s32 value0C;
} EffectRadius;

static void effectNotifyRadius(EffectSortEntry *entry, EffectRadius *area) {
    EffectSlot *slot = entry->slot;
    QueryCallback callback;

    if (slot->header.serial == entry->serial) {
        callback = D_802C3804[slot->header.kind].callback;
        if (callback) {
            callback((struct QueryResult *)slot, NULL, 3, area, NULL);
        }
    }
}

void func_8008C6F0(s32 radius) {
    EffectRadius area;
    s32 i;
    s32 squared = radius * radius;

    area.origin.x = D_auto_802C13EC;
    area.origin.z = D_auto_802C13E8;
    area.squared = squared;
    area.value0C = D_802C13F0;
    for (i = 0; i < D_auto_802C37FC && D_auto_802C13F8[i].key == -1; i++) {
        effectNotifyRadius(&D_auto_802C13F8[i], &area);
    }
    while (D_auto_802C13E4 < D_auto_802C37FC && D_auto_802C13F8[D_auto_802C13E4].key <= squared) {
        effectNotifyRadius(&D_auto_802C13F8[D_auto_802C13E4], &area);
        D_auto_802C13E4++;
    }
}
#else
INCLUDE_ASM("span_1000", func_8008C6F0);
#endif

#ifdef NON_MATCHING
#include "shared/bt_span_1000_code_800F29F0.h"
#include "shared/bt_span_1000_code_8010527C.h"

void func_8008C8D0(f32 arg0, f32 arg1, s16 arg2) {
    f32 corners[8];
    void *temp_v0;

    temp_v0 = func_8008AD10(1, 1, 0x20);
    if (temp_v0 != 0) {
        (*(f32 *)((u8 *)(temp_v0) + 0xC)) = arg0;
        (*(f32 *)((u8 *)(temp_v0) + 0x10)) = arg1;
        (*(s16 *)((u8 *)(temp_v0) + 0x14)) = arg2;
        (*(s8 *)((u8 *)(temp_v0) + 0x1C)) = 1;
        corners[1] = (*(f32 *)((u8 *)(temp_v0) + 0xC)) - D_80071A70;
        corners[0] = (*(f32 *)((u8 *)(temp_v0) + 0x10)) - D_80071A70;
        corners[3] = (*(f32 *)((u8 *)(temp_v0) + 0xC)) + D_80071A70;
        corners[2] = (*(f32 *)((u8 *)(temp_v0) + 0x10)) - D_80071A70;
        corners[5] = (*(f32 *)((u8 *)(temp_v0) + 0xC)) + D_80071A70;
        corners[4] = (*(f32 *)((u8 *)(temp_v0) + 0x10)) + D_80071A70;
        corners[7] = (*(f32 *)((u8 *)(temp_v0) + 0xC)) - D_80071A70;
        corners[6] = (*(f32 *)((u8 *)(temp_v0) + 0x10)) + D_80071A70;
        (*(s32 *)((u8 *)(temp_v0) + 0x18)) = func_80106D00(temp_v0, (s32) (*(f32 *)((u8 *)(temp_v0) + 0xC)), (s32) (*(f32 *)((u8 *)(temp_v0) + 0x10)), 0x32, 0xF85F, 0, corners);
    }
}
#else
INCLUDE_ASM("span_1000", func_8008C8D0);
#endif

#ifdef NON_MATCHING
void func_8008C9E4(void *arg0, s32 *arg1) {
    f32 corners[8];
    f32 childCorners[8];
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f22;
    f32 temp_f24;
    f32 temp_f24_2;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f4;
    s16 temp_s2;
    s16 temp_s2_2;
    s32 temp_a0;
    void *temp_v0;
    void *temp_v0_2;

    if ((*(u8 *)((u8 *)(arg0) + 0x1C)) == 0) {
        *arg1 = 1;
        goto block_17;
    }
    temp_f22 = D_80071A74;
    (*(f32 *)((u8 *)(arg0) + 0xC)) = (f32) ((*(f32 *)((u8 *)(arg0) + 0xC)) + (func_800F3AE0((*(u16 *)((u8 *)(arg0) + 0x14))) * temp_f22));
    temp_f4 = (*(f32 *)((u8 *)(arg0) + 0xC));
    (*(f32 *)((u8 *)(arg0) + 0x10)) = (f32) ((*(f32 *)((u8 *)(arg0) + 0x10)) + (func_800F3B40((*(u16 *)((u8 *)(arg0) + 0x14))) * temp_f22));
    if (temp_f4 < D_auto_80071A78) {
        (*(f32 *)((u8 *)(arg0) + 0xC)) = (f32) (temp_f4 + D_auto_80071A7C);
    }
    temp_f2 = (*(f32 *)((u8 *)(arg0) + 0xC));
    if (D_auto_80071A80 < temp_f2) {
        (*(f32 *)((u8 *)(arg0) + 0xC)) = (f32) (temp_f2 - D_auto_80071A84);
    }
    temp_f2_2 = (*(f32 *)((u8 *)(arg0) + 0x10));
    if (temp_f2_2 < D_auto_80071A78) {
        (*(f32 *)((u8 *)(arg0) + 0x10)) = (f32) (temp_f2_2 + D_auto_80071A88);
    }
    if (D_auto_80071A80 < (*(f32 *)((u8 *)(arg0) + 0x10))) {
        (*(f32 *)((u8 *)(arg0) + 0x10)) = (f32) ((*(f32 *)((u8 *)(arg0) + 0x10)) - D_auto_80071A8C);
    }
    if ((*(s32 *)((u8 *)(arg0) + 0x18)) >= 0) {
        corners[1] = (*(f32 *)((u8 *)(arg0) + 0xC)) - temp_f22;
        corners[0] = (*(f32 *)((u8 *)(arg0) + 0x10)) - temp_f22;
        corners[3] = (*(f32 *)((u8 *)(arg0) + 0xC)) + temp_f22;
        corners[2] = (*(f32 *)((u8 *)(arg0) + 0x10)) - temp_f22;
        corners[5] = (*(f32 *)((u8 *)(arg0) + 0xC)) + temp_f22;
        corners[4] = (*(f32 *)((u8 *)(arg0) + 0x10)) + temp_f22;
        corners[7] = (*(f32 *)((u8 *)(arg0) + 0xC)) - temp_f22;
        corners[6] = (*(f32 *)((u8 *)(arg0) + 0x10)) + temp_f22;
        func_80106D08((*(s32 *)((u8 *)(arg0) + 0x18)), (s32) (*(f32 *)((u8 *)(arg0) + 0xC)), (s32) (*(f32 *)((u8 *)(arg0) + 0x10)), 0x32, 0, corners);
    }
    if ((f64) func_800F3880(D_auto_80071A90) < D_80071A98) {
        *arg1 = 2;
        temp_f20 = (*(f32 *)((u8 *)(arg0) + 0xC));
        temp_f24 = (*(f32 *)((u8 *)(arg0) + 0x10));
        temp_s2 = (*(u16 *)((u8 *)(arg0) + 0x14)) + 0x1020;
        temp_v0 = func_8008AD10(1, 1, 0x20);
        if (temp_v0 != 0) {
            (*(f32 *)((u8 *)(temp_v0) + 0xC)) = temp_f20;
            (*(f32 *)((u8 *)(temp_v0) + 0x10)) = temp_f24;
            (*(s16 *)((u8 *)(temp_v0) + 0x14)) = temp_s2;
            (*(s8 *)((u8 *)(temp_v0) + 0x1C)) = 1;
            childCorners[1] = (*(f32 *)((u8 *)(temp_v0) + 0xC)) - temp_f22;
            childCorners[0] = (*(f32 *)((u8 *)(temp_v0) + 0x10)) - temp_f22;
            childCorners[3] = (*(f32 *)((u8 *)(temp_v0) + 0xC)) + temp_f22;
            childCorners[2] = (*(f32 *)((u8 *)(temp_v0) + 0x10)) - temp_f22;
            childCorners[5] = (*(f32 *)((u8 *)(temp_v0) + 0xC)) + temp_f22;
            childCorners[4] = (*(f32 *)((u8 *)(temp_v0) + 0x10)) + temp_f22;
            childCorners[7] = (*(f32 *)((u8 *)(temp_v0) + 0xC)) - temp_f22;
            childCorners[6] = (*(f32 *)((u8 *)(temp_v0) + 0x10)) + temp_f22;
            (*(s32 *)((u8 *)(temp_v0) + 0x18)) = func_80106D00(temp_v0, (s32) (*(f32 *)((u8 *)(temp_v0) + 0xC)), (s32) (*(f32 *)((u8 *)(temp_v0) + 0x10)), 0x32, 0xF85F, 0, childCorners);
        }
        temp_f20_2 = (*(f32 *)((u8 *)(arg0) + 0xC));
        temp_f24_2 = (*(f32 *)((u8 *)(arg0) + 0x10));
        temp_s2_2 = (*(u16 *)((u8 *)(arg0) + 0x14)) - 0x1020;
        temp_v0_2 = func_8008AD10(1, 1, 0x20);
        if (temp_v0_2 != 0) {
            (*(f32 *)((u8 *)(temp_v0_2) + 0xC)) = temp_f20_2;
            (*(f32 *)((u8 *)(temp_v0_2) + 0x10)) = temp_f24_2;
            (*(s16 *)((u8 *)(temp_v0_2) + 0x14)) = temp_s2_2;
            (*(s8 *)((u8 *)(temp_v0_2) + 0x1C)) = 1;
            childCorners[1] = (*(f32 *)((u8 *)(temp_v0_2) + 0xC)) - temp_f22;
            childCorners[0] = (*(f32 *)((u8 *)(temp_v0_2) + 0x10)) - temp_f22;
            childCorners[3] = (*(f32 *)((u8 *)(temp_v0_2) + 0xC)) + temp_f22;
            childCorners[2] = (*(f32 *)((u8 *)(temp_v0_2) + 0x10)) - temp_f22;
            childCorners[5] = (*(f32 *)((u8 *)(temp_v0_2) + 0xC)) + temp_f22;
            childCorners[4] = (*(f32 *)((u8 *)(temp_v0_2) + 0x10)) + temp_f22;
            childCorners[7] = (*(f32 *)((u8 *)(temp_v0_2) + 0xC)) - temp_f22;
            childCorners[6] = (*(f32 *)((u8 *)(temp_v0_2) + 0x10)) + temp_f22;
            (*(s32 *)((u8 *)(temp_v0_2) + 0x18)) = func_80106D00(temp_v0_2, (s32) (*(f32 *)((u8 *)(temp_v0_2) + 0xC)), (s32) (*(f32 *)((u8 *)(temp_v0_2) + 0x10)), 0x32, 0xF85F, 0, childCorners);
        }
block_17:
        temp_a0 = (*(s32 *)((u8 *)(arg0) + 0x18));
        if (temp_a0 >= 0) {
            func_80107170(temp_a0);
        }
    }
}
#else
INCLUDE_ASM("span_1000", func_8008C9E4);
#endif

#ifdef NON_MATCHING
void func_8008CDB0(void *arg0) {
    s32 point[2];
    s32 transform[17];
    s32 i;
    s32 temp_a0;

    for (i = 0; i < 17; i++) {
        transform[i] = D_80071AA0[i];
    }
    func_800A76BC(transform, (*(s32 *)((u8 *)(arg0) + 0xC)), (*(s32 *)((u8 *)(arg0) + 0x10)), (*(u16 *)((u8 *)(arg0) + 0x14)));
    temp_a0 = func_800821C0();
    point[1] = (*(s32 *)((u8 *)(arg0) + 0xC));
    point[0] = (*(s32 *)((u8 *)(arg0) + 0x10));
    func_80084A74(temp_a0, D_auto_802D5A60, transform, 2, 0, point);
}
#else
INCLUDE_ASM("span_1000", func_8008CDB0);
#endif

#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void func_8008CE74(Unknown8008CE9C *effect, Unknown8010DAA0_1 *contact, s32 unused, s32 *result)
{
    switch (contact->value08) {
    case 2:
    case 0x16:
        *result = 0;
        effect->value1C = 0;
        break;
    }
}
void func_8008CE9C(Unknown8008CE9C *effect, Unknown8010DAA0_1 *contact, s32 event, s32 data, s32 *result)
{
    if (event != 0) {
        return;
    }
    switch (contact->value08) {
    case 2:
    case 0x16:
        *result = 0;
        effect->value1C = 0;
        break;
    }
}
INCLUDE_ASM("span_1000", func_8008CECC);
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_8008011C.h"
s32 func_8008CED0(void)
{
    u8 *context;
    u8 *table;
    u8 *group;
    u8 *entry;
    context = func_800821C0();
    table = *(u8 **)(context + 0x570) + D_802D5A36 * 0xC;
    group = *(u8 **)(context + 0x574) + *(u16 *)(table + 2) * 4;
    entry = *(u8 **)(context + 0x578) + *(u16 *)(group + 2) * 0xC;
    return *(s32 *)(context + 0x580) + *(s32 *)(entry + 4) * 8;
}

#ifdef NON_MATCHING
#include "game/effect_drawing.h"
s32 func_80085D84(f32, f32);
void func_80093D50(void *, f32, f32, s32, s32);

void func_8008CF40(QueryObject *arg0, s32 *arg1) {
    struct {
        u32 sp18;
        f32 sp1C;
        f32 sp20;
        f32 sp24;
        f32 sp28;
        f32 sp2C;
        f32 sp30;
        f32 sp34;
        f32 sp38;
        u8 reserved3C[4];
        f32 sp40;
        f32 sp44;
        f32 sp48;
        f32 sp4C;
        f32 sp50;
        f32 sp54;
        f32 sp58;
        u16 sp5C;
        u8 reserved5E[2];
        s32 sp60;
        s32 sp64;
        u8 sp68;
        u8 reserved69[7];
        u32 sp70;
        s32 sp74;
        s32 sp78;
        s32 sp7C;
        u8 tail[32];
    } local;
    Scene *temp_v0_2;
    Scene *temp_v0_3;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f12;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 var_f20;
    s16 temp_a1;
    s16 temp_v1_2;
    s32 temp_f0_3;
    s32 temp_f0_4;
    s32 temp_f2;
    s32 temp_v1;
    s32 var_a0;
    s32 var_s1;
    s32 var_s2;
    u16 temp_v0;

    var_s1 = 0;
    temp_v0 = (*(u16 *)((u8 *)(arg0) + 0x2A)) - 1;
    (*(u16 *)((u8 *)(arg0) + 0x2A)) = temp_v0;
    var_s2 = 1;
    if ((temp_v0 << 0x10) > 0) {
        local.sp4C = (*(f32 *)((u8 *)(arg0) + 0xC));
        local.sp48 = (*(f32 *)((u8 *)(arg0) + 0x14));
        local.sp44 = (*(f32 *)((u8 *)(arg0) + 0xC)) + ((*(f32 *)((u8 *)(arg0) + 0x1C)) * D_801257B0);
        local.sp40 = (*(f32 *)((u8 *)(arg0) + 0x14)) + (arg0->index * D_801257B0);
        (*(f32 *)((u8 *)(arg0) + 0x1C)) = (f32) ((*(f32 *)((u8 *)(arg0) + 0x1C)) + ((*(f32 *)((u8 *)(arg0) + 0x24)) * D_801257B0));
        arg0->index += (*(f32 *)((u8 *)(arg0) + 0x20)) * D_801257B0;
        if ((*(s16 *)((u8 *)(arg0) + 0x2E)) != 1) {
            local.sp30 = local.sp44;
            local.sp38 = local.sp40;
            local.sp34 = (*(f32 *)((u8 *)(arg0) + 0x10));
            temp_a1 = (*(s16 *)((u8 *)(arg0) + 0x30));
            if (temp_a1 != 0) {
                func_800ED8C0((Unknown800ED8C0 *) &local.sp30, (s32) temp_a1);
            }
        }
        if (func_8010874C(&local.sp48, &local.sp40, 4, &local.sp18, (*(u32 *)((u8 *)(arg0) + 0x34))) != 0) {
            local.sp20 = ((*(f32 *)((u8 *)(arg0) + 0x10)) - D_auto_80071B04) + func_800F3880(D_80071B00);
            if (local.sp18 >= 4U) {
                if (local.sp18 != (*(u32 *)((u8 *)(arg0) + 0x34))) {
                    local.sp70 = (*(u32 *)((u8 *)(&D_auto_80071AF0) + 0));
                    local.sp74 = (*(s32 *)((u8 *)(&D_auto_80071AF0) + 4));
                    local.sp78 = (*(s32 *)((u8 *)(&D_auto_80071AF0) + 8));
                    local.sp7C = (*(s32 *)((u8 *)(&D_auto_80071AF0) + 0xC));
                    local.sp50 = local.sp1C;
                    local.sp54 = local.sp20;
                    local.sp58 = local.sp24;
                    local.sp5C = (*(u16 *)((u8 *)(arg0) + 0x28));
                    local.sp60 = (s32) (*(u8 *)((u8 *)(arg0) + 0x2C));
                    local.sp64 = (s32) (*(u8 *)((u8 *)(arg0) + 0x2D));
                    local.sp68 = (*(u8 *)((u8 *)(arg0) + 0x32));
                    temp_v1 = (*(s32 *)((u8 *)(local.sp18) + 8));
                    if (D_802C3804[temp_v1].callback != NULL) {
                        D_802C3804[temp_v1].callback((QueryResult *) local.sp18, arg0, 0, &local.sp50, &local.sp70);
                    }
                    switch (local.sp70) {
                    case 0:
                        var_s1 = 1;
                        break;
                    case 6:
                        var_s1 = 1;
                        var_s2 = 0;
                        break;
                    case 2:
                        var_s1 = 1;
                        if ((*(s16 *)((u8 *)(arg0) + 0x2E)) != 1) {
                            temp_v0_2 = func_800821C0();
                            func_80093D50(&local.sp1C, local.sp2C, local.sp28, local.sp18, temp_v0_2->parts + ((*(s32 *)((u8 *)((temp_v0_2->modelParts + ((*(u16 *)((u8 *)((temp_v0_2->modelGroups + ((*(u16 *)((u8 *)((temp_v0_2->modelRefs + (D_802D5A36 * 0xC))) + 2)) * 4))) + 2)) * 0xC))) + 4)) * 8));
                        }
                        break;
                    case 7:
                        temp_f0 = (*(f32 *)((u8 *)(arg0) + 0x1C));
                        temp_f2 = arg0->index;
                        temp_f12 = (temp_f0 * temp_f0) + ((*(f32 *)&temp_f2) * (*(f32 *)&temp_f2));
                        var_f20 = sqrtf(temp_f12);
                        (*(u16 *)((u8 *)(arg0) + 0x28)) = (u16) local.sp7C;
                        if (var_f20 != var_f20) {
                            var_f20 = sqrtf(temp_f12);
                        }
                        (*(f32 *)((u8 *)(arg0) + 0x1C)) = (f32) (var_f20 * func_800F3AE0((u32) (*(u16 *)((u8 *)(arg0) + 0x28))));
                        temp_f0_2 = var_f20 * func_800F3B40((u32) (*(u16 *)((u8 *)(arg0) + 0x28)));
                        (*(f32 *)((u8 *)(arg0) + 0x24)) = 0.0f;
                        (*(f32 *)((u8 *)(arg0) + 0x20)) = 0.0f;
                        (*(u8 *)((u8 *)(arg0) + 0x2D)) = 0xFFU;
                        arg0->index = (*(s32 *)&temp_f0_2);
                        local.sp44 = (*(f32 *)((u8 *)(arg0) + 0xC));
                        local.sp40 = (*(f32 *)((u8 *)(arg0) + 0x14));
                        (*(u32 *)((u8 *)(arg0) + 0x34)) = local.sp18;
                        break;
                    }
                }
            } else {
                var_s1 = 1;
                if (((*(s16 *)((u8 *)(arg0) + 0x2E)) != 1) && (local.sp18 != 1)) {
                    temp_v0_3 = func_800821C0();
                    func_80093D50(&local.sp1C, local.sp2C, local.sp28, 0U, temp_v0_3->parts + ((*(s32 *)((u8 *)((temp_v0_3->modelParts + ((*(u16 *)((u8 *)((temp_v0_3->modelGroups + ((*(u16 *)((u8 *)((temp_v0_3->modelRefs + (D_802D5A36 * 0xC))) + 2)) * 4))) + 2)) * 0xC))) + 4)) * 8));
                }
                if (local.sp18 == 2) {
                    playerShowTimedMessage(playerGetRecord((u16) (*(u8 *)((u8 *)(arg0) + 0x2D))), 0x25, 3.0f);
                }
            }
        }
        if (var_s1 != 0) {
            *arg1 = 2;
            if (var_s2 != 0) {
                if ((*(s16 *)((u8 *)(arg0) + 0x2E)) == 1) {
                    var_a0 = *(&D_auto_80125CD0 + (func_800F38F4() & 3));
                } else if ((local.sp18 >= 4U) && (var_a0 = 0xE, ((*(s32 *)((u8 *)(local.sp18) + 8)) == 0))) {

                } else {
                    var_a0 = 3;
                }
                func_80085B4C(var_a0, local.sp1C, local.sp24);
                temp_v1_2 = (*(s16 *)((u8 *)(arg0) + 0x2E));
                switch (temp_v1_2) {
                case 0:
                    temp_f2_2 = (*(f32 *)((u8 *)(arg0) + 0x1C));
                    temp_f0_3 = arg0->index;
                    temp_f6 = sqrtf((temp_f2_2 * temp_f2_2) + ((*(f32 *)&temp_f0_3) * (*(f32 *)&temp_f0_3)));
                    local.sp1C -= ((*(f32 *)((u8 *)(arg0) + 0x1C)) * D_auto_80071B08) / temp_f6;
                    local.sp24 -= ((*(f32 *)&arg0->index) * D_auto_80071B08) / temp_f6;
                    func_800ED8C0((Unknown800ED8C0 *) &local.sp1C, 0xB);
                    return;
                case 2:
                    func_800ED8C0((Unknown800ED8C0 *) &local.sp1C, 9);
                    return;
                case 1:
                    if ((local.sp18 < 3U) || ((*(s32 *)((u8 *)(local.sp18) + 8)) != 0)) {
                        temp_f2_3 = (*(f32 *)((u8 *)(arg0) + 0x1C));
                        temp_f0_4 = arg0->index;
                        temp_f6_2 = sqrtf((temp_f2_3 * temp_f2_3) + ((*(f32 *)&temp_f0_4) * (*(f32 *)&temp_f0_4)));
                        local.sp1C -= ((*(f32 *)((u8 *)(arg0) + 0x1C)) * D_auto_80071B0C) / temp_f6_2;
                        local.sp24 -= ((*(f32 *)&arg0->index) * D_auto_80071B0C) / temp_f6_2;
                    }
                    func_800ED8C0((Unknown800ED8C0 *) &local.sp1C, 0x17);
                    return;
                }
            }
        } else {
            (*(f32 *)((u8 *)(arg0) + 0xC)) = local.sp44;
            (*(f32 *)((u8 *)(arg0) + 0x14)) = local.sp40;
            if (func_80085D84(local.sp44, local.sp40) == 0) {
                goto block_55;
            }
        }
    } else {
block_55:
        *arg1 = 2;
    }
}
#else
INCLUDE_ASM("span_1000", func_8008CF40);
#endif
#ifdef NON_MATCHING
void func_8008D588(void *arg0) {
    struct {
        s32 sp18;
        s32 sp1C;
        s32 sp20;
        u8 reserved24[0x44];
    } local;
    s32 *var_a2;
    s32 *var_a3;
    s32 temp_a0;

    var_a3 = &local.sp20;
    var_a2 = &D_80071B10;
    do {
        (*(s32 *)((u8 *)(var_a3) + 0)) = (*(s32 *)((u8 *)(var_a2) + 0));
        (*(s32 *)((u8 *)(var_a3) + 4)) = (s32) (*(s32 *)((u8 *)(var_a2) + 4));
        (*(s32 *)((u8 *)(var_a3) + 8)) = (s32) (*(s32 *)((u8 *)(var_a2) + 8));
        (*(s32 *)((u8 *)(var_a3) + 0xC)) = (s32) (*(s32 *)((u8 *)(var_a2) + 0xC));
        var_a2 += 4;
        var_a3 += 4;
    } while (var_a2 != (&D_80071B10 + 0x40));
    *var_a3 = *var_a2;
    if ((*(s16 *)((u8 *)(arg0) + 0x2E)) == 1) {
        func_800A7744(&local.sp20, (*(s32 *)((u8 *)(arg0) + 0xC)), (*(s32 *)((u8 *)(arg0) + 0x10)), (*(s32 *)((u8 *)(arg0) + 0x14)), (s32) (*(u16 *)((u8 *)(arg0) + 0x28)));
        temp_a0 = func_800821C0();
        local.sp1C = (*(s32 *)((u8 *)(arg0) + 0xC));
        local.sp18 = (*(s32 *)((u8 *)(arg0) + 0x14));
        func_80084A74(temp_a0, D_auto_802D5A78, &local.sp20, 3, 0, &local.sp18);
    }
}
#else
INCLUDE_ASM("span_1000", func_8008D588);
#endif
#include "span_1000/code_8008F4EC.h"
#include "shared/bt_records.h"
#include "shared/bt_externs.h"

s32 func_8008D660(f32 *pos, f32 *pairA, f32 *pairB, s16 value28, u8 value2D,
                                u8 value2C, u16 value2E, u16 value30, s32 value34, u8 value32)
{
    Unknown8008D660 *effect;

    effect = func_8008AD10(1, 2, sizeof(Unknown8008D660));
    if (effect == 0) {
        return -1;
    }
    effect->value32 = value32;
    effect->value2E = value2E;
    effect->value30 = value30;
    effect->value0C = pos[0];
    effect->value10 = pos[1];
    effect->value14 = pos[2];
    effect->value1C = pairA[1];
    effect->value18 = pairA[0];
    effect->value24 = pairB[1];
    effect->value20 = pairB[0];
    effect->value2C = value2C;
    effect->value28 = value28;
    effect->value2A = 0x70;
    effect->value2D = value2D;
    effect->value34 = value34;
    return 0;
}
#ifdef NON_MATCHING
#include "game/impact_data.h"
void *controllerReadMirrored(u8);
s32 func_800A4F44(PlayerRecord *);

void func_8008D768(QueryObject *arg0, s32 *arg1) {
    struct {
        u32 sp20;
        f32 sp24;
        f32 sp28;
        f32 sp2C;
        f32 sp30;
        f32 sp34;
        f32 sp38;
        f32 sp3C;
        f32 sp40;
        u8 reserved44[4];
        f32 sp48;
        f32 sp4C;
        f32 sp50;
        f32 sp54;
        f32 sp58;
        f32 sp5C;
        f32 sp60;
        u16 sp64;
        u8 reserved66[2];
        s32 sp68;
        s32 sp6C;
        s8 sp70;
        u8 reserved71[7];
        u32 sp78;
        s32 sp7C;
        s32 sp80;
        s32 sp84;
        u8 tail[32];
    } local;
    PlayerRecord *temp_v0;
    Scene *temp_v0_2;
    Scene *temp_v0_3;
    f32 temp_f0;
    f32 temp_f20;
    f32 temp_f2;
    f32 temp_f2_2;
    s16 temp_a1;
    s32 temp_v1_2;
    s32 var_a0;
    s32 var_s2;
    s32 var_s5;
    s32 var_v1;
    u16 temp_v1;
    void *var_s3;

    temp_v0 = playerGetRecord((u16) (*(u8 *)((u8 *)(arg0) + 0x26)));
    var_s2 = 0;
    var_s5 = 1;
    temp_v1 = (*(u16 *)((u8 *)(arg0) + 0x22)) - 1;
    (*(u16 *)((u8 *)(arg0) + 0x22)) = temp_v1;
    if ((temp_v1 << 0x10) > 0) {
        if ((*(u8 *)((u8 *)(arg0) + 0x24)) != 0) {
            var_s3 = NULL;
            if ((*(u8 *)((u8 *)(arg0) + 0x27)) != 0) {
                var_s3 = controllerReadMirrored((*(u8 *)((u8 *)(arg0) + 0x26)));
                if ((*(s32 *)((u8 *)(var_s3) + 0xC)) & temp_v0->controlFlags[1]) {
                    (*(u8 *)((u8 *)(arg0) + 0x27)) = 0U;
                    if ((temp_v0->isAi == 0) && (temp_v0->camera.anchor == arg0)) {
                        func_800A4F44(temp_v0);
                    }
                } else {
                    temp_f2 = (f32) ((*(s8 *)((u8 *)(var_s3) + 0)) * 0xA) * D_801257B0;
                    if (D_80071B54 <= temp_f2) {
                        var_v1 = (s32) (temp_f2 - D_80071B54) | 0x80000000;
                    } else {
                        var_v1 = (s32) temp_f2;
                    }
                    (*(u16 *)((u8 *)(arg0) + 0x1C)) = (u16) ((*(u16 *)((u8 *)(arg0) + 0x1C)) - var_v1);
                    temp_f2_2 = (f32) ((*(s8 *)((u8 *)(var_s3) + 0)) * -0xA) * D_801257B0;
                    if (D_auto_80071B58 <= temp_f2_2) {
                        (*(s16 *)((u8 *)(arg0) + 0x1E)) = (s16) ((s32) (temp_f2_2 - D_auto_80071B58) | 0x80000000);
                    } else {
                        (*(s16 *)((u8 *)(arg0) + 0x1E)) = (s16) (s32) temp_f2_2;
                    }
                }
            }
            local.sp54 = (*(f32 *)((u8 *)(arg0) + 0xC));
            local.sp50 = (*(f32 *)((u8 *)(arg0) + 0x14));
            local.sp4C = (*(f32 *)((u8 *)(arg0) + 0xC)) + (arg0->index * func_800F3AE0((u32) (*(u16 *)((u8 *)(arg0) + 0x1C))) * D_801257B0);
            temp_f0 = (*(f32 *)((u8 *)(arg0) + 0x14)) + (arg0->index * func_800F3B40((u32) (*(u16 *)((u8 *)(arg0) + 0x1C))) * D_801257B0);
            local.sp38 = local.sp4C;
            local.sp48 = temp_f0;
            local.sp40 = temp_f0;
            local.sp3C = (*(f32 *)((u8 *)(arg0) + 0x10));
            if ((*(u8 *)((u8 *)(arg0) + 0x46)) != 0) {
                temp_f20 = D_auto_80071B5C;
                local.sp38 += func_800F3AE0((u32) (*(u16 *)((u8 *)(arg0) + 0x1C))) * temp_f20;
                local.sp40 += func_800F3B40((u32) (*(u16 *)((u8 *)(arg0) + 0x1C))) * temp_f20;
            }
            temp_a1 = (*(s16 *)((u8 *)(arg0) + 0x20));
            if (temp_a1 != 0) {
                func_800ED8C0((Unknown800ED8C0 *) &local.sp38, (s32) temp_a1);
            }
            if (func_8010874C(&local.sp50, &local.sp48, 4, &local.sp20, (*(s32 *)((u8 *)(arg0) + 0x40))) != 0) {
                local.sp28 = ((*(f32 *)((u8 *)(arg0) + 0x10)) - D_auto_80071B64) + func_800F3880(D_auto_80071B60);
                if (local.sp20 >= 4U) {
                    local.sp78 = (*(u32 *)((u8 *)(&D_auto_80071AF0) + 0));
                    local.sp7C = (*(s32 *)((u8 *)(&D_auto_80071AF0) + 4));
                    local.sp80 = (*(s32 *)((u8 *)(&D_auto_80071AF0) + 8));
                    local.sp84 = (*(s32 *)((u8 *)(&D_auto_80071AF0) + 0xC));
                    local.sp58 = local.sp24;
                    local.sp5C = local.sp28;
                    local.sp60 = local.sp2C;
                    local.sp64 = (*(u16 *)((u8 *)(arg0) + 0x1C));
                    local.sp68 = (s32) (*(u8 *)((u8 *)(arg0) + 0x25));
                    local.sp70 = 1;
                    local.sp6C = (s32) (*(u8 *)((u8 *)(arg0) + 0x26));
                    temp_v1_2 = (*(s32 *)((u8 *)(local.sp20) + 8));
                    if (D_802C3804[temp_v1_2].callback != NULL) {
                        D_802C3804[temp_v1_2].callback((QueryResult *) local.sp20, arg0, 0, &local.sp58, &local.sp78);
                    }
                    switch (local.sp78) {
                    case 0:
                        var_s2 = 1;
                        break;
                    case 7:
                        var_s2 = 1;
                        break;
                    case 6:
                        var_s2 = 1;
                        var_s5 = 0;
                        break;
                    case 2:
                        var_s2 = 1;
                        temp_v0_2 = func_800821C0();
                        func_80093D50(&local.sp24, local.sp34, local.sp30, local.sp20, temp_v0_2->parts + ((*(s32 *)((u8 *)((temp_v0_2->modelParts + ((*(u16 *)((u8 *)((temp_v0_2->modelGroups + ((*(u16 *)((u8 *)((temp_v0_2->modelRefs + (D_802D5A36 * 0xC))) + 2)) * 4))) + 2)) * 0xC))) + 4)) * 8));
                        break;
                    }
                } else {
                    var_s2 = 1;
                    if (local.sp20 != 1) {
                        temp_v0_3 = func_800821C0();
                        func_80093D50(&local.sp24, local.sp34, local.sp30, 0U, temp_v0_3->parts + ((*(s32 *)((u8 *)((temp_v0_3->modelParts + ((*(u16 *)((u8 *)((temp_v0_3->modelGroups + ((*(u16 *)((u8 *)((temp_v0_3->modelRefs + (D_802D5A36 * 0xC))) + 2)) * 4))) + 2)) * 0xC))) + 4)) * 8));
                    }
                    if (local.sp20 == 2) {
                        playerShowTimedMessage(playerGetRecord((u16) (*(u8 *)((u8 *)(arg0) + 0x26))), 0x25, 3.0f);
                    }
                }
            }
            if (var_s2 != 0) {
                (*(u16 *)((u8 *)(arg0) + 0x22)) = 0xFU;
                (*(u8 *)((u8 *)(arg0) + 0x24)) = 0U;
                if (var_s5 != 0) {
                    if ((local.sp20 >= 4U) && (var_a0 = 0xE, ((*(s32 *)((u8 *)(local.sp20) + 8)) == 0))) {

                    } else {
                        var_a0 = 3;
                    }
                    func_80085B4C(var_a0, local.sp24, local.sp2C);
                    func_800ED8C0((Unknown800ED8C0 *) &local.sp24, 0xB);
                }
            } else if (func_80085D84(local.sp4C, local.sp48) == 0) {
                func_800ED8C0((Unknown800ED8C0 *) &arg0->prefix[0xC], 0xB);
                *arg1 = 2;
            } else {
                (*(f32 *)((u8 *)(arg0) + 0xC)) = local.sp4C;
                (*(f32 *)((u8 *)(arg0) + 0x14)) = local.sp48;
            }
            if (((*(u8 *)((u8 *)(arg0) + 0x27)) != 0) && ((*(s16 *)((u8 *)(arg0) + 0x44)) > 0) && ((*(s32 *)((u8 *)(var_s3) + 8)) & temp_v0->controlFlags[0])) {
                if (func_800F0FD8(&arg0->prefix[0xC], (*(u16 *)((u8 *)(arg0) + 0x1C)), (*(u8 *)((u8 *)(arg0) + 0x26)), 0x12, (s32) (*(u8 *)((u8 *)(arg0) + 0x25)), 5, (s32) arg0, 1) >= 0) {
                    func_80085B4C(9, (*(f32 *)((u8 *)(arg0) + 0xC)), (*(f32 *)((u8 *)(arg0) + 0x14)));
                    (*(s16 *)((u8 *)(arg0) + 0x44)) = (s16) ((u16) (*(s16 *)((u8 *)(arg0) + 0x44)) - 1);
                }
            }
        }
    } else {
        *arg1 = 2;
    }
    if ((*arg1 == 2) && (temp_v0->isAi == 0) && (temp_v0->camera.anchor == arg0)) {
        func_800A4F44(temp_v0);
    }
}
#else
INCLUDE_ASM("span_1000", func_8008D768);
#endif
#ifdef NON_MATCHING
void func_8008DDCC(void *arg0) {
    struct {
        f32 sp18;
        f32 sp1C;
        EffectMatrix16 sp20;
        u8 reserved24[0x44];
        EffectMatrix16 sp68;
        u8 reserved6C[0x3C];
    } local;
    EffectMatrix16 *var_a3;
    f32 *var_a2;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_v1;

    var_a3 = &local.sp20;
    var_a2 = &D_80071B10;
    do {
        var_a3->m[0][0] = (*(f32 *)((u8 *)(var_a2) + 0));
        var_a3->m[0][1] = (*(f32 *)((u8 *)(var_a2) + 4));
        var_a3->m[0][2] = (*(f32 *)((u8 *)(var_a2) + 8));
        var_a3->m[0][3] = (*(f32 *)((u8 *)(var_a2) + 0xC));
        var_a2 += 4;
        var_a3 += 0x10;
    } while (var_a2 != (&D_80071B10 + 0x40));
    var_a3->m[0][0] = *var_a2;
    if ((*(u8 *)((u8 *)(arg0) + 0x24)) != 0) {
        func_800A76A0(&local.sp20, arg0 + 0xC);
        func_800A82B8(&local.sp20, &local.sp68, ~((*(u16 *)((u8 *)(arg0) + 0x1E)) * 6) & 0xFFFF);
        func_800A841C((f32 (*)[4]) &local.sp68, (f32 (*)[4]) &local.sp20, (*(u16 *)((u8 *)(arg0) + 0x1C)));
        if (((*(u8 *)((u8 *)(arg0) + 0x46)) != 0) && ((*(s16 *)((u8 *)(arg0) + 0x44)) >= 0)) {
            func_800A823C((f32 (*)[4]) &local.sp20, D_80071B68, D_80071B68, D_80071B68);
        }
        temp_v0 = func_800821C0();
        var_v1 = D_801B4AA8;
        local.sp1C = (*(f32 *)((u8 *)(arg0) + 0xC));
        local.sp18 = (*(f32 *)((u8 *)(arg0) + 0x14));
        if (var_v1 < 0) {
            var_v1 += 7;
        }
        temp_v0_2 = var_v1 >> 3;
        func_80084A74(temp_v0, D_auto_802D5AB2, &local.sp20, 3, temp_v0_2 - (((s32) (temp_v0_2 + ((u32) var_v1 >> 0x1F)) >> 1) * 2), &local.sp18);
    }
}
#else
INCLUDE_ASM("span_1000", func_8008DDCC);
#endif
#include "shared/bt_span_1000_code_8008B1F0.h"
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_800A7ABC.h"
#include "span_1000/code_8008F4EC.h"









EffectKind16 *func_8008DF2C(Vec3f *pos, f32 speed, u16 angle, s8 arg3, u8 arg4, u16 arg5, u8 useLocalPoints,
                                   Vec3f *start, Vec3f *end, s32 arg9, s16 arg10)
{
    EffectMatrix16 rotation;
    EffectMatrix16 inverse;
    Vec3f startOffset;
    Vec3f endOffset;
    EffectKind16 *e;

    e = func_8008AD10(1, 0x16, 0x48);
    if (e == 0) {
        return 0;
    }
    e->value20 = arg5;
    e->pos.x = pos->x;
    e->pos.y = pos->y;
    e->pos.z = pos->z;
    if (arg10 != 0) {
        f32 divisor = D_80071BAC;

        if (arg10 < 0) {
            divisor = D_80071BB0;
        }
        e->speed = speed / divisor;
    } else {
        e->speed = speed;
    }
    e->value25 = arg4;
    e->angle = angle;
    e->value22 = arg10 ? 8000 : 400;
    e->value26 = arg3;
    e->value27 = 1;
    e->value24 = 1;
    e->value1E = 0;
    e->value40 = arg9;
    e->value44 = arg10;
    e->value46 = arg10 != 0;
    if (useLocalPoints) {
        rotation = D_80071B6C;
        inverse = D_80071B6C;
        func_800A82B8(&rotation, &inverse, ~(e->value1E * 3));
        func_800A841C(&inverse, &rotation, e->angle);
        func_800A81F0(rotation.m, inverse.m);
        startOffset.x = start->x - e->pos.x;
        startOffset.y = start->y - e->pos.y;
        startOffset.z = start->z - e->pos.z;
        endOffset.x = end->x - e->pos.x;
        endOffset.y = end->y - e->pos.y;
        endOffset.z = end->z - e->pos.z;
        func_800A7BE8(&inverse, &startOffset, &e->localStart);
        func_800A7BE8(&inverse, &endOffset, &e->localEnd);
    }
    return e;
}

void func_8008E1BC(Unknown8008E1BC *record, s32 unused1, s32 unused2, void *target)
{
    Unknown8008E1BC_1 matrix;

    func_800A76A0(target, record->value0C);
    func_800A82B8(target, &matrix, ~(record->value1E * 3) & 0xFFFF);
    func_800A841C(&matrix, target, record->value1C);
}
void func_8008E228(Unknown8008E1BC *record, s32 unused, s32 enabled,
                                       s32 unused3, void *target)
{
    Unknown8008E1BC_1 matrix;

    if (enabled == 1) {
        func_800A76A0(target, record->value0C);
        func_800A82B8(target, &matrix, ~(record->value1E * 3) & 0xFFFF);
        func_800A841C(&matrix, target, record->value1C);
    }
}
#ifdef NON_MATCHING
typedef struct RayEffect {
    EffectHeader header;
    f32 position[3], velocity[3];
    s32 age;
    f32 distance;
    s32 owner;
    s16 angle, value32;
    u8 value34, value35, enabled, value37, value38;
} RayEffect;


s32 func_8008E29C(f32 *origin, f32 *velocity, f32 speed, s16 angle, u8 value38,
                  u8 value37, u16 value34, u16 value35, s32 owner, u8 enabled) {
    RayEffect *effect = func_8008AD10(1, 0x22, sizeof(RayEffect));
    f32 start[2], end[2], hit[6];
    f32 dx, dz;

    if (effect == NULL) {
        return -1;
    }
    effect->enabled = enabled != 0;
    effect->value34 = value34;
    effect->value35 = value35;
    effect->position[0] = origin[0];
    effect->position[1] = origin[1];
    effect->position[2] = origin[2];
    effect->velocity[1] = velocity[1];
    effect->velocity[2] = speed;
    effect->value37 = value37;
    effect->angle = angle;
    effect->value32 = 0x70;
    effect->value38 = value38;
    effect->owner = owner;
    effect->age = 0;
    effect->distance = D_80071BB4;
    effect->velocity[0] = velocity[0];
    start[1] = origin[0];
    start[0] = origin[2];
    end[1] = origin[0] + func_800F3AE0(angle) * D_auto_80071BB8;
    end[0] = origin[2] + func_800F3B40(angle) * D_auto_80071BB8;
    if (func_8010874C(start, end, 4, hit, effect->owner)) {
        dx = hit[1] - start[1];
        dz = hit[3] - start[0];
        effect->distance = sqrtf(dx * dx + dz * dz);
    }
    return 0;
}
#else
INCLUDE_ASM("span_1000", func_8008E29C);
#endif

#ifdef NON_MATCHING
#include "game/contact_data.h"

void func_8008E480(QueryObject *arg0, s32 *arg1) {
    struct {
        f32 sp30;
        f32 sp34;
        f32 sp38;
        u8 reserved3C[4];
        f32 sp40;
        f32 sp44;
        f32 sp48;
        f32 sp4C;
        f32 sp50;
        f32 sp54;
        f32 sp58;
        u16 sp5C;
        u8 reserved5E[2];
        s32 sp60;
        s32 sp64;
        s8 sp68;
        u8 reserved69[7];
        u32 sp70;
        s32 sp74;
        s32 sp78;
        s32 sp7C;
        f32 sp80;
        f32 sp84;
        f32 sp88;
        u8 reserved8C[4];
        f32 sp90;
        f32 sp94;
        f32 sp98;
        f32 sp9C;
        f32 spA0;
        f32 spA4;
        u8 tail[32];
    } local;
    struct { u32 object; f32 x, y, z, normalX, normalZ; } hit, otherHit;
    s32 var_a2;
    Scene *temp_v0_2;
    Scene *temp_v0_4;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f12;
    f32 temp_f20;
    f32 temp_f2;
    f64 temp_f20_2;
    s32 temp_v1;
    s32 var_a0;
    s32 var_s1;
    s32 var_s2;
    u16 temp_v0;
    u32 temp_s0_2;
    u8 temp_a1;
    u8 temp_s0;
    u8 temp_s2;
    u8 temp_s3;
    u8 temp_v1_2;
    void *temp_v0_3;

    var_s1 = 0;
    temp_v0 = (*(u16 *)((u8 *)(arg0) + 0x32)) - 1;
    (*(u16 *)((u8 *)(arg0) + 0x32)) = temp_v0;
    var_s2 = 1;
    if ((temp_v0 << 0x10) > 0) {
        local.sp4C = (*(f32 *)((u8 *)(arg0) + 0xC));
        local.sp48 = (*(f32 *)((u8 *)(arg0) + 0x14));
        local.sp44 = (*(f32 *)((u8 *)(arg0) + 0xC)) + ((*(f32 *)((u8 *)(arg0) + 0x1C)) * D_801257B0);
        local.sp40 = (*(f32 *)((u8 *)(arg0) + 0x14)) + (arg0->index * D_801257B0);
        (*(f32 *)((u8 *)(arg0) + 0x24)) = (f32) ((*(f32 *)((u8 *)(arg0) + 0x24)) + ((*(f32 *)((u8 *)(arg0) + 0x20)) * D_801257B0));
        if ((*(u8 *)((u8 *)(arg0) + 0x34)) != 1) {
            local.sp30 = local.sp44;
            local.sp38 = local.sp40;
            local.sp34 = (*(f32 *)((u8 *)(arg0) + 0x10));
            temp_a1 = (*(u8 *)((u8 *)(arg0) + 0x35));
            if (temp_a1 != 0) {
                func_800ED8C0((Unknown800ED8C0 *) &local.sp30, (s32) temp_a1);
            }
        }
        var_a2 = 0x400;
        if ((*(f32 *)((u8 *)(arg0) + 0x28)) < (*(f32 *)((u8 *)(arg0) + 0x24))) {
            var_a2 = 4;
        }
        if (func_8010874C(&local.sp48, &local.sp40, var_a2, &hit.object, (*(u32 *)((u8 *)(arg0) + 0x2C))) != 0) {
            hit.y = ((*(f32 *)((u8 *)(arg0) + 0x10)) - D_auto_80071BC4) + func_800F3880(D_80071BC0);
            if (hit.object >= 4U) {
                local.sp70 = (*(u32 *)((u8 *)(&D_auto_80071AF0) + 0));
                local.sp74 = (*(s32 *)((u8 *)(&D_auto_80071AF0) + 4));
                local.sp78 = (*(s32 *)((u8 *)(&D_auto_80071AF0) + 8));
                local.sp7C = (*(s32 *)((u8 *)(&D_auto_80071AF0) + 0xC));
                local.sp50 = hit.x;
                local.sp54 = hit.y;
                local.sp58 = hit.z;
                local.sp5C = (*(u16 *)((u8 *)(arg0) + 0x30));
                local.sp60 = (s32) (*(u8 *)((u8 *)(arg0) + 0x37));
                local.sp64 = (s32) (*(u8 *)((u8 *)(arg0) + 0x38));
                local.sp68 = (*(u8 *)((u8 *)(arg0) + 0x36)) & 1;
                temp_v1 = (*(s32 *)((u8 *)(hit.object) + 8));
                if (D_802C3804[temp_v1].callback != NULL) {
                    D_802C3804[temp_v1].callback((QueryResult *) hit.object, arg0, 0, &local.sp50, &local.sp70);
                }
                switch (local.sp70) {
                case 0:
                    var_s1 = 1;
                    goto block_35;
                case 6:
                    var_s1 = 1;
                    var_s2 = 0;
                    goto block_35;
                case 2:
                    var_s1 = 1;
                    if ((*(u8 *)((u8 *)(arg0) + 0x34)) != 1) {
                        temp_v0_2 = func_800821C0();
                        func_80093D50(&hit.x, hit.normalZ, hit.normalX, hit.object, temp_v0_2->parts + ((*(s32 *)((u8 *)((temp_v0_2->modelParts + ((*(u16 *)((u8 *)((temp_v0_2->modelGroups + ((*(u16 *)((u8 *)((temp_v0_2->modelRefs + (D_802D5A36 * 0xC))) + 2)) * 4))) + 2)) * 0xC))) + 4)) * 8));
                    }
                    goto block_35;
                case 7:
                    local.sp80 = hit.x;
                    local.sp88 = hit.z;
                    local.sp84 = (*(f32 *)((u8 *)(arg0) + 0x10));
                    local.sp94 = (*(f32 *)((u8 *)(arg0) + 0x20)) * func_800F3AE0((u32) (u16) local.sp7C);
                    local.sp90 = (*(f32 *)((u8 *)(arg0) + 0x20)) * func_800F3B40((u32) (u16) local.sp7C);
                    temp_s2 = (*(u8 *)((u8 *)(arg0) + 0x34));
                    temp_s3 = (*(u8 *)((u8 *)(arg0) + 0x35));
                    temp_f20 = (*(f32 *)((u8 *)(arg0) + 0x20));
                    temp_s0 = (*(u8 *)((u8 *)(arg0) + 0x37));
                    temp_v0_3 = func_8008AD10(1U, 0x22, 0x3C);
                    if (temp_v0_3 != NULL) {
                        (*(s8 *)((u8 *)(temp_v0_3) + 0x36)) = 0;
                        (*(u8 *)((u8 *)(temp_v0_3) + 0x34)) = temp_s2;
                        (*(u8 *)((u8 *)(temp_v0_3) + 0x35)) = temp_s3;
                        (*(f32 *)((u8 *)(temp_v0_3) + 0xC)) = local.sp80;
                        (*(f32 *)((u8 *)(temp_v0_3) + 0x10)) = local.sp84;
                        (*(f32 *)((u8 *)(temp_v0_3) + 0x14)) = local.sp88;
                        (*(f32 *)((u8 *)(temp_v0_3) + 0x1C)) = local.sp94;
                        (*(f32 *)((u8 *)(temp_v0_3) + 0x20)) = temp_f20;
                        temp_f20_2 = D_80071BD0;
                        (*(u8 *)((u8 *)(temp_v0_3) + 0x37)) = temp_s0;
                        (*(u16 *)((u8 *)(temp_v0_3) + 0x30)) = (u16) local.sp7C;
                        (*(s16 *)((u8 *)(temp_v0_3) + 0x32)) = 0x70;
                        (*(s8 *)((u8 *)(temp_v0_3) + 0x38)) = 0xFF;
                        (*(u32 *)((u8 *)(temp_v0_3) + 0x2C)) = hit.object;
                        (*(s32 *)((u8 *)(temp_v0_3) + 0x24)) = 0;
                        (*(f32 *)((u8 *)(temp_v0_3) + 0x28)) = (f32) D_auto_80071BC8;
                        (*(f32 *)((u8 *)(temp_v0_3) + 0x18)) = local.sp90;
                        temp_s0_2 = (u16) local.sp7C & 0xFFFF;
                        local.sp9C = local.sp80;
                        local.sp98 = local.sp88;
                        local.spA4 = (f32) ((f64) local.sp80 + ((f64) func_800F3AE0(temp_s0_2) * temp_f20_2));
                        local.spA0 = (f32) ((f64) local.sp88 + ((f64) func_800F3B40(temp_s0_2) * temp_f20_2));
                        if (func_8010874C(&local.sp98, &local.spA0, 4, &otherHit.object, (*(u32 *)((u8 *)(temp_v0_3) + 0x2C))) != 0) {
                            temp_f2 = otherHit.x - local.sp9C;
                            temp_f0 = otherHit.z - local.sp98;
                            temp_f12 = (temp_f2 * temp_f2) + (temp_f0 * temp_f0);
                            temp_f0_2 = sqrtf(temp_f12);
                            if (temp_f0_2 == temp_f0_2) {
                                (*(f32 *)((u8 *)(temp_v0_3) + 0x28)) = temp_f0_2;
                            } else {
                                (*(f32 *)((u8 *)(temp_v0_3) + 0x28)) = sqrtf(temp_f12);
                            }
                        }
                    }
                    goto block_58;
                }
            } else {
                var_s1 = 1;
                if (((*(u8 *)((u8 *)(arg0) + 0x34)) != 1) && (hit.object != 1)) {
                    temp_v0_4 = func_800821C0();
                    func_80093D50(&hit.x, hit.normalZ, hit.normalX, 0U, temp_v0_4->parts + ((*(s32 *)((u8 *)((temp_v0_4->modelParts + ((*(u16 *)((u8 *)((temp_v0_4->modelGroups + ((*(u16 *)((u8 *)((temp_v0_4->modelRefs + (D_802D5A36 * 0xC))) + 2)) * 4))) + 2)) * 0xC))) + 4)) * 8));
                }
                if (hit.object == 2) {
                    playerShowTimedMessage(playerGetRecord((u16) (*(u8 *)((u8 *)(arg0) + 0x38))), 0x25, 3.0f);
                }
                goto block_35;
            }
        } else {
block_35:
            if (var_s1 != 0) {
                *arg1 = 2;
                if (var_s2 != 0) {
                    if ((*(u8 *)((u8 *)(arg0) + 0x34)) == 1) {
                        var_a0 = *(&D_auto_80125CD0 + ((func_800F38F4() & 3) * 4));
                    } else if ((hit.object >= 4U) && (var_a0 = 0xE, ((*(s32 *)((u8 *)(hit.object) + 8)) == 0))) {

                    } else {
                        var_a0 = 3;
                    }
                    func_80085B4C(var_a0, hit.x, hit.z);
                    temp_v1_2 = (*(u8 *)((u8 *)(arg0) + 0x34));
                    switch (temp_v1_2) {
                    case 0:
                        hit.x -= ((*(f32 *)((u8 *)(arg0) + 0x1C)) * D_auto_80071BD8) / (*(f32 *)((u8 *)(arg0) + 0x20));
                        hit.z -= ((*(f32 *)&arg0->index) * D_auto_80071BD8) / (*(f32 *)((u8 *)(arg0) + 0x20));
                        func_800ED8C0((Unknown800ED8C0 *) &hit.x, 0xB);
                        return;
                    case 2:
                        func_800ED8C0((Unknown800ED8C0 *) &hit.x, 9);
                        return;
                    case 1:
                        if ((hit.object < 3U) || ((*(s32 *)((u8 *)(hit.object) + 8)) != 0)) {
                            hit.x -= ((*(f32 *)((u8 *)(arg0) + 0x1C)) * D_auto_80071BDC) / (*(f32 *)((u8 *)(arg0) + 0x20));
                            hit.z -= ((*(f32 *)&arg0->index) * D_auto_80071BDC) / (*(f32 *)((u8 *)(arg0) + 0x20));
                        }
                        func_800ED8C0((Unknown800ED8C0 *) &hit.x, 0x17);
                        return;
                    }
                }
            } else {
                (*(f32 *)((u8 *)(arg0) + 0xC)) = local.sp44;
                (*(f32 *)((u8 *)(arg0) + 0x14)) = local.sp40;
                if (func_80085D84(local.sp44, local.sp40) == 0) {
                    goto block_58;
                }
            }
        }
    } else {
block_58:
        *arg1 = 2;
    }
}
#else
INCLUDE_ASM("span_1000", func_8008E480);
#endif
#ifdef NON_MATCHING
void func_8008EBA0(void *arg0) {
    struct {
        s32 sp18;
        s32 sp1C;
        s32 sp20;
        u8 reserved24[0x44];
    } local;
    s32 *var_a2;
    s32 *var_a3;
    s32 temp_a0;

    var_a3 = &local.sp20;
    var_a2 = &D_80071B10;
    do {
        (*(s32 *)((u8 *)(var_a3) + 0)) = (*(s32 *)((u8 *)(var_a2) + 0));
        (*(s32 *)((u8 *)(var_a3) + 4)) = (s32) (*(s32 *)((u8 *)(var_a2) + 4));
        (*(s32 *)((u8 *)(var_a3) + 8)) = (s32) (*(s32 *)((u8 *)(var_a2) + 8));
        (*(s32 *)((u8 *)(var_a3) + 0xC)) = (s32) (*(s32 *)((u8 *)(var_a2) + 0xC));
        var_a2 += 4;
        var_a3 += 4;
    } while (var_a2 != (&D_80071B10 + 0x40));
    *var_a3 = *var_a2;
    if ((*(u8 *)((u8 *)(arg0) + 0x34)) == 1) {
        func_800A7744(&local.sp20, (*(s32 *)((u8 *)(arg0) + 0xC)), (*(s32 *)((u8 *)(arg0) + 0x10)), (*(s32 *)((u8 *)(arg0) + 0x14)), (s32) (*(u16 *)((u8 *)(arg0) + 0x30)));
        temp_a0 = func_800821C0();
        local.sp1C = (*(s32 *)((u8 *)(arg0) + 0xC));
        local.sp18 = (*(s32 *)((u8 *)(arg0) + 0x14));
        func_80084A74(temp_a0, D_auto_802D5A78, &local.sp20, 3, 0, &local.sp18);
    }
}
#else
INCLUDE_ASM("span_1000", func_8008EBA0);
#endif
