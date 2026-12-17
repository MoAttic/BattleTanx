#include "game/navigation_calls.h"
#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#endif
#include "include_asm.h"

#include <ultra64.h>
#include "game/sys_80076000.h"
#include "span_1000/code_80097038.h"
#include "shared/bt_player.h"
#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void func_800E4820(u16 slot)
{
    s16 *members = playerGetRecord(slot);
    Unknown800E4820 query;
    Unknown800A5CD0 *unit;
    s16 id;
    u16 i;

    for (i = 0; i < 5; i++) {
        id = members[i];
        unit = unitGetRecord(id);
        if (unit->value01 == 0) {
            continue;
        }
        if (func_800E3470(unit)) {
            continue;
        }
        if (unit->value98 == 0) {
            if (unit->valueCC != 0 && unit->valueD4 == 16) {
                func_800E9894(&query, id);
                func_800EA1FC(&query, 0);
            }
        } else if (unit->valueCC != 0 && unit->valueD4 != 16) {
            func_800E9894(&query, id);
            func_800EA1FC(&query, 0);
            func_800EA1B8(query.value10, 16);
        }
    }
}
#ifdef NON_MATCHING
void func_800E493C(s32 arg0) {
    AiTeam *temp_s2;
    s16 temp_s1;
    s32 var_s0;
    s32 var_v0;
    void *temp_v0;

    temp_s2 = &D_8033A980[arg0 & 0xFFFF];
    if (temp_s2->active != 0) {
        var_s0 = 0;
        if (temp_s2->own.unitCount != 0) {
            var_v0 = 0 & 0xFFFF;
            do {
                temp_s1 = (*(s16 *)((u8 *)(&temp_s2->own.entityIds[var_v0]) + 8));
                temp_v0 = unitGetRecord(temp_s1);
                if (((*(u8 *)((u8 *)(temp_v0) + 1)) != 0) && ((*(u8 *)((u8 *)(temp_v0) + 0x350)) == 2)) {
                    func_800EA828(temp_s2, temp_v0, arg0 & 0xFFFF, temp_s1);
                }
                var_s0 += 1;
                var_v0 = var_s0 & 0xFFFF;
            } while ((u32) (var_s0 & 0xFFFF) < (u16) temp_s2->own.unitCount);
        }
    }
}
#else
INCLUDE_ASM("span_1000", func_800E493C);
#endif
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_8007a470.h"


void func_800E4A18(s32 arg0) {
    D_8033AAC8[arg0 & 0xFFFF] = 1;
}

void func_800E4A38(void) {
    u16 i;
    for (i = 0; i < playerGetCount(); i++) {
        D_8033AAC8[i] = 1;
    }
}

#ifdef NON_MATCHING
#include "shared/bt_ai_team.h"

extern s16 D_auto_80135896;
void func_800EA89C(s16);

s32 func_800E4AA4(void) {
    Unknown800E26DCPart2 context;
    PlayerRecord *player;
    CombatUnit *unit;
    AiTeam *team;
    u16 i, j;
    s16 id;

    if (D_auto_80135896 <= 0) {
        for (i = 0; i < playerGetCount(); i++) {
            D_8033AAC8[i] = 1;
        }
        D_auto_80135896 = 100;
    } else {
        D_auto_80135896--;
    }
    for (i = 0; i < playerGetCount(); i++) {
        player = playerGetRecord(i);
        for (j = 0; j < 5; j++) {
            id = player->unitIds[j];
            unit = unitGetRecord(id);
            if (unit->visible && !func_800E3470(unit) && unit->callbackQueue) {
                s32 play = unit->firstAction;
                if (!unit->value98 && play == 16) {
                    func_800E9894(&context, id);
                    func_800EA1FC(&context, 0);
                } else if (unit->value98 && play != 16) {
                    func_800E9894(&context, id);
                    func_800EA1FC(&context, 0);
                    func_800EA1B8(context.value10, 16);
                }
            }
        }
        if (D_8033AAC8[i]) {
            D_8033AAC8[i] = 0;
            func_800EA89C(i);
        }
    }
    for (i = 0; i < D_auto_80135894; i++) {
        team = &D_8033A980[i];
        if (team->active) {
            for (j = 0; j < team->own.unitCount; j++) {
                id = team->own.unitIds[j];
                unit = unitGetRecord(id);
                if (unit->visible && unit->value350 == 2) {
                    func_800EA828((s32)team, unit, i, id);
                }
            }
        }
    }
    return i;
}
#else
INCLUDE_ASM("span_1000", func_800E4AA4);
#endif
void func_800E4D2C(Unknown800E4D2C *fields)
{
    fields->value2E = 0;
    fields->value4E = 0;
    fields->value06 = 0;
    fields->value26 = 0;
    fields->value50 = 0;
}

void func_800E4D44(Unknown800E4D44 *lists, s16 id)
{
    s16 linkedId;
    s16 *linkedIds;
    s32 i;
    s32 index;

    linkedIds = playerGetRecord(id & 0xFFFF);
    lists->value00[lists->value06] = id;
    lists->value06++;
    for (i = 0; (u32)(i & 0xFFFF) < 5U; i++) {
        index = i & 0xFFFF;
        linkedId = linkedIds[index];
        unitGetRecord(linkedId);
        lists->value08[lists->value26] = linkedId;
        lists->value26++;
    }
}
#ifdef NON_MATCHING
#include "shared/bt_span_1000_code_8008b1f0.h"

extern EffectKind11 *D_80135890;
EffectKind11 *func_800E66BC(u16, AiTeam *);
s32 func_800A66B0(s32, s32, s32, s32 *);

void func_800E4DF8(void) {
    s32 active[4];
    AiTeam *team, *other;
    PlayerRecord *player;
    u16 i, j, k, n, count, id;
    s16 unit;

    D_auto_80135894 = 4;
    for (i = 0; i < 4; i++) {
        D_8033AAC8[i] = 0;
        active[i] = 0;
        team = &D_8033A980[i];
        team->own.entityCount = team->own.unitCount = 0;
        team->allies.entityCount = team->allies.unitCount = 0;
        team->active = 0;
    }
    count = func_800A66B0(4, 4, (s32)active, (s32 *)D_8033A980);
    for (i = 0; i < count; i++) {
        id = playerGetRecord(i)->team;
        active[id] = 1;
        team = &D_8033A980[id];
        team->active = 1;
        player = playerGetRecord(i);
        team->own.entityIds[team->own.entityCount++] = i;
        for (j = 0; j < 5; j++) {
            unit = player->unitIds[j];
            unitGetRecord(unit);
            team->own.unitIds[team->own.unitCount++] = unit;
        }
    }
    for (i = 0; i < D_auto_80135894; i++) {
        team = &D_8033A980[i];
        if (!team->active) {
            continue;
        }
        for (j = 0; j < D_auto_80135894; j++) {
            other = &D_8033A980[j];
            if (i == j || !other->active) {
                continue;
            }
            for (k = 0; k < other->own.entityCount; k++) {
                id = other->own.entityIds[k];
                player = playerGetRecord(id);
                team->allies.entityIds[team->allies.entityCount++] = id;
                for (n = 0; n < 5; n++) {
                    unit = player->unitIds[n];
                    unitGetRecord(unit);
                    team->allies.unitIds[team->allies.unitCount++] = unit;
                }
            }
        }
    }
    for (i = 0; i < playerGetCount(); i++) {
        D_8033AAC8[i] = 1;
    }
    D_80135890 = func_800E66BC(D_auto_80135894, D_8033A980);
}
#else
INCLUDE_ASM("span_1000", func_800E4DF8);
#endif
#include "shared/bt_span_1000_code_800e3bc0.h"
#include "shared/bt_rom_assets.h"
/* func_800E5198 -- does nothing: the return and its empty delay slot. */

void func_800E5198(void) {
}

s32 func_800E51A0(s32 index)
{
    return D_80125A68[index].alternateStart != 0;
}

#include "shared/bt_span_1000_code_800e3bc0.h"
#include "game/sys_80076000.h"
#include "shared/bt_player.h"
#include "shared/bt_unit.h"
#include "span_1000/code_8007eba0.h"

void func_800E51B8(void) {
}

void func_800E51C0(void)
{
    PlayerRecord *player = playerGetRecord(0);
    void *own;
    s32 fallback;
    CombatUnit *unit;

    fallback = 0;
    unit = unitGetRecord(player->selectedUnit);
    if (unit == 0) {
        own = 0;
    } else {
        own = unit->effect;
    }
    if (D_8013589D < 20) {
        CombatUnit *selected = unitGetRecord(D_8013589D);
        D_8013589E = selected->value350;
        if (selected->visible != 0 && D_8013589F != 0) {
            player->camera.anchor = selected->effect;
        } else {
            fallback = 1;
        }
    } else {
        fallback = 1;
        D_8013589E = 0;
    }
    if (fallback && ((D_8013589F != 0) & (own != 0)) && player->camera.anchor != own) {
        player->camera.anchor = own;
    }
}

INCLUDE_DATA("span_1000", D_800E529C);
