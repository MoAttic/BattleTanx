#include "include_asm.h"
#include "shared/bt_unit.h"
#include "shared/bt_player.h"

#include <ultra64.h>
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_800F29F0.h"
void func_800A30A8(void)
{
    D_801260A0[0] = func_800F38F4() & 3;
    do {
        D_801260A0[1] = func_800F38F4() & 3;
    } while (D_801260A0[1] == D_801260A0[0]);
    do {
        D_801260A0[2] = func_800F38F4() & 3;
    } while (D_801260A0[2] == D_801260A0[1] || D_801260A0[2] == D_801260A0[0]);
    do {
        D_801260A0[3] = func_800F38F4() & 3;
    } while (D_801260A0[3] == D_801260A0[1] || D_801260A0[3] == D_801260A0[0] || D_801260A0[3] == D_801260A0[2]);
    D_801260A4[D_801260A0[0]] = 0;
    D_801260A4[D_801260A0[1]] = 1;
    D_801260A4[D_801260A0[2]] = 2;
    D_801260A4[D_801260A0[3]] = 3;
}

INCLUDE_ASM("span_1000", func_800A31C0);
#include "shared/bt_span_1000_code_800A27D0.h"




















#include "shared/bt_span_1000_code_8007A470.h"
#include "span_1000/code_80097038.h"
#include "span_1000/code_800A27D0.h"


                 /* extern */
                 /* extern */
                                /* extern */
                           /* extern */
                          /* unable to generate initializer: unknown type; const */
                          /* unable to generate initializer: unknown type; const */







void func_800A3D30(PlayerRecord *player) {
    Vec3f **offsets;
    s32 var_v0;
    CombatUnit *unit;
    unit = unitGetRecord(player->selectedUnit);
    if (unit->visible != 0) {
        if (player->soundMode == 1) {
            var_v0 = func_8007AAA0();
            offsets = (var_v0 >= 3) ? D_80126140[1] : D_80126140[0];
        } else {
            var_v0 = func_8007AAA0();
            offsets = (var_v0 >= 3) ? D_80126128[1] : D_80126128[0];
        }
        func_80078680(&player->camera, offsets[unit->kind]);
        cameraSetAnchor(&player->camera, unit->effect);
    }
}
#ifdef NON_MATCHING
#include "game/vehicle_data.h"
void *controllerReadMirrored(u16);
s32 func_80098780(void *);
s32 func_800A4A00(s16 *);
s32 func_800A5348(s16 *);
s32 func_800A5784(s16 *);

s32 func_800A3DE0(s16 *arg0) {
    PlayerRecord *player = (PlayerRecord *)arg0;
    Vec3f *(*var_v1)[3];
    Vec3f *(*var_v1_2)[3];
    f32 temp_f2;
    s16 *temp_s0;
    s16 *temp_s0_2;
    s16 *var_s0_2;
    s16 temp_a0;
    s16 temp_a0_2;
    s32 temp_v0;
    s32 temp_v0_4;
    s32 temp_v1;
    s32 var_s0;
    s32 var_s3;
    u32 var_s2_2;
    void *temp_v0_2;
    void *temp_v0_3;
    void *var_s2;

    var_s2 = NULL;
    if (player->isAi == 0) {
        var_s2 = controllerReadMirrored(player->type);
        if (((*(s32 *)((u8 *)(var_s2) + 8)) & 0x1000) && (D_8012578C != 0)) {
            if ((u32) D_8012578C < 3U) {
                player->value014 = (u8) (player->value014 ^ 1);
            } else if (((u32) D_8012578C < 8U) && ((u32) D_8012578C >= 6U)) {
                D_auto_801B4AD4 = 0;
            }
        }
    }
    if (player->active != 0) {
        var_s3 = 0;
        if ((func_8007C6D8() != 0) && ((player->value03E != 0) || (player->value040 != 0)) && ((player->count - player->value024) < (player->maxUnits - 1))) {
            func_800A5784(arg0);
        }
        var_s0 = 0;
        if (((player->roundKills != 0) || (player->value308 != 0)) && ((u8) player->count < (u8) player->maxUnits)) {
            var_s0 = 1;
        }
        if ((func_8007C6D8() != 0) && (player->isAi == 0)) {
            var_s0 &= -(player->value024 == 0);
        }
        temp_v1 = player->respawnTick;
        if (temp_v1 != 0) {
            if ((temp_v1 < D_801B4AA8) && (var_s0 != 0)) {
                if (func_800A5348(arg0) >= 0) {
                    player->respawnTick = 0;
                }
            }
        } else if (var_s0 != 0) {
            player->respawnTick = (s32) (D_801B4AA8 + player->respawnDelay);
            if ((func_8007AAF4()->unk0 == 0U) && (player->roundKills <= 0)) {
                temp_f2 = ((*(f32 *)((u8 *)(arg0) + 0x318)) / D_80072DD0) * D_auto_80072DD8;
                temp_v0 = player->respawnDelay + (s32) (((*(f32 *)((u8 *)(arg0) + 0x318)) / D_80072DD0) * D_auto_80072DD4);
                player->respawnDelay = temp_v0;
                if (temp_f2 < (f32) temp_v0) {
                    player->respawnDelay = (s32) temp_f2;
                }
            }
        }
        if ((player->isAi == 0) && (player->value014 == 0)) {
            if ((D_80134E68 == 0) && ((*(s32 *)((u8 *)(var_s2) + 8)) & player->controlFlags[2])) {
                temp_a0 = player->selectedUnit;
                if (temp_a0 != 0xFF) {
                    func_80098780(unitGetRecord(temp_a0));
                }
            }
            if (((D_8012578C == 1) | (D_8012578C == 5)) != 0) {
                if (((*(s32 *)((u8 *)(var_s2) + 8)) & player->controlFlags[4]) && (func_8007AAF4()->unk0 != 2U)) {
                    func_800A4A00(arg0);
                }
                if ((*(s32 *)((u8 *)(var_s2) + 8)) & player->controlFlags[3]) {
                    temp_a0_2 = player->selectedUnit;
                    if (temp_a0_2 != 0xFF) {
                        temp_v0_2 = unitGetRecord(temp_a0_2);
                        if ((*(s32 *)((u8 *)(temp_v0_2) + 0x504)) == (*(s32 *)((u8 *)(arg0) + 0xEC))) {
                            if (player->soundMode == 0) {
                                var_v1 = D_80126140;
                                if (func_8007AAA0() >= 3) {
                                    var_v1 = (Vec3f *(*)[3]) D_80126140[1];
                                }
                                temp_s0 = (s16 *)&player->camera;
                                func_80078654((AttachedCamera *) temp_s0, (*var_v1)[(*(s32 *)((u8 *)(temp_v0_2) + 0x18))]);
                                cameraSetAnchorMode((AttachedCamera *) temp_s0, 2);
                                player->soundMode = 1U;
                            } else {
                                var_v1_2 = D_80126128;
                                if (func_8007AAA0() >= 3) {
                                    var_v1_2 = (Vec3f *(*)[3]) D_80126128[1];
                                }
                                temp_s0_2 = (s16 *)&player->camera;
                                func_80078654((AttachedCamera *) temp_s0_2, (*var_v1_2)[(*(s32 *)((u8 *)(temp_v0_2) + 0x18))]);
                                cameraSetAnchorMode((AttachedCamera *) temp_s0_2, 2);
                                player->soundMode = 0U;
                            }
                        }
                    }
                }
            }
        }
        if (player->roundKills != 0) {
            var_s3 = 1;
        } else if (player->value308 != 0) {
            var_s3 = 1;
        } else {
            var_s2_2 = 0;
            if (player->value208 != 0) {
                var_s0_2 = arg0;
                if (player->value20C != 0) {
                    var_s3 = 1;
                } else {
                    goto loop_63;
                }
            } else {
                var_s0_2 = arg0;
                do {
loop_63:
                    temp_v0_3 = unitGetRecord(*var_s0_2);
                    if ((temp_v0_3 != NULL) && ((*(u8 *)((u8 *)(temp_v0_3) + 1)) != 0) && !((*(u16 *)((u8 *)(temp_v0_3) + 0x14)) & 0x100)) {
                        var_s3 = 1;
                    }
                    var_s2_2 += 1;
                    var_s0_2 += 2;
                } while (var_s2_2 < 5U);
            }
        }
        temp_v0_4 = var_s3 & 0xFFFF;
        player->active = temp_v0_4;
        if (temp_v0_4 == 0) {
            player->state = 0;
        }
    }
    if (player->isAi == 0) {
        func_80077E94((s16 *)&player->camera);
    }
    return player->active;
}
#else
INCLUDE_ASM("span_1000", func_800A3DE0);
#endif
#include "shared/bt_span_1000_code_800A27D0.h"
#include "span_1000/code_800A27D0.h"
#include "shared/bt_callback_word.h"
#include "shared/bt_span_1000_code_800F29F0.h"

/* func_800A424C -- the camera a player record carries (no load: the argument plus 0x48). */
AttachedCamera *func_800A424C(PlayerRecord *player) {
    return &player->camera;
}
struct A;




/* func_800A4254 -- the value func_800F3BE4 gives for the float at 0xB0, negated when the float at 0xB8 is negative, as a halfword. */


unsigned short func_800A4254(A *a) {
    unsigned short r;
    if (a->b8 < 0.0f) {
        r = -func_800F3BE4(a->b0);
    } else {
        r = func_800F3BE4(a->b0);
    }
    return r;
}

s32 func_800A42A4(PlayerRecord *player) {
    return player->value0F4;
}

s32 func_800A42B0(s32 arg0) {
    return ((CallbackWord *)arg0)->value;
}

