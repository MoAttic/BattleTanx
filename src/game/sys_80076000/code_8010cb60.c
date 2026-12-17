#include "game/render_calls.h"
#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800e9538.h"
#include "shared/bt_span_1000_code_8008011c.h"
#include "span_1000/code_8008f4ec.h"
#include "shared/bt_span_1000_code_800f29f0.h"
#endif
#include "include_asm.h"

#include "shared/bt_span_1000_code_8008b1f0.h"
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_800f29f0.h"
#include "span_1000/code_8008f4ec.h"










s32 func_8010CB60(EffectKind2DParams *params)
{
    EffectKind2D *effect;
    u8 phase;

    effect = func_8008AD10(1, 0x2D, 0x3C);
    if (effect == 0) {
        return -1;
    }
    effect->value0C = params->value00;
    effect->value18 = params->value0C;
    effect->value1C = params->value10;
    effect->value20 = params->value14;
    effect->value24 = params->value18;
    effect->value28 = params->value1C;
    effect->value2C = params->value20;
    phase = func_800F38F4() & 7;
    effect->value30 = phase;
    effect->value32 = 0x80;
    effect->value31 = (phase + 1) % D_80142CD0;
    effect->value34 = func_800F38F4();
    effect->value35 = func_800F38F4();
    effect->value36 = 0;
    effect->value38 = 0x80;
    return 0;
}

#include <ultra64.h>
#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void func_8010CC44(EffectKind2D *effect) {
    s32 timer;
    u16 phase;

    timer = effect->value24;
    if (timer != -1) {
        if (timer != 0) {
            effect->value24 = timer - 1;
        }
    }
    if (effect->value32 > 0) {
        effect->value32 -= func_800F38F4() & 1;
        if (effect->value32 < 0) {
            effect->value32 = 0;
        }
    }
    effect->value34++;
    effect->value35++;
    phase = effect->value36 + effect->value38;
    effect->value36 = phase;
    if (phase >= 0x100) {
        effect->value30++;
        effect->value31++;
        effect->value30 = effect->value30 % D_80142CD0;
        effect->value36 = 0;
        effect->value31 = effect->value31 % D_80142CD0;
    }
}
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_800f29f0.h"
void func_8010CD4C(EffectKind2D *quad, f32 *center, f32 corners[4][3]) {
    u16 angle = quad->value18;
    f32 cosValue = func_800F3B40(angle);
    f32 dz = quad->value28 * -func_800F3AE0(angle);
    f32 h = quad->value2C;
    f32 dx = quad->value28 * cosValue;

    corners[0][2] = corners[3][2] = center[2] + dz;
    corners[0][0] = corners[3][0] = center[0] + dx;
    corners[1][2] = corners[2][2] = center[2] - dz;
    corners[1][0] = corners[2][0] = center[0] - dx;
    corners[0][1] = corners[1][1] = center[1] - h;
    corners[2][1] = corners[3][1] = center[1] + h;
}

#ifdef NON_MATCHING
#include "game/overlay_drawing.h"

void func_8010CE24(Unknown8010D388 *line, f32 *pos) {
    f32 sp10;
    f32 sp14;
    f32 sp18;
    f32 sp1C;
    f32 sp20;
    f32 sp24;
    f32 sp28;
    f32 sp2C;
    f32 sp30;
    f32 sp34;
    f32 sp38;
    f32 sp3C;
    u8 sp40[4];
    u8 sp48[4];
    f32 sp50;
    f32 sp54;
    f32 sp58;
    AttachedCamera *temp_s1;
    AttachedCamera *temp_s1_2;
    PlayerRecord *temp_v0_2;
    PlayerRecord *temp_v0_3;
    ViewMatrix *var_fp;
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f10;
    f32 temp_f10_2;
    f32 temp_f12;
    f32 temp_f12_2;
    f32 temp_f14;
    f32 temp_f14_2;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f20_3;
    f32 temp_f20_4;
    f32 temp_f24;
    f32 temp_f24_2;
    f32 temp_f26;
    f32 temp_f28;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f2_3;
    f32 temp_f2_4;
    f32 temp_f4;
    f32 temp_f4_2;
    f32 temp_f6;
    f32 temp_f6_2;
    f32 temp_f6_3;
    f32 temp_f6_4;
    f32 temp_f8;
    f32 temp_f8_2;
    f32 temp_f8_3;
    f32 temp_f8_4;
    s32 temp_s5;
    s32 var_s2;
    s32 var_s2_2;
    s32 var_s3;
    s32 var_s3_2;
    u16 temp_s0;
    u16 temp_s0_2;
    u16 var_s7;
    u8 temp_v0;
    u8 temp_v1;
    u8 temp_v1_2;

    temp_v1 = (*(u8 *)((u8 *)(line) + 0x34));
    temp_f20 = D_80075590;
    func_800AB24C(sp40, &D_80142CD8, &D_auto_80142CDC, (f32) ((temp_v1 ^ ((s32) (temp_v1 << 0x18) >> 0x1F)) & 0x7F) / temp_f20);
    temp_v1_2 = (*(u8 *)((u8 *)(line) + 0x35));
    func_800AB24C(sp48, &D_auto_80142CE0, &D_auto_80142CE4, (f32) ((temp_v1_2 ^ ((s32) (temp_v1_2 << 0x18) >> 0x1F)) & 0x7F) / temp_f20);
    frameSetVertexColor(sp48);
    frameSetOverlayEnvColor(sp40);
    temp_v0 = (*(u8 *)((u8 *)(line) + 0x33));
    D_auto_80142CD6 = temp_v0;
    D_auto_80142CD5 = temp_v0;
    D_80142CD4 = temp_v0;
    func_800A9DA8(&D_80142CD4);
    func_800AA3D0(4);
    func_800AA518(1, 0);
    func_8007EB04(2);
    var_s7 = 0;
    temp_s5 = func_8007AAA0();
    temp_f20_2 = func_800F3B40((u32) line->value18);
    temp_f28 = temp_f20_2 * D_auto_80075594;
    var_fp = NULL;
    temp_f24 = D_auto_80075598;
    var_s3 = 0;
    temp_f26 = func_800F3AE0((u32) line->value18) * D_auto_80075594;
    do {
        temp_f2 = (f32) var_s3;
        sp50 = (*(f32 *)((u8 *)(pos) + 0)) + (temp_f26 * temp_f2);
        sp58 = (*(f32 *)((u8 *)(pos) + 8)) + (temp_f28 * temp_f2);
        sp54 = (*(f32 *)((u8 *)(pos) + 4));
        temp_s0 = line->value18;
        temp_f20_3 = func_800F3B40((u32) temp_s0);
        temp_f8 = line->value28;
        temp_f6 = (*(f32 *)((u8 *)(line) + 0x2C));
        temp_f0 = temp_f8 * -func_800F3AE0((u32) temp_s0);
        temp_f12 = sp54 - temp_f6;
        temp_f2_2 = sp54 + temp_f6;
        temp_f8_2 = temp_f8 * temp_f20_3;
        temp_f14 = sp58 + temp_f0;
        temp_f6_2 = sp50 + temp_f8_2;
        var_s2 = 0;
        sp20 = temp_f12;
        temp_f10 = sp58 - temp_f0;
        sp14 = temp_f12;
        sp38 = temp_f2_2;
        sp2C = temp_f2_2;
        temp_f4 = sp50 - temp_f8_2;
        sp3C = temp_f14;
        sp18 = temp_f14;
        sp34 = temp_f6_2;
        sp10 = temp_f6_2;
        sp30 = temp_f10;
        sp24 = temp_f10;
        sp28 = temp_f4;
        sp1C = temp_f4;
        if (temp_s5 > 0) {
            do {
                temp_v0_2 = playerGetRecord(var_s2 & 0xFFFF);
                temp_s1 = func_800A424C(temp_v0_2);
                var_fp = &temp_v0_2->matrix;
                var_s7 = (*(u16 *)((u8 *)(temp_v0_2) + 0xFC));
                func_8007EF1C(func_800A42A4(temp_v0_2));
                func_8007E9C8(var_fp, var_s7);
                func_8007E824(&temp_s1->view, 1);
                var_s2 += 1;
                func_800A9C20();
                func_800AB0A4(0.0f, temp_f24);
                func_800A9FC4(sp10, sp14, sp18);
                func_800AB0A4(temp_f24, temp_f24);
                func_800A9FC4(sp1C, sp20, sp24);
                func_800AB0A4(temp_f24, 0.0f);
                func_800A9FC4(sp28, sp2C, sp30);
                func_800AB0A4(0.0f, 0.0f);
                func_800A9FC4(sp34, sp38, sp3C);
                func_800A9CC4();
                func_800AA328(0, 1, 2);
                func_800AA328(0, 2, 3);
            } while (var_s2 < temp_s5);
        }
        var_s3 += 1;
    } while (var_s3 < 2);
    func_800AA3D0(3);
    temp_f24_2 = D_auto_8007559C;
    var_s3_2 = 0;
    func_800AACCC(0U, (u16) (*(u8 *)((u8 *)(line) + 0x30)), 1);
    do {
        temp_f2_3 = (f32) var_s3_2;
        sp50 = (*(f32 *)((u8 *)(pos) + 0)) + (temp_f26 * temp_f2_3);
        sp58 = (*(f32 *)((u8 *)(pos) + 8)) + (temp_f28 * temp_f2_3);
        sp54 = (*(f32 *)((u8 *)(pos) + 4));
        temp_s0_2 = line->value18;
        temp_f20_4 = func_800F3B40((u32) temp_s0_2);
        temp_f8_3 = line->value28;
        temp_f6_3 = (*(f32 *)((u8 *)(line) + 0x2C));
        temp_f0_2 = temp_f8_3 * -func_800F3AE0((u32) temp_s0_2);
        temp_f12_2 = sp54 - temp_f6_3;
        temp_f2_4 = sp54 + temp_f6_3;
        temp_f8_4 = temp_f8_3 * temp_f20_4;
        temp_f14_2 = sp58 + temp_f0_2;
        temp_f6_4 = sp50 + temp_f8_4;
        var_s2_2 = 0;
        sp20 = temp_f12_2;
        temp_f10_2 = sp58 - temp_f0_2;
        sp14 = temp_f12_2;
        sp38 = temp_f2_4;
        sp2C = temp_f2_4;
        temp_f4_2 = sp50 - temp_f8_4;
        sp3C = temp_f14_2;
        sp18 = temp_f14_2;
        sp34 = temp_f6_4;
        sp10 = temp_f6_4;
        sp30 = temp_f10_2;
        sp24 = temp_f10_2;
        sp28 = temp_f4_2;
        sp1C = temp_f4_2;
        if (temp_s5 > 0) {
            do {
                temp_v0_3 = playerGetRecord(var_s2_2 & 0xFFFF);
                temp_s1_2 = func_800A424C(temp_v0_3);
                func_8007EF1C(func_800A42A4(temp_v0_3));
                func_8007E9C8(var_fp, var_s7 & 0xFFFF);
                func_8007E824(&temp_s1_2->view, 1);
                var_s2_2 += 1;
                func_800A9C20();
                func_800AB0A4(0.0f, temp_f24_2);
                func_800A9FC4(sp10, sp14, sp18);
                func_800AB0A4(temp_f24_2, temp_f24_2);
                func_800A9FC4(sp1C, sp20, sp24);
                func_800AB0A4(temp_f24_2, 0.0f);
                func_800A9FC4(sp28, sp2C, sp30);
                func_800AB0A4(0.0f, 0.0f);
                func_800A9FC4(sp34, sp38, sp3C);
                func_800A9CC4();
                func_800AA328(0, 1, 2);
                func_800AA328(0, 2, 3);
            } while (var_s2_2 < temp_s5);
        }
        var_s3_2 += 1;
    } while (var_s3_2 < 2);
}
#else
INCLUDE_ASM("span_1000", func_8010CE24);
#endif
void func_8010D388(Unknown8010D388 *line) {
    f32 pos[3];
    f32 c;
    f32 step;
    f32 s;
    f32 dx;
    f32 dz;
    s32 i;

    i = 0;
    c = func_800F3B40(line->value18);
    s = func_800F3AE0(line->value18);
    step = line->value28 + line->value28;
    dz = step * -s;
    dx = step * c;
    pos[2] = line->value14 - dz * line->value20 / D_800755A0;
    pos[0] = line->value0C - dx * line->value20 / D_800755A0;
    pos[1] = line->value10;
    for (; i < line->value20; i++) {
        func_8010CE24(line, pos);
        pos[2] += dz;
        pos[0] += dx;
    }
}
#ifdef NON_MATCHING
s32 func_8010D480(void *arg0, s32 arg1, f32 arg2, f32 arg3, u16 arg4, u8 arg5) {
    s32 var_s2;
    s32 var_v0;
    u32 temp_a0;
    void *temp_a0_2;
    void *temp_v0;

    var_s2 = 0x1E;
    temp_v0 = func_8008AD10(1, 0x1C, 0x34);
    var_v0 = -1;
    if (temp_v0 != NULL) {
        if (D_80134E64 == 0) {
            var_s2 = 0x2D;
        }
        temp_a0 = arg1 & 0xFFFF;
        (*(s32 *)((u8 *)(temp_v0) + 0x10)) = (s32) ((temp_a0 >> 2) & 3);
        (*(s8 *)((u8 *)(temp_v0) + 0xC)) = 0;
        (*(u8 *)((u8 *)(temp_v0) + 0xD)) = (u8) (arg1 & 3);
        (*(s32 *)((u8 *)(temp_v0) + 0x18)) = 0;
        (*(void **)((u8 *)(temp_v0) + 0x28)) = arg0;
        (*(s16 *)((u8 *)(temp_v0) + 0x14)) = (s16) (var_s2 * ((temp_a0 >> 4) & 0xFF));
        if (arg0 != NULL) {
            (*(s32 *)((u8 *)(temp_v0) + 0x2C)) = (s32) (*(s32 *)((u8 *)(arg0) + 4));
        }
        (*(f32 *)((u8 *)(temp_v0) + 0x1C)) = arg2;
        (*(f32 *)((u8 *)(temp_v0) + 0x20)) = arg3;
        (*(u16 *)((u8 *)(temp_v0) + 0x24)) = arg4;
        (*(u8 *)((u8 *)(temp_v0) + 0x30)) = arg5;
        (*(s8 *)((u8 *)(temp_v0) + 0x31)) = (s8) ((temp_a0 >> 0xC) & 3);
        temp_a0_2 = func_800821C0() + (*(u8 *)((u8 *)(temp_v0) + 0xD));
        var_v0 = 0;
        (*(u8 *)((u8 *)(temp_a0_2) + 0x560)) = (u8) ((*(u8 *)((u8 *)(temp_a0_2) + 0x560)) + 1);
    }
    return var_v0;
}
#else
INCLUDE_ASM("span_1000", func_8010D480);
#endif
#ifdef NON_MATCHING
#include "game/vehicle_data.h"
s32 func_800A4D10(PlayerRecord *);
s32 func_800A4D1C(PlayerRecord *);
s32 func_80107A14(AreaBox *, s32, u32 *, s32 *);

void func_8010D59C(void *arg0, s32 *arg1) {
    u32 hits[16];
    AreaBox sp60;
    s32 sp78;
    PlayerRecord *temp_s4;
    s16 *unitId;
    s32 temp_v0;
    s32 temp_v1;
    s32 var_s1;
    u32 *var_s0;
    u32 temp_v1_2;
    u32 var_s3;
    void *temp_a0;

    temp_a0 = (*(void **)((u8 *)(arg0) + 0x28));
    temp_s4 = playerGetRecord((u16) (*(u8 *)((u8 *)(arg0) + 0xD)));
    if (temp_a0 != NULL) {
        if ((*(s32 *)((u8 *)(temp_a0) + 4)) == (*(s32 *)((u8 *)(arg0) + 0x2C))) {
            if ((*(u8 *)((u8 *)(temp_a0) + 0xE)) != 0) {
                playerShowTimedMessage(playerGetRecord(0U), 0x22, 3.0f);
                goto block_4;
            }
            goto block_5;
        }
block_4:
        *arg1 = 2;
        return;
    }
block_5:
    if (((((*(u8 *)((u8 *)(arg0) + 0x30)) != 0x45) && ((*(u8 *)((u8 *)(arg0) + 0x31)) != 1)) || (temp_s4->value023 & 1)) && (((*(s32 *)((u8 *)(arg0) + 0x18)) + (*(s16 *)((u8 *)(arg0) + 0x14))) < D_801B4AA8) && (var_s3 = 0, ((func_800F38F4() & 0xF) == 0)) && (func_800A4D10(temp_s4) & 0xFF)) {
        temp_v1 = (*(s32 *)((u8 *)(arg0) + 0x10));
        switch (temp_v1) {
        case 0:
            break;
        case 1:
            var_s3 = 1;
            break;
        case 3:
            func_800F38F4();

        case 2:
            var_s3 = 2;
            break;
        }
        func_80096E80((*(f32 *)((u8 *)(arg0) + 0x1C)), (*(f32 *)((u8 *)(arg0) + 0x20)), ((*(u16 *)((u8 *)(arg0) + 0x24)) + 0x200) & 0xFFFF, var_s3, &sp60, D_800755B0);
        var_s1 = 0;
        if ((func_80107A14(&sp60, 0x10, hits, &sp78) & 0xFF) && (var_s0 = hits, (sp78 > 0))) {
loop_24:
            temp_v1_2 = *var_s0;
            if (temp_v1_2 >= 4U) {
                temp_v0 = (*(s32 *)((u8 *)(temp_v1_2) + 8));
                switch (temp_v0) {
                case 26:
                    if (D_auto_802C393C != NULL) {
                        D_auto_802C393C(*var_s0, (s32) arg0, 4, 0, 0);
                    }
                    goto block_30;
                case 5:
                    if (temp_v1_2 == (*(void **)((u8 *)(arg0) + 0x28))) {
                        goto block_30;
                    }
                    break;
                }
            } else {
block_30:
                var_s1 += 1;
                var_s0++;
                if (var_s1 >= sp78) {
                    var_s1 = 0;
                    goto block_32;
                }
                goto loop_24;
            }
        } else {
block_32:
            unitId = temp_s4->unitIds;
loop_33:
            var_s1 += 1;
            if ((*(u8 *)((u8 *)(unitGetRecord(*unitId)) + 1)) != 0) {
                unitId++;
                if (var_s1 >= 5) {

                } else {
                    goto loop_33;
                }
            } else {
                func_8009FA70(*unitId, (u16) (*(u8 *)((u8 *)(arg0) + 0xD)), arg0 + 0x1C, (s32) var_s3, (u8) (s32) (*(u8 *)((u8 *)(arg0) + 0x30)), 0U, 1U);
                (*(s32 *)((u8 *)(arg0) + 0x18)) = (s32) D_801B4AA8;
                func_800A4D1C(temp_s4);
            }
        }
    }
}
#else
INCLUDE_ASM("span_1000", func_8010D59C);
#endif
INCLUDE_DATA("span_1000", D_8010D844);
