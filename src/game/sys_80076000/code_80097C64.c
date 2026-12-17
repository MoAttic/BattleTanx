#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800E9538.h"
#include "shared/bt_externs.h"
#include "shared/bt_span_1000_code_800F29F0.h"
#include <ultra64.h>
#include "game/mapped_data.h"
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_800F29F0.h"

#include "include_asm.h"

#ifdef NON_MATCHING
typedef struct Record80097C64A {
    f32 value00;
    f32 value04;
    u8 reserved08[0x4];
    f32 value0C;
    f32 value10;
    f32 value14;
    f32 value18;
    f32 value1C;
    f32 value20;
    f32 value24;
    f32 value28;
    f32 value2C;
} Record80097C64A;

void func_80097C64(void *arg0, f32 arg1) {
    Record80097C64A *arg0Record = arg0;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f2;
    f32 temp_f6;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f0_3;
    f32 var_f0_4;
    f32 var_f4;

    arg0Record->value14 = (f32) (arg0Record->value14 + (arg0Record->value00 * arg0Record->value24 * arg1));
    temp_f6 = arg0Record->value14;
    var_f0 = temp_f6;
    arg0Record->value18 = (f32) (arg0Record->value18 + (arg0Record->value00 * arg0Record->value28 * arg1));
    if (temp_f6 < 0.0f) {
        var_f0 = -temp_f6;
    }
    var_f0_2 = temp_f6;
    if ((f64) var_f0 < D_800721D0) {
        var_f0_2 = 0.0f;
    }
    temp_f2 = arg0Record->value18;
    arg0Record->value14 = var_f0_2;
    var_f0_3 = temp_f2;
    if (temp_f2 < 0.0f) {
        var_f0_3 = -temp_f2;
    }
    var_f4 = temp_f2;
    if ((f64) var_f0_3 < D_800721D0) {
        var_f4 = 0.0f;
    }
    arg0Record->value18 = var_f4;
    arg0Record->value20 = (f32) (arg0Record->value20 + (arg0Record->value04 * arg0Record->value2C * arg1));
    temp_f0 = arg0Record->value1C + (arg0Record->value20 * arg1);
    arg0Record->value0C = (f32) (arg0Record->value0C + (arg0Record->value14 * arg1));
    arg0Record->value10 = (f32) (arg0Record->value10 + (arg0Record->value18 * arg1));
    arg0Record->value1C = temp_f0;
    if (3.6e+02f < temp_f0) {
        do {
            temp_f0_2 = arg0Record->value1C - 3.6e+02f;
            arg0Record->value1C = temp_f0_2;
        } while (3.6e+02f < temp_f0_2);
    }
    var_f0_4 = arg0Record->value1C;
    if (var_f0_4 < 0.0f) {
        do {
            var_f0_4 += 3.6e+02f;
            arg0Record->value1C = var_f0_4;
        } while (var_f0_4 < 0.0f);
    }
}
#else
INCLUDE_ASM("span_1000", func_80097C64);
#endif

#ifdef NON_MATCHING
#include "shared/bt_unit.h"
#include "shared/bt_player.h"
#include "shared/bt_menu_render.h"
#include "shared/bt_callback_control.h"
#include "span_1000/code_8008F4EC.h"

static void unitStopSound(s32 *handle) {
    if (*handle != -1) {
        func_800798C0(*handle);
        *handle = -1;
    }
}

s32 func_80097DD0(CombatUnit *unit, u32 attacker, s32 spawn) {
    PlayerRecord *player = playerGetRecord(unit->player);
    EffectKind15 *node, *next;
    QueryResult *shield;
    struct PolygonPoint point;
    char text[32], label[32];
    s32 count, i, mode;
    f32 scale;
    void *camera;

    if (!unit->visible) {
        return (s32)player;
    }
    if (D_8012578C == 6 || D_8012578C == 7) {
        unit->health = 1;
        return 1;
    }
    if (!func_8007C6D8() || !(unit->flags & 0x900)) {
        player->value030++;
    }
    if (attacker < 4) {
        if (player->team == playerGetRecord(attacker)->team) {
            player->value02C++;
        } else {
            func_800A5B6C(attacker, 1);
            switch (unit->kind) {
            case 1:
                func_800A5AA4(attacker, 500);
                break;
            case 0:
                count = 1;
                if (func_8007AAF4()->unk0 == 7) {
                    count += (func_8007AAF4()->value208 - 5) / 3;
                }
                func_800A5AA4(attacker, count * 1000);
                break;
            case 2:
                func_800A5AA4(attacker, (unit->flags & 4) ? 5000 : 3000);
                break;
            }
        }
    }
    if (unit->flags & 0x10) {
        func_80085B4C(31, unit->position[0], unit->position[2]);
    } else {
        func_80085C68(13, unit->position[0], unit->position[2], 0.75f);
    }
    func_800ED8C0((Unknown800ED8C0 *)unit->position, unit->kind == 1 ? 5 : 14);
    if (!(unit->flags & 0x100) && !player->isAi) {
        if (unit->flags & 0x800) {
            player->value025 = 0;
        } else {
            player->value024 = 0;
        }
    }
    player->count--;
    if ((func_8007AAF4()->unk0 == 5 || func_8007AAF4()->unk0 == 7) && unit->player) {
        count = func_800A5D5C();
        if (count > 0) {
            formatString(text, count == 1 ? D_800721E0 : D_800721F8, count);
            formatString(label, count == 1 ? D_auto_800721E8 : D_80072204);
            func_800A52AC(playerGetRecord(0), text, label, 3.0f);
        }
    }
    if ((unit->flags & 0x800) && player->maxUnits >= 2) {
        player->maxUnits--;
    }
    if (player->count >= 6) {
        player->count = 0;
    }
    unitStopSound(&unit->value458);
    unitStopSound(&unit->value45C);
    unitStopSound(&unit->value4F0);
    shield = (QueryResult *)unit->value4FC;
    if (shield && D_802C3804[shield->kind].callback) {
        D_802C3804[shield->kind].callback(shield, unit->effect, 4, NULL, NULL);
    }
    i = 0;
    while (unit->value98) {
        node = unit->value98;
        next = node->next;
        func_800A6FC0(node, unit->position[0], unit->position[2], i++);
        unit->value98 = next;
    }
    unit->visible = 0;
    func_800E445C(unit);
    if (!func_800EC644()) {
        func_800A424C(player);
        if (unit->primary) {
            func_800A4368((s32)player);
            if (!player->isAi) {
                mode = player->count || player->roundKills || player->value308 ? 3 : 2;
                scale = mode == 3 ? D_80072214 : D_auto_8007221C;
                camera = func_80078834(unit->position[0], unit->position[2],
                                       (u16)(u32)(unit->value3FC * scale), mode, unit->player);
                if (camera) {
                    func_800A4E40(player, camera);
                }
            }
        }
    }
    if (!spawn || func_800A0400(unit->kind, unit->position, (u16)(u32)(unit->heading * D_auto_80072224),
                                unit->player, unit->value4A4, unit->flags & 0x10) < 0) {
        func_80107170(unit->value4A4);
    }
    point.x = unit->position[0];
    point.y = unit->position[2];
    return func_800911A0(&point, 11, 210, func_8009FBE4(unit));
}
#else
INCLUDE_ASM("span_1000", func_80097DD0);
#endif
#ifdef NON_MATCHING
#include "span_1000/code_8008F4EC.h"
#include "shared/bt_span_1000_code_8010BFDC.h"

typedef struct DamageShield {
    EffectHeader header;
    u8 reserved[12];
    s32 remaining;
} DamageShield;


static s32 unitImpactStrength(s32 damage) {
    s32 strength = damage / 3 + 20;

    return strength > 40 ? 40 : strength;
}

s32 func_800983E0(CombatUnit *unit, s32 amount, s32 entityId, s32 friendly) {
    PlayerRecord *player;
    DamageShield *shield;
    s32 damage;
    u8 defender;

    if (D_80135762 || (D_80135763 && !func_800E3460(unit)) || !unit->visible ||
        (unit->flags & 0x8001)) {
        return 0;
    }
    if (unit->flags & 2) {
        func_8009EDD0(unit);
        func_80097DD0(unit, entityId, 0);
        return 1;
    }
    if (amount == 0) {
        return 0;
    }
    defender = (unit->flags & 0x100) && func_8007C6D8() ? 1 : unit->player;
    damage = amount * (playerGetRecord(defender)->defense / D_8007222C);
    if ((u32)entityId < 4) {
        damage = damage / (playerGetRecord(entityId)->offense / D_8007222C);
    }
    player = playerGetRecord(unit->player);
    if (damage == 0) {
        damage = 1;
    }
    if (!func_800E3460(unit)) {
        func_800A8EF8(unit->player, unitImpactStrength(damage), 6, 4);
    }
    shield = (DamageShield *)unit->value4FC;
    if (shield && unit->shieldSerial == shield->header.serial) {
        if (shield->remaining < damage) {
            damage -= shield->remaining;
            shield->remaining = 0;
        } else {
            shield->remaining -= damage;
            damage = 0;
        }
    }
    if (entityId == unit->player && friendly) {
        playerShowTimedMessage(playerGetRecord(entityId), 10, 3.0f);
    } else if (unit->kind == 2 && player->camera.anchor != unit->effect) {
        playerShowTimedMessage(player, 2, 3.0f);
    }
    unit->health -= damage;
    if (unit->primary && unit->health < unit->maxHealth / 2) {
        playerShowTimedMessage(player, 0x21, 3.0f);
    }
    if (unit->value10 == 0) {
        unit->value08 = 240;
    }
    unit->value4B8 = D_801B4AA8;
    if (unit->health <= 0) {
        if (!func_800E3460(unit)) {
            func_800A8EF8(unit->player, (u32)(unitImpactStrength(damage) * D_auto_80072230), 2, 1);
        }
        unit->health = 0;
        func_80097DD0(unit, entityId, 1);
        return 1;
    }
    if (!func_800E3460(unit)) {
        func_800A8EF8(unit->player, unitImpactStrength(damage), 6, 4);
    }
    return 0;
}
#else
INCLUDE_ASM("span_1000", func_800983E0);
#endif

void func_80098780(void *arg0) {
    s32 temp_v0;

    if (!((*(u16 *)((u8 *)(arg0) + 0x14)) & 0x2000) && ((*(s32 *)((u8 *)(arg0) + 0x474)) != 0)) {
        do {
            temp_v0 = (*(s32 *)((u8 *)(arg0) + 0x474)) + 1;
            (*(s32 *)((u8 *)(arg0) + 0x474)) = temp_v0;
            if (temp_v0 == 0x11) {
                (*(s32 *)((u8 *)(arg0) + 0x474)) = 4;
            }
        } while ((*(s16 *)((u8 *)((((*(s32 *)((u8 *)(arg0) + 0x474)) * 2) + arg0)) + 0x480)) == 0);
    }
}
INCLUDE_ASM("span_1000", func_800987D8);
#ifdef NON_MATCHING
void func_80099A08(void *arg0) {
    f32 temp_f0;
    f32 temp_f10;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f22;
    f32 temp_f22_2;
    f32 temp_f2;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 var_f0;
    f32 var_f4;

    temp_f4 = (*(f32 *)((u8 *)(arg0) + 0x3E8));
    if ((f64) temp_f4 != 0.0) {
        (*(f32 *)((u8 *)(arg0) + 0x3E8)) = (f32) (temp_f4 - (*(f32 *)((u8 *)(arg0) + 0x3EC)));
        (*(f32 *)((u8 *)(arg0) + 0x3EC)) = (f32) ((f64) (*(f32 *)((u8 *)(arg0) + 0x3EC)) + D_80072378);
        if ((f64) (*(f32 *)((u8 *)(arg0) + 0x3E8)) < 0.0) {
            (*(f32 *)((u8 *)(arg0) + 0x3E8)) = 0.0f;
            (*(f32 *)((u8 *)(arg0) + 0x3EC)) = 0.0f;
        }
        if (D_auto_80072380 < (f64) (*(f32 *)((u8 *)(arg0) + 0x3E8))) {
            (*(f32 *)((u8 *)(arg0) + 0x3E8)) = (f32) D_auto_80072388;
        }
    }
    temp_f10 = D_auto_802D8150 - (((*(f32 *)((u8 *)(arg0) + 0x38C)) * (*(f32 *)((u8 *)(arg0) + 0x74))) + ((*(f32 *)((u8 *)(arg0) + 0x390)) * (*(f32 *)((u8 *)(arg0) + 0x7C))));
    temp_f4_2 = D_auto_802D8154 - (((*(f32 *)((u8 *)(arg0) + 0x38C)) * (*(f32 *)((u8 *)(arg0) + 0x7C))) + ((*(f32 *)((u8 *)(arg0) + 0x390)) * -(*(f32 *)((u8 *)(arg0) + 0x74))));
    D_auto_802D8150 = temp_f10;
    D_auto_802D8154 = temp_f4_2;
    (*(f32 *)((u8 *)(arg0) + 0x3D0)) = (f32) ((*(f32 *)((u8 *)(arg0) + 0x3D0)) + (temp_f10 / D_auto_8007238C));
    (*(f32 *)((u8 *)(arg0) + 0x3D4)) = (f32) ((*(f32 *)((u8 *)(arg0) + 0x3D4)) + (temp_f4_2 / D_auto_8007238C));
    if ((*(f32 *)((u8 *)(arg0) + 0x3B4)) != 0.0f) {
        temp_f20 = D_auto_80072390;
        temp_f22 = D_auto_80072394;
        (*(f32 *)((u8 *)(arg0) + 0x3C8)) = (f32) ((*(f32 *)((u8 *)(arg0) + 0x3C8)) + (func_800F3880(temp_f20) - temp_f22));
        (*(f32 *)((u8 *)(arg0) + 0x3CC)) = (f32) ((*(f32 *)((u8 *)(arg0) + 0x3CC)) + (func_800F3880(temp_f20) - temp_f22));
    }
    (*(f32 *)((u8 *)(arg0) + 0x3C8)) = (f32) ((*(f32 *)((u8 *)(arg0) + 0x3C8)) + (*(f32 *)((u8 *)(arg0) + 0x3D0)));
    (*(f32 *)((u8 *)(arg0) + 0x3CC)) = (f32) ((*(f32 *)((u8 *)(arg0) + 0x3CC)) + (*(f32 *)((u8 *)(arg0) + 0x3D4)));
    (*(f32 *)((u8 *)(arg0) + 0x3D0)) = (f32) ((*(f32 *)((u8 *)(arg0) + 0x3D0)) - ((*(f32 *)((u8 *)(arg0) + 0x3C8)) / D_auto_80072398));
    temp_f6 = (*(f32 *)((u8 *)(arg0) + 0x3D0));
    (*(f32 *)((u8 *)(arg0) + 0x3D4)) = (f32) ((*(f32 *)((u8 *)(arg0) + 0x3D4)) - ((*(f32 *)((u8 *)(arg0) + 0x3CC)) / D_auto_80072398));
    temp_f0 = (*(f32 *)((u8 *)(arg0) + 0x3D4));
    temp_f22_2 = D_auto_800723A0;
    var_f4 = (*(f32 *)((u8 *)(arg0) + 0x3C8));
    (*(f32 *)((u8 *)(arg0) + 0x3D0)) = (f32) (temp_f6 - (temp_f6 / D_auto_8007239C));
    (*(f32 *)((u8 *)(arg0) + 0x3D4)) = (f32) (temp_f0 - (temp_f0 / D_auto_8007239C));
    if (temp_f22_2 < var_f4) {
        var_f4 = temp_f22_2;
    }
    (*(f32 *)((u8 *)(arg0) + 0x3C8)) = var_f4;
    if (var_f4 < D_auto_800723A4) {
        var_f4 = D_auto_800723A4;
    }
    var_f0 = (*(f32 *)((u8 *)(arg0) + 0x3CC));
    (*(f32 *)((u8 *)(arg0) + 0x3C8)) = var_f4;
    if (temp_f22_2 < var_f0) {
        var_f0 = temp_f22_2;
    }
    (*(f32 *)((u8 *)(arg0) + 0x3CC)) = var_f0;
    if (var_f0 < D_auto_800723A4) {
        var_f0 = D_auto_800723A4;
    }
    (*(f32 *)((u8 *)(arg0) + 0x3CC)) = var_f0;
    temp_f20_2 = D_auto_800723A8;
    (*(f32 *)((u8 *)(arg0) + 0x3D8)) = (f32) (func_800F3880((*(f32 *)((u8 *)(arg0) + 0x3E0))) - ((*(f32 *)((u8 *)(arg0) + 0x3E0)) / temp_f20_2));
    temp_f6_2 = (*(f32 *)((u8 *)(arg0) + 0x3E0));
    temp_f2 = (*(f32 *)((u8 *)(arg0) + 0x3E4));
    (*(f32 *)((u8 *)(arg0) + 0x3DC)) = (f32) (func_800F3880((*(f32 *)((u8 *)(arg0) + 0x3E4))) - ((*(f32 *)((u8 *)(arg0) + 0x3E4)) / temp_f20_2));
    (*(f32 *)((u8 *)(arg0) + 0x3E0)) = (f32) (temp_f6_2 - (temp_f6_2 / temp_f22_2));
    (*(f32 *)((u8 *)(arg0) + 0x3E4)) = (f32) (temp_f2 - (temp_f2 / temp_f22_2));
}
#else
INCLUDE_ASM("span_1000", func_80099A08);
#endif


void func_80099CD8(CombatUnit *unit, s32 sound) {
    s32 handle;

    if (!unit->value464 && unit->value3B4 > D_800723B0 && func_800E3470(unit)) {
        handle = func_800796F0(sound, 0);
        if (unit->value3B4 < D_auto_800723B8) {
            func_800799D0(handle, (s16)((unit->value3B4 + unit->value3B4) * D_auto_800723BC));
        }
        unit->value464 = 32;
    }
}
INCLUDE_ASM("span_1000", func_80099D90);
#ifdef NON_MATCHING
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_800F29F0.h"
#include "shared/bt_span_1000_code_8010BFDC.h"
#include <ultra64.h>
#include "shared/bt_span_1000_code_80094704.h"
void func_8009A22C(ButtonBinding *arg0, u32 arg1) {
    u32 temp_v1;
    u32 var_a1;

    var_a1 = arg1;
    switch (var_a1) {                               /* switch 1; irregular */
    case 23:                                        /* switch 1 */
        return;
    case 22:                                        /* switch 1 */
        temp_v1 = func_800F38F4() & 0x1F;
        switch (temp_v1) {                          /* switch 2 */
        case 0:                                     /* switch 2 */
            var_a1 = 1;
        default:                                    /* switch 1 */
block_21:
            func_80099D90((s32) arg0, (s32) var_a1);
            break;
        case 1:                                     /* switch 2 */
        case 2:                                     /* switch 2 */
        case 3:                                     /* switch 2 */
        case 4:                                     /* switch 2 */
        case 5:                                     /* switch 2 */
        case 6:                                     /* switch 2 */
            var_a1 = 2;
            goto block_21;
        case 7:                                     /* switch 2 */
        case 8:                                     /* switch 2 */
        case 9:                                     /* switch 2 */
        case 10:                                    /* switch 2 */
        case 11:                                    /* switch 2 */
        case 12:                                    /* switch 2 */
            var_a1 = 3;
            goto block_21;
        case 13:                                    /* switch 2 */
        case 14:                                    /* switch 2 */
            var_a1 = 4;
            goto block_21;
        case 15:                                    /* switch 2 */
        case 16:                                    /* switch 2 */
        case 17:                                    /* switch 2 */
        case 18:                                    /* switch 2 */
        case 19:                                    /* switch 2 */
            var_a1 = 7;
            goto block_21;
        case 20:                                    /* switch 2 */
        case 21:                                    /* switch 2 */
            var_a1 = 9;
            goto block_21;
        case 22:                                    /* switch 2 */
        case 23:                                    /* switch 2 */
            var_a1 = 0xF;
            goto block_21;
        case 24:                                    /* switch 2 */
        case 25:                                    /* switch 2 */
            var_a1 = 0xC;
            goto block_21;
        case 26:                                    /* switch 2 */
        case 27:                                    /* switch 2 */
        case 28:                                    /* switch 2 */
        case 29:                                    /* switch 2 */
            var_a1 = 0x12;
            goto block_21;
        case 30:                                    /* switch 2 */
        case 31:                                    /* switch 2 */
            var_a1 = 0x13;
            goto block_21;
        }
        return;
    case 1:                                         /* switch 1 */
        if ((arg0->channel != 0) && (D_801B4AA8 <= 0)) {
            var_a1 = 1;
            goto block_21;
        }
        break;
    }
}
#else
INCLUDE_ASM("span_1000", func_8009A22C);
#endif
INCLUDE_ASM("span_1000", func_8009A354);
#include "game/sys_80076000.h"
#include "shared/bt_player.h"
#include "shared/bt_menu_render.h"
#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void func_8009BB5C(Unknown8009BB5C *unit)
{
    if (unit->value45C != -1) {
        func_800798C0(unit->value45C);
        unit->value45C = -1;
    }
    playerShowTimedMessage(playerGetRecord(unit->value04), 0x24, 3.0f);
}
INCLUDE_ASM("span_1000", func_8009BBC0);

#ifdef NON_MATCHING
typedef struct Record8009C8C8A {
    u8 reserved00[0x24];
    f32 value24;
    u8 reserved28[0x4];
    f32 value2C;
    u8 reserved30[0x4];
    f32 value34;
    u8 reserved38[0x3CC];
    s8 value404;
    s8 value405;
} Record8009C8C8A;

void func_8009C8C8(void *arg0, f32 arg1, f32 arg2, s32 arg3) {
    Record8009C8C8A *arg0Record = arg0;
    f32 temp_f0;
    f32 temp_f22;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f4;
    f32 var_f20;
    s32 var_a0;
    s32 var_a0_2;

    temp_f2 = arg0Record->value34;
    var_f20 = ((f32) (arg3 & 0xFFFF) * D_80072710) - temp_f2;
    if (var_f20 < -1.8e+02f) {
        var_f20 += 3.6e+02f;
    }
    if (1.8e+02f < var_f20) {
        var_f20 -= 3.6e+02f;
    }
    temp_f2_2 = temp_f2 * 182.04445f;
    if (2.1474836e+09f <= temp_f2_2) {
        var_a0 = (s32) (temp_f2_2 - 2.1474836e+09f) | 0x80000000;
    } else {
        var_a0 = (s32) temp_f2_2;
    }
    temp_f4 = arg0Record->value34 * 182.04445f;
    temp_f22 = func_800F3AE0(var_a0 & 0xFFFF);
    if (!(2.1474836e+09f <= temp_f4)) {
        var_a0_2 = (s32) temp_f4;
    } else {
        var_a0_2 = (s32) (temp_f4 - 2.1474836e+09f) | 0x80000000;
    }
    temp_f2_3 = ((temp_f22 * (arg1 - arg0Record->value24)) + (func_800F3B40(var_a0_2 & 0xFFFF) * (arg2 - arg0Record->value2C))) * 13.0f;
    temp_f0 = var_f20 * 0.0055555557f;
    arg0Record->value404 = (s8) (s32) (temp_f2_3 + temp_f0);
    arg0Record->value405 = (s8) (s32) (temp_f2_3 - temp_f0);
}
#else
INCLUDE_ASM("span_1000", func_8009C8C8);
#endif

INCLUDE_ASM("span_1000", func_8009CA6C);

typedef struct Record8009D4B4A {
    u8 reserved00[0x94];
    s32 value94;
    u8 reserved98[0x3B4];
    s32 value44C;
    s32 value450;
} Record8009D4B4A;

void func_8009D4B4(void *arg0) {
    Record8009D4B4A *arg0Record = arg0;
    if (arg0Record->value450 != D_801B4AA0) {
        arg0Record->value94 = 0;
        arg0Record->value44C = 0;
        arg0Record->value450 = (s32) D_801B4AA0;
    }
}

#ifdef NON_MATCHING
Scene *func_800821C0(u32);
s32 func_80082AA8(Scene *, s16, f32 (*)[4], s32, u32, s32, s32 *, s32, s32 *);
s32 func_800830DC(Scene *, s16, s32 *, f32, f32, s32, s32, s32, s32, s32);
s8 func_80084778(Scene *, f32 *);
#include "game/scene_resources.h"

void func_8009D4DC(void *member) {
    struct {
        f32 sp28;
        f32 sp2C;
        f32 sp30;
        f32 sp34;
        f32 sp38;
        f32 sp3C;
        f32 sp40;
        f32 sp44;
        s32 sp48;
        s32 sp4C;
        s32 sp50;
        f32 sp54;
        f32 sp58;
        u8 reserved5C[140];
        s32 spE8;
        u8 reservedEC[8];
        void *spF4;
        u8 reservedF8[4];
        u32 spFC;
        u8 reserved100[4];
        s32 sp104;
        u8 reserved108[4];
        f32 *sp10C;
        u8 reserved110[4];
        s32 sp114;
        u8 reserved118[4];
        s32 sp11C;
        u8 tail[32];
    } local;
    f32 transform[17];
    f32 spA8[4][4];
    s32 *var_a2_2;
    s32 *var_s7;
    s32 var_s4;
    PlayerRecord *temp_s1;
    Scene *temp_v0;
    f32 (*temp_s0_2)[4];
    f32 (*var_s1)[4];
    f32 (*var_s1_2)[4];
    f32 *var_a2;
    f32 *var_a3;
    f32 *var_a3_2;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 var_f0;
    f32 var_f2;
    s16 var_a1;
    s16 var_a1_2;
    s32 *var_s5;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a0_4;
    s32 temp_a0_5;
    s32 temp_s0_3;
    s32 temp_s0_4;
    s32 temp_s0_5;
    s32 temp_t1;
    s32 temp_t3;
    s32 temp_v1_2;
    s32 var_s0_2;
    s32 var_s0_5;
    s32 var_s6;
    s8 var_fp;
    s8 var_s0_3;
    s8 var_s0_4;
    u8 temp_a1;
    u8 temp_a1_2;
    u8 temp_a1_3;
    u8 temp_a1_4;
    u8 temp_a1_5;
    u8 temp_s0;
    u8 temp_t0;
    void *temp_v1;
    void *var_s0;

    var_s4 = 1;
    temp_s1 = playerGetRecord((u16) (*(u8 *)((u8 *)(member) + 4)));
    temp_a0 = temp_s1->id;
    local.sp104 = 0;
    var_s5 = NULL;
    local.spF4 = func_800A68C0(temp_a0);
    var_s6 = 0;
    var_s7 = NULL;
    local.spFC = (u32) temp_s1->soundClass;
    if ((*(u32 *)((u8 *)(member) + 0x450)) != D_801B4AA0) {
        (*(s32 *)((u8 *)(member) + 0x94)) = 0;
        (*(s32 *)((u8 *)(member) + 0x44C)) = 0;
        (*(u32 *)((u8 *)(member) + 0x450)) = (u32) D_801B4AA0;
    }
    local.sp2C = (*(f32 *)((u8 *)(member) + 0x24)) - D_80072884;
    local.sp28 = (*(f32 *)((u8 *)(member) + 0x2C)) - D_80072884;
    local.sp34 = (*(f32 *)((u8 *)(member) + 0x24)) - D_80072884;
    local.sp30 = (*(f32 *)((u8 *)(member) + 0x2C)) + D_80072884;
    local.sp3C = (*(f32 *)((u8 *)(member) + 0x24)) + D_80072884;
    local.sp38 = (*(f32 *)((u8 *)(member) + 0x2C)) + D_80072884;
    local.sp44 = (*(f32 *)((u8 *)(member) + 0x24)) + D_80072884;
    local.sp40 = (*(f32 *)((u8 *)(member) + 0x2C)) - D_80072884;
    temp_v0 = func_800821C0(D_801B4AA0);
    var_fp = func_80084778(temp_v0, &local.sp28);
    (*(s8 *)((u8 *)(member) + 0x370)) = var_fp;
    if (((*(s32 *)((u8 *)(member) + 0xC)) != 0) && (((*(void **)((u8 *)(member) + 0x98)) == NULL) || ((*(s32 *)((u8 *)(member) + 0x10)) != 0))) {
        local.sp104 = 1;
    }
    temp_v1 = (*(void **)((u8 *)(member) + 0x98));
    if (temp_v1 != NULL) {
        var_s0 = temp_v1;
        temp_a0_2 = (*(s32 *)((u8 *)(member) + 0x18));
        switch (temp_a0_2) {
        case 1:
            var_f2 = D_auto_80072888;
            var_f0 = (*(f32 *)((u8 *)(member) + 0x24)) + 0.0f;
block_14:
            local.sp50 = (*(s32 *)&var_f0);
            local.sp54 = (*(f32 *)((u8 *)(member) + 0x28)) + var_f2;
            local.sp58 = (*(f32 *)((u8 *)(member) + 0x2C)) + 0.0f;
            break;
        case 0:
            var_f2 = D_auto_8007288C;
            var_f0 = (*(f32 *)((u8 *)(member) + 0x24)) + 0.0f;
            goto block_14;
        case 2:
            var_f0 = (*(f32 *)((u8 *)(member) + 0x24)) + 0.0f;
            var_f2 = D_auto_80072890;
            goto block_14;
        }
        if (var_s0 != NULL) {
            temp_f20 = D_auto_80072894;
            local.sp10C = &transform[0];
            local.sp114 = var_fp & ~(1 << (*(u8 *)((u8 *)(member) + 4))) & 0xFF;
            do {
                var_a3 = &transform[0];
                if (D_auto_80135776 != 0) {
                    var_a2 = &D_80072800;
                    do {
                        (*(f32 *)((u8 *)(var_a3) + 0)) = (*(f32 *)((u8 *)(var_a2) + 0));
                        (*(s32 *)((u8 *)(var_a3) + 4)) = (s32) (*(s32 *)((u8 *)(var_a2) + 4));
                        (*(s32 *)((u8 *)(var_a3) + 8)) = (s32) (*(s32 *)((u8 *)(var_a2) + 8));
                        (*(s32 *)((u8 *)(var_a3) + 0xC)) = (s32) (*(s32 *)((u8 *)(var_a2) + 0xC));
                        var_a2 += 4;
                        var_a3 += 4;
                    } while (var_a2 != &D_80072800 + 16);
                    *var_a3 = *var_a2;
                    func_800A7744(local.sp10C, local.sp50, (*(s32 *)&local.sp54), (*(s32 *)&local.sp58), (u16) (((D_801B4AA0 % 30) * 0x888) & 0xFFFF));
                    func_800849B0(temp_v0, (s32) D_auto_802D5A60, local.sp10C, 0, 0, (u8) local.sp114);
                } else {
                    func_800830DC(temp_v0, D_auto_802D5AAC, &local.sp50, temp_f20, temp_f20, 0, 0, 0, 0, local.sp114);
                }
                local.sp58 = (f32) ((f64) local.sp58 + D_auto_80072898);
                var_s0 = (*(void **)((u8 *)(var_s0) + 0x2C));
            } while (var_s0 != NULL);
        }
    }
    if (local.sp104 != 0) {
        if ((*(s32 *)((u8 *)(member) + 8)) != 0) {
            local.sp48 = 0xFA000000;
            local.sp4C = (temp_s1->value1BC << 0x18) | (temp_s1->value1BD << 0x10) | (temp_s1->value1BE << 8) | (*(u8 *)((u8 *)(member) + 0xB));
            goto block_28;
        }
        temp_s0 = (*(u8 *)((u8 *)(member) + 4));
        if ((s32) temp_s0 < func_8007AAA0()) {
            local.sp48 = 0xFA000000;
            local.sp4C = (temp_s1->value1BC << 0x18) | (temp_s1->value1BD << 0x10) | (temp_s1->value1BE << 8) | 0x18;
            var_fp = 1 << (*(u8 *)((u8 *)(member) + 4));
block_28:
            var_s5 = &local.sp48;
            var_s6 = 1;
            var_s7 = &D_80125808;
            var_s4 = 4;
            goto block_29;
        }
    } else {
block_29:
        temp_v1_2 = (*(s32 *)((u8 *)(member) + 0x18));
        switch (temp_v1_2) {
        case 1:
            if (local.sp104 == 0) {
                func_800849B0(temp_v0, (s32) D_auto_802D5AD6, member + 0x54, 5, 0, (u8) (var_fp & 0xFF));
            }
            temp_a0_3 = (*(s32 *)((u8 *)(member) + 0x1C));
            if (((s32) (*(s32 *)((u8 *)(member) + 0x20)) / 2) < temp_a0_3) {
                temp_a1 = (*(u8 *)((u8 *)(local.spF4) + 0x3D));
                if ((temp_a1 != 0xFF) & (local.sp104 == 0)) {
                    func_800849B0(temp_v0, (s32) *(&D_auto_802D5B0A + temp_a1), member + 0x54, 2, 0, (u8) (var_fp & 0xFF));
                }
                var_s1 = member + 0x54;
                var_s0_2 = var_fp & 0xFF;
                func_80082AA8(temp_v0, D_auto_802D5A64, var_s1, var_s4, (u8) (*(u8 *)((u8 *)(member) + 0x406)) >> 4, var_s0_2, var_s5, var_s6, var_s7);
                func_80082AA8(temp_v0, D_auto_802D5A66, var_s1, var_s4, (u8) (*(u8 *)((u8 *)(member) + 0x407)) >> 4, var_s0_2, var_s5, var_s6, var_s7);
                func_80082AA8(temp_v0, D_auto_802D5A62, var_s1, var_s4, local.spFC, var_s0_2, var_s5, var_s6, var_s7);
                temp_t1 = (*(s32 *)((u8 *)(member) + 0x46C));
                temp_t0 = *(&D_80125EC0 + (*(s32 *)((u8 *)(member) + 0x468)));
                var_a3_2 = &transform[0];
                if (D_801B4AA8 < (temp_t1 + temp_t0)) {
                    var_a2_2 = &D_auto_80072844;
                    do {
                        (*(f32 *)((u8 *)(var_a3_2) + 0)) = (*(f32 *)((u8 *)(var_a2_2) + 0));
                        (*(s32 *)((u8 *)(var_a3_2) + 4)) = (s32) (*(s32 *)((u8 *)(var_a2_2) + 4));
                        (*(s32 *)((u8 *)(var_a3_2) + 8)) = (s32) (*(s32 *)((u8 *)(var_a2_2) + 8));
                        (*(s32 *)((u8 *)(var_a3_2) + 0xC)) = (s32) (*(s32 *)((u8 *)(var_a2_2) + 0xC));
                        var_a2_2 += 4;
                        var_a3_2 += 4;
                    } while (var_a2_2 != (&D_auto_80072844 + 16));
                    temp_s0_2 = member + 0x54;
                    var_s1 = (f32 (*)[4]) &spA8[0];
                    local.spE8 = 0;
                    transform[14] = ((f32) ((temp_t1 + temp_t0) - D_801B4AA8) * D_auto_800728A0) / (f32) temp_t0;
                    matrixMultiply4x4((f32 (*)[4]) &transform[0], temp_s0_2, var_s1);
                    if ((*(u8 *)((u8 *)(member) + 0x470)) & 1) {
                        var_s0_2 = var_fp & 0xFF;
                        func_80082AA8(temp_v0, D_auto_802D5A68, temp_s0_2, var_s4, local.spFC, var_s0_2, var_s5, var_s6, var_s7);
                        var_a1 = D_auto_802D5A6A;
                    } else {
                        var_s0_2 = var_fp & 0xFF;
                        func_80082AA8(temp_v0, D_auto_802D5A6A, temp_s0_2, var_s4, local.spFC, var_s0_2, var_s5, var_s6, var_s7);
                        var_a1 = D_auto_802D5A68;
                    }
                } else {
                    func_80082AA8(temp_v0, D_auto_802D5A68, var_s1, var_s4, local.spFC, var_s0_2, var_s5, var_s6, var_s7);
                    var_a1 = D_auto_802D5A6A;
                }
                goto block_69;
            }
            if (temp_a0_3 > 0) {
                temp_a1_2 = (*(u8 *)((u8 *)(local.spF4) + 0x3D));
                if ((temp_a1_2 != 0xFF) & (local.sp104 == 0)) {
                    func_800849B0(temp_v0, (s32) *(&D_auto_802D5B5A + temp_a1_2), member + 0x54, 2, 0, (u8) (var_fp & 0xFF));
                }
                var_s1 = member + 0x54;
                var_s0_2 = var_fp & 0xFF;
                func_80082AA8(temp_v0, D_auto_802D5A64, var_s1, var_s4, (u8) (*(u8 *)((u8 *)(member) + 0x406)) >> 4, var_s0_2, var_s5, var_s6, var_s7);
                func_80082AA8(temp_v0, D_auto_802D5A66, var_s1, var_s4, (u8) (*(u8 *)((u8 *)(member) + 0x407)) >> 4, var_s0_2, var_s5, var_s6, var_s7);
                func_80082AA8(temp_v0, D_auto_802D5A72, var_s1, var_s4, local.spFC, var_s0_2, var_s5, var_s6, var_s7);
                func_80082AA8(temp_v0, D_auto_802D5A74, var_s1, var_s4, local.spFC, var_s0_2, var_s5, var_s6, var_s7);
                var_a1 = D_auto_802D5A6C;
block_69:
                func_80082AA8(temp_v0, var_a1, var_s1, var_s4, local.spFC, var_s0_2, var_s5, var_s6, var_s7);
                return;
            }
            return;
        case 2:
            if (local.sp104 == 0) {
                temp_t3 = var_fp & 0xFF;
                local.sp11C = temp_t3;
                func_800849B0(temp_v0, (s32) D_auto_802D5AD8, member + 0x54, 5, 0, (u8) temp_t3);
                transform[0] = (*(f32 *)((u8 *)(member) + 0x24)) + 0.0f;
                transform[1] = (*(f32 *)((u8 *)(member) + 0x28)) + D_auto_800728A4;
                transform[2] = (*(f32 *)((u8 *)(member) + 0x2C)) + 0.0f;
                if ((func_8007C6D8() != 0) && ((*(u8 *)((u8 *)(member) + 4)) != 0) && ((*(u16 *)((u8 *)(member) + 0x14)) & 4)) {
                    temp_f20_2 = D_auto_800728A8;
                    func_800830DC(temp_v0, D_auto_802D5AF2, (s32 *) &transform[0], temp_f20_2, temp_f20_2, 0, 0, 0, 0, local.sp11C);
                    func_800830DC(temp_v0, D_auto_802D5AF4, (s32 *) &transform[0], (f32) (*(s32 *)((u8 *)(member) + 0x1C)) / (f32) (*(s32 *)((u8 *)(member) + 0x20)), temp_f20_2, 0, 0, 0, 0, local.sp11C);
                }
            }
            temp_a0_4 = (*(s32 *)((u8 *)(member) + 0x1C));
            if (((s32) (*(s32 *)((u8 *)(member) + 0x20)) / 2) < temp_a0_4) {
                temp_a1_3 = (*(u8 *)((u8 *)(local.spF4) + 0x3D));
                if ((temp_a1_3 != 0xFF) & (local.sp104 == 0)) {
                    func_800849B0(temp_v0, (s32) *(&D_auto_802D5B1E + temp_a1_3), member + 0x40C, 2, 0, (u8) (var_fp & 0xFF));
                }
                func_80082AA8(temp_v0, D_auto_802D5A82, member + 0x40C, var_s4, local.spFC, var_fp & 0xFF, var_s5, var_s6, var_s7);
                var_s0_3 = var_fp;
                if (temp_s1->value0EC == (*(s32 *)((u8 *)(member) + 0x504))) {
                    if ((temp_s1->value0F0 != 0) && (temp_s1->soundMode == 0)) {
                        var_s0_3 = var_fp & ~(1 << temp_s1->type);
                    }
                }
                var_s1 = member + 0x54;
                var_s0_2 = var_s0_3 & 0xFF;
                func_80082AA8(temp_v0, D_auto_802D5A7E, var_s1, var_s4, (u8) (*(u8 *)((u8 *)(member) + 0x406)) >> 4, var_s0_2, var_s5, var_s6, var_s7);
                func_80082AA8(temp_v0, D_auto_802D5A80, var_s1, var_s4, (u8) (*(u8 *)((u8 *)(member) + 0x407)) >> 4, var_s0_2, var_s5, var_s6, var_s7);
                var_a1 = D_auto_802D5A84;
                goto block_69;
            }
            if (temp_a0_4 > 0) {
                func_80082AA8(temp_v0, D_auto_802D5A8A, member + 0x40C, var_s4, local.spFC, var_fp & 0xFF, var_s5, var_s6, var_s7);
                var_s0_4 = var_fp;
                if (temp_s1->value0EC == (*(s32 *)((u8 *)(member) + 0x504))) {
                    if ((temp_s1->value0F0 != 0) && (temp_s1->soundMode == 0)) {
                        var_s0_4 = var_fp & ~(1 << temp_s1->type);
                    }
                }
                var_s1 = member + 0x54;
                var_s0_2 = var_s0_4 & 0xFF;
                func_80082AA8(temp_v0, D_auto_802D5A86, var_s1, var_s4, (u8) (*(u8 *)((u8 *)(member) + 0x406)) >> 4, var_s0_2, var_s5, var_s6, var_s7);
                func_80082AA8(temp_v0, D_auto_802D5A88, var_s1, var_s4, (u8) (*(u8 *)((u8 *)(member) + 0x407)) >> 4, var_s0_2, var_s5, var_s6, var_s7);
                var_a1 = D_auto_802D5A8C;
                goto block_69;
            }
            break;
        default:
            if (local.sp104 == 0) {
                func_800849B0(temp_v0, (s32) D_auto_802D5AD4, member + 0x54, 5, 0, (u8) (var_fp & 0xFF));
            }
            temp_a0_5 = (*(s32 *)((u8 *)(member) + 0x1C));
            if (((s32) (*(s32 *)((u8 *)(member) + 0x20)) / 2) < temp_a0_5) {
                temp_a1_4 = (*(u8 *)((u8 *)(local.spF4) + 0x3D));
                if ((temp_a1_4 != 0xFF) & (local.sp104 == 0)) {
                    temp_s0_3 = var_fp & 0xFF;
                    func_800849B0(temp_v0, (s32) *(&D_auto_802D5B32 + temp_a1_4), member + 0x40C, 2, 0, (u8) temp_s0_3);
                    func_800849B0(temp_v0, (s32) *(&D_auto_802D5AF6 + ((*(u8 *)((u8 *)(local.spF4) + 0x3D)) * 2)), member + 0x54, 2, 0, (u8) temp_s0_3);
                }
                var_s1_2 = member + 0x54;
                var_s0_5 = var_fp & 0xFF;
                func_80082AA8(temp_v0, D_auto_802D5A46, var_s1_2, var_s4, (u8) (*(u8 *)((u8 *)(member) + 0x406)) >> 4, var_s0_5, var_s5, var_s6, var_s7);
                func_80082AA8(temp_v0, D_auto_802D5A48, var_s1_2, var_s4, (u8) (*(u8 *)((u8 *)(member) + 0x407)) >> 4, var_s0_5, var_s5, var_s6, var_s7);
                func_80082AA8(temp_v0, D_auto_802D5A4A, member + 0x40C, var_s4, local.spFC, var_s0_5, var_s5, var_s6, var_s7);
                var_a1_2 = D_auto_802D5A4C;
                goto block_80;
            }
            if (temp_a0_5 > 0) {
                temp_a1_5 = (*(u8 *)((u8 *)(local.spF4) + 0x3D));
                if ((temp_a1_5 != 0xFF) & (local.sp104 == 0)) {
                    temp_s0_4 = var_fp & 0xFF;
                    func_800849B0(temp_v0, (s32) *(&D_auto_802D5B82 + temp_a1_5), member + 0x40C, 2, 0, (u8) temp_s0_4);
                    func_800849B0(temp_v0, (s32) *(&D_auto_802D5B46 + ((*(u8 *)((u8 *)(local.spF4) + 0x3D)) * 2)), member + 0x54, 2, 0, (u8) temp_s0_4);
                }
                var_s1_2 = member + 0x54;
                var_s0_5 = var_fp & 0xFF;
                func_80082AA8(temp_v0, D_auto_802D5A46, var_s1_2, var_s4, (u8) (*(u8 *)((u8 *)(member) + 0x406)) >> 4, var_s0_5, var_s5, var_s6, var_s7);
                func_80082AA8(temp_v0, D_auto_802D5A48, var_s1_2, var_s4, (u8) (*(u8 *)((u8 *)(member) + 0x407)) >> 4, var_s0_5, var_s5, var_s6, var_s7);
                func_80082AA8(temp_v0, D_auto_802D5A56, member + 0x40C, var_s4, local.spFC, var_s0_5, var_s5, var_s6, var_s7);
                var_a1_2 = D_auto_802D5A58;
block_80:
                func_80082AA8(temp_v0, var_a1_2, var_s1_2, var_s4, local.spFC, var_s0_5, var_s5, var_s6, var_s7);
            }
            if (func_800EC644() != 0) {
                temp_s0_5 = var_fp & 0xFF;
                func_800849B0(temp_v0, (s32) D_auto_802D5B9A, member + 0x40C, 1, 0, (u8) temp_s0_5);
                func_800849B0(temp_v0, (s32) D_auto_802D5B98, member + 0x54, 1, 0, (u8) temp_s0_5);
            }
            break;
        }
    }
}
#else
INCLUDE_ASM("span_1000", func_8009D4DC);
#endif
