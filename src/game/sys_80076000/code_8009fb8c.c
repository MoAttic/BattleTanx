#include "game/object_calls.h"
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "shared/bt_span_1000_code_8008011c.h"
#include "shared/bt_span_1000_code_800f29f0.h"
#include "include_asm.h"

#include "game/sys_80076000.h"
#include "shared/bt_unit.h"
#include "shared/bt_span_1000_code_8010bfdc.h"
#include "shared/bt_player.h"
#include "span_1000/code_8007eba0.h"
#include "span_1000/code_8008f4ec.h"
s32 unitIsIdleLongEnough(CombatUnit *unit) {
    s32 var_v0;

    var_v0 = 0;
    if (unit->value10 == 0) {
        var_v0 = 1;
        if (unit->value98 == 0) {
            var_v0 = 0;
            if ((D_801B4AA8 - 0x5A) >= unit->value4B0) {
                if (unit->value0C != 0) {
                    return (D_801B4AA8 - 0x2D) < unit->value4B4;
                }
                var_v0 = 1;
                return var_v0;
            }
            return var_v0;
        }
        return var_v0;
    }
    return var_v0;
}

u8 unitGetTeam(CombatUnit *unit) {
    PlayerRecord *player = playerGetRecord(unit->player);
    return player->team;
}

#include <ultra64.h>
#include "shared/bt_span_1000_code_800f29f0.h"
#include "shared/bt_records.h"
#include "shared/bt_externs.h"

u16 unitHeadingFromVelocity(Unknown8009FC0C *unit) {
    f32 x = unit->value38C;
    f32 z = unit->value390;
    f32 length;
    f32 cosine;
    u16 angle;

    if (x == 0.0f && z == 0.0f) {
        return 0;
    }
    length = sqrtf(x * x + z * z);
    cosine = z / length;
    if (x < 0.0f) {
        angle = -angleFromRadiansLookup(cosine);
    } else {
        angle = angleFromRadiansLookup(cosine);
    }
    return angle;
}
u16 vectorHeadingFromXZ(Unknown8009FCD0 *vec) {
    f32 x = vec->value14;
    f32 z = vec->value18;
    f32 length;
    f32 cosine;
    u16 angle;

    if ((x == 0.0f) & (z == 0.0f)) {
        return 0;
    }
    length = sqrtf(x * x + z * z);
    cosine = z / length;
    if (x < 0.0f) {
        angle = -angleFromRadiansLookup(cosine);
    } else {
        angle = angleFromRadiansLookup(cosine);
    }
    return angle;
}

#ifdef NON_MATCHING
#include "game/mapped_calls.h"

typedef struct Record8009FD94A {
    u8 reserved00[0x14];
    f32 value14;
    f32 value18;
} Record8009FD94A;

typedef struct Record8009FD94B {
    u8 reserved00[0x74];
    f32 value74;
    u8 reserved78[0x4];
    f32 value7C;
} Record8009FD94B;

u16 unitHeadingFromMotionVector(void *arg0, void *arg1) {
    Record8009FD94A *arg1Record = arg1;
    Record8009FD94B *arg0Record = arg0;
    f32 temp_f12;
    f32 temp_f20;
    f32 temp_f22;
    s32 var_s0;
    s32 var_s2;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v1;
    u16 temp_s1;
    u16 var_v0;

    temp_f22 = arg1Record->value14;
    temp_f20 = arg1Record->value18;
    var_v0_2 = 1;
    if (temp_f22 != 0.0f) {
        var_v0_2 = 0;
    }
    var_v1 = 1;
    if (temp_f20 != 0.0f) {
        var_v1 = 0;
    }
    var_s2 = 0;
    if (!(var_v0_2 & var_v1)) {
        temp_f12 = temp_f20 / sqrtf((temp_f22 * temp_f22) + (temp_f20 * temp_f20));
        if (temp_f22 < 0.0f) {
            var_v0_3 = -angleFromRadiansLookup(temp_f12);
        } else {
            var_v0_3 = angleFromRadiansLookup(temp_f12);
        }
        var_s2 = var_v0_3 & 0xFFFF;
    }
    if (arg0Record->value74 < 0.0f) {
        var_s0 = -angleFromRadiansLookup(arg0Record->value7C);
    } else {
        var_s0 = angleFromRadiansLookup(arg0Record->value7C);
    }
    temp_s1 = var_s0 & 0xFFFF;
    var_v0 = temp_s1;
    if ((u32) (angleDistance(var_s2 & 0xFFFF, temp_s1) & 0xFFFF) >= 0x4001U) {
        var_v0 = (var_s0 + 0x8000) & 0xFFFF;
    }
    return var_v0;
}

#include "game/vehicle_data.h"
#include "shared/bt_span_1000_code_80107168.h"

s32 unitUpdateSpatialBox(Unknown800A75EC *entity, s32 a, s32 b, u16 angle) {
    CombatUnit *unit = (CombatUnit *)entity;
    union { s32 bits; f32 value; } x, z;
    AreaBox box;
    struct QueryResult *hits[16];
    s32 count;
    s32 radius, back, front;

    x.bits = a;
    z.bits = b;
    switch (unit->kind) {
    case 0:
        radius = 35;
        back = 73;
        front = 81;
        break;
    case 1:
        radius = 26;
        back = 38;
        front = 26;
        break;
    case 2:
        radius = 60;
        back = 75;
        front = 81;
        break;
    default:
        return -1;
    }

    areaBoxInit(&box, (s32)x.value, (s32)z.value, -radius, radius, -back, front, angle);
    spatialQueryBox(&box, 16, hits, &count);
    if (count && (count != 1 || hits[0] != unit->effect)) {
        return -1;
    }
    unit->position[0] = unit->value384 = x.value;
    unit->position[2] = unit->value388 = z.value;
    unit->heading = unit->value400 = unit->value3FC = angle * D_80072AD0;
    spatialRecordRemove(unit->value4A4);
    unit->value4A4 = spatialRecordInsert((s32)unit->effect, (s32)x.value, (s32)z.value,
                                   -radius, radius, -back, front, 0x4D6, angle);
    return 1;
}
#else
INCLUDE_ASM("span_1000", unitHeadingFromMotionVector);
INCLUDE_ASM("span_1000", unitUpdateSpatialBox);
#endif
#include "shared/bt_span_1000_code_8007a470.h"
#include "shared/bt_span_1000_code_8008011c.h"

s32 entityFindReachablePoint(Unknown800A75EC *entity)
{
    void *session = sceneGet();
    s32 i;
    s32 j;
    s32 offset;
    Unknown800A0134 *point;

    for (i = 0; i < playerGetCount(); i++) {
        j = 0;
        offset = ((entity->value04 + i) % playerGetCount()) * 0x3C;
        do {
            point = (Unknown800A0134 *) ((u8 *) session + offset);
            if (unitUpdateSpatialBox(entity, point->value280, point->value284, point->value288) >= 0) {
                return 1;
            }
            j++;
            offset += 0xC;
        } while (j < 5);
    }
    return -1;
}
#ifdef NON_MATCHING
#include "shared/bt_span_1000_code_80107168.h"

s32 unitQueryNearbyByKind(CombatUnit *unit) {
    AreaBox box;
    struct QueryResult *hits[16];
    s32 count, x, z;
    u16 heading = (u32)(unit->heading * D_80072AD4);

    x = unit->position[0];
    z = unit->position[2];
    switch (unit->kind) {
        case 0:
            areaBoxInit(&box, x, z, -35, 35, -73, 81, heading);
            break;
        case 1:
            areaBoxInit(&box, x, z, -26, 26, -38, 26, heading);
            break;
        case 2:
            areaBoxInit(&box, x, z, -60, 60, -75, 81, heading);
            break;
    }
    spatialQueryBox(&box, 0x10, hits, &count);
    return count == 0 || (count == 1 && hits[0] == unit->effect);
}
#else
INCLUDE_ASM("span_1000", unitQueryNearbyByKind);
#endif
INCLUDE_ASM("span_1000", func_800A037C);
#include "game/sys_80076000.h"
#include "shared/bt_unit.h"
void markerSlotsClear(void) {
    s32 i;
    for (i = 0; i < 20; i++) {
        D_802D8180[i].active = 0;
        D_802D8180[i].visible = 0;
    }
}

void *unitGetRecord(s32 index) {
    index = (s16)index;
    if (index == 0xFF) {
        return NULL;
    } else {
        return &D_802D8180[index];
    }
}
INCLUDE_DATA("span_1000", D_800A03F8);
