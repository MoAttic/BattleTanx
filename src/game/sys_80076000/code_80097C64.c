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

INCLUDE_ASM("span_1000", func_8009D4DC);
