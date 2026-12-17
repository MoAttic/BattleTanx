#include "include_asm.h"

#include "shared/bt_span_1000_code_8008B1F0.h"
#include "game/sys_80076000.h"





void func_8010BEFC(EffectKind2B *effect, s32 *result)
{
    s32 lifetime = effect->lifetime;

    if (lifetime != -1) {
        if (lifetime != 0) {
            effect->lifetime = lifetime - 1;
        } else {
            *result = 2;
            return;
        }
    }
    if (effect->mode == 1) {
        effect->value3E += (u32)effect->drift;
    }
    if (effect->mode != 3) {
        effect->blend += effect->blendStep;
        if (effect->blend >= 0x100) {
            effect->currentIndex = effect->nextIndex;
            effect->nextIndex = D_80142B70[effect->nextIndex];
            effect->blend = 0;
        }
    }
}

INCLUDE_DATA("span_1000", D_80075520);
INCLUDE_ASM("span_1000", func_8010BFDC);
#ifdef NON_MATCHING
#include "game/overlay_drawing.h"

void func_8010C450(void *obj) {
    struct {
        f32 sp18[3];
        f32 sp24[3];
        f32 sp30[3];
        f32 sp3C[3];
        u8 sp48;
        u8 reserved49[7];
        u8 sp50;
        u8 reserved51[2];
        s8 sp53;
        u8 reserved54[8];
        s32 sp5C;
        u8 tail[32];
    } local;
    AttachedCamera *temp_s3;
    PlayerRecord *temp_v0;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f22;
    f32 temp_f24;
    f32 temp_f26;
    s32 var_a0;
    s32 var_a0_2;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_s5;
    u16 temp_s1;
    u32 temp_v1;
    u8 temp_a0;
    u8 temp_a0_2;
    void *temp_a0_3;
    void *temp_a0_4;
    void *temp_s2;
    void *temp_v0_2;
    void *temp_v0_3;
    void *temp_v0_4;
    void *temp_v0_5;
    void *temp_v0_6;
    void *temp_v0_7;
    void *temp_v0_8;
    void *temp_v0_9;

    func_800AA3D0(1);
    func_800AACCC(2U, (u16) (*(u8 *)((u8 *)(obj) + 0x3C)), 0);
    func_800AACCC(2U, (u16) (*(u8 *)((u8 *)(obj) + 0x3D)), 1);
    func_8007EB04(2);
    var_s5 = 0;
    temp_a0 = (*(u8 *)((u8 *)(obj) + 0x3E));
    temp_f20 = D_80075588;
    local.sp5C = func_8007AAA0();
    func_800AB24C(&local.sp48, &D_80142CB0, &D_auto_80142CB4, (f32) ((temp_a0 ^ ((s32) (temp_a0 << 0x18) >> 0x1F)) & 0x7F) / temp_f20);
    temp_a0_2 = (*(u8 *)((u8 *)(obj) + 0x3F));
    func_800AB24C(&local.sp50, &D_auto_80142CB8, &D_auto_80142CBC, (f32) ((temp_a0_2 ^ ((s32) (temp_a0_2 << 0x18) >> 0x1F)) & 0x7F) / temp_f20);
    local.sp53 = (s8) (*(u16 *)((u8 *)(obj) + 0x40));
    frameSetOverlayEnvColor(&local.sp48);
    func_800A9DA8(&local.sp50);
    temp_f24 = (f32) (*(u16 *)((u8 *)(obj) + 0x20));
    temp_f26 = (f32) (*(u16 *)((u8 *)(obj) + 0x22));
    temp_s2 = obj + 0x10;
    if (local.sp5C > 0) {
        do {
            temp_v0 = playerGetRecord(var_s5 & 0xFFFF);
            temp_s1 = (*(u16 *)((u8 *)(temp_v0) + 0xFC));
            temp_s3 = func_800A424C(temp_v0);
            func_8007EF1C(func_800A42A4(temp_v0));
            func_8007E9C8(&temp_v0->matrix, temp_s1);
            func_8007E824(&temp_s3->view, 1);
            temp_v1 = (*(u32 *)((u8 *)(obj) + 0xC));
            switch (temp_v1) {
            case 2:
                temp_f22 = -temp_f24;
                temp_f20_2 = -temp_f26;
                func_800786F4(temp_s3, temp_s2, temp_f22, temp_f20_2, (f32 (*)[3]) &local.sp18[0]);
                func_800786F4(temp_s3, temp_s2, temp_f24, temp_f20_2, (f32 (*)[3]) &local.sp24[0]);
                func_800786F4(temp_s3, temp_s2, temp_f24, temp_f26, (f32 (*)[3]) &local.sp30[0]);
                func_800786F4(temp_s3, temp_s2, temp_f22, temp_f26, (f32 (*)[3]) &local.sp3C[0]);
                func_8010C9E8((s32) obj, (f32 (*)[3]) &local.sp18[0]);
                break;
            default:
                var_s0 = 0;
                if (temp_v1 != 4) {

                } else {
                    var_a0 = 0 * 0x10;
                    do {
                        temp_a0_3 = var_a0 + &D_auto_80142BE0;
                        temp_v0_2 = ((*(s32 *)((u8 *)(temp_a0_3) + 0)) * 0xC) + &D_auto_80142B80;
                        local.sp18[0] = (*(f32 *)((u8 *)(obj) + 0x10)) + (temp_f24 * (*(f32 *)((u8 *)(temp_v0_2) + 0)));
                        local.sp18[1] = (*(f32 *)((u8 *)(temp_s2) + 4)) + (temp_f26 * (*(f32 *)((u8 *)(temp_v0_2) + 4)));
                        local.sp18[2] = (*(f32 *)((u8 *)(temp_s2) + 8)) + (temp_f24 * (*(f32 *)((u8 *)(temp_v0_2) + 8)));
                        temp_v0_3 = ((*(s32 *)((u8 *)(temp_a0_3) + 4)) * 0xC) + &D_auto_80142B80;
                        local.sp24[0] = (*(f32 *)((u8 *)(obj) + 0x10)) + (temp_f24 * (*(f32 *)((u8 *)(temp_v0_3) + 0)));
                        local.sp24[1] = (*(f32 *)((u8 *)(temp_s2) + 4)) + (temp_f26 * (*(f32 *)((u8 *)(temp_v0_3) + 4)));
                        local.sp24[2] = (*(f32 *)((u8 *)(temp_s2) + 8)) + (temp_f24 * (*(f32 *)((u8 *)(temp_v0_3) + 8)));
                        temp_v0_4 = ((*(s32 *)((u8 *)(temp_a0_3) + 8)) * 0xC) + &D_auto_80142B80;
                        local.sp30[0] = (*(f32 *)((u8 *)(obj) + 0x10)) + (temp_f24 * (*(f32 *)((u8 *)(temp_v0_4) + 0)));
                        local.sp30[1] = (*(f32 *)((u8 *)(temp_s2) + 4)) + (temp_f26 * (*(f32 *)((u8 *)(temp_v0_4) + 4)));
                        local.sp30[2] = (*(f32 *)((u8 *)(temp_s2) + 8)) + (temp_f24 * (*(f32 *)((u8 *)(temp_v0_4) + 8)));
                        temp_v0_5 = ((*(s32 *)((u8 *)(temp_a0_3) + 0xC)) * 0xC) + &D_auto_80142B80;
                        local.sp3C[0] = (*(f32 *)((u8 *)(obj) + 0x10)) + (temp_f24 * (*(f32 *)((u8 *)(temp_v0_5) + 0)));
                        local.sp3C[1] = (*(f32 *)((u8 *)(temp_s2) + 4)) + (temp_f26 * (*(f32 *)((u8 *)(temp_v0_5) + 4)));
                        var_s0 += 1;
                        local.sp3C[2] = (*(f32 *)((u8 *)(temp_s2) + 8)) + (temp_f24 * (*(f32 *)((u8 *)(temp_v0_5) + 8)));
                        func_8010C9E8((s32) obj, (f32 (*)[3]) &local.sp18[0]);
                        var_a0 = var_s0 * 0x10;
                    } while (var_s0 < 4);
                }
                break;
            case 3:
                var_s0_2 = 0;
                var_a0_2 = 0 * 0x10;
                do {
                    temp_a0_4 = var_a0_2 + &D_auto_80142C68;
                    temp_v0_6 = ((*(s32 *)((u8 *)(temp_a0_4) + 0)) * 0xC) + &D_auto_80142C20;
                    local.sp18[0] = (*(f32 *)((u8 *)(obj) + 0x10)) + (temp_f24 * (*(f32 *)((u8 *)(temp_v0_6) + 0)));
                    local.sp18[1] = (*(f32 *)((u8 *)(temp_s2) + 4)) + (temp_f26 * (*(f32 *)((u8 *)(temp_v0_6) + 4)));
                    local.sp18[2] = (*(f32 *)((u8 *)(temp_s2) + 8)) + (temp_f24 * (*(f32 *)((u8 *)(temp_v0_6) + 8)));
                    temp_v0_7 = ((*(s32 *)((u8 *)(temp_a0_4) + 4)) * 0xC) + &D_auto_80142C20;
                    local.sp24[0] = (*(f32 *)((u8 *)(obj) + 0x10)) + (temp_f24 * (*(f32 *)((u8 *)(temp_v0_7) + 0)));
                    local.sp24[1] = (*(f32 *)((u8 *)(temp_s2) + 4)) + (temp_f26 * (*(f32 *)((u8 *)(temp_v0_7) + 4)));
                    local.sp24[2] = (*(f32 *)((u8 *)(temp_s2) + 8)) + (temp_f24 * (*(f32 *)((u8 *)(temp_v0_7) + 8)));
                    temp_v0_8 = ((*(s32 *)((u8 *)(temp_a0_4) + 8)) * 0xC) + &D_auto_80142C20;
                    local.sp30[0] = (*(f32 *)((u8 *)(obj) + 0x10)) + (temp_f24 * (*(f32 *)((u8 *)(temp_v0_8) + 0)));
                    local.sp30[1] = (*(f32 *)((u8 *)(temp_s2) + 4)) + (temp_f26 * (*(f32 *)((u8 *)(temp_v0_8) + 4)));
                    local.sp30[2] = (*(f32 *)((u8 *)(temp_s2) + 8)) + (temp_f24 * (*(f32 *)((u8 *)(temp_v0_8) + 8)));
                    temp_v0_9 = ((*(s32 *)((u8 *)(temp_a0_4) + 0xC)) * 0xC) + &D_auto_80142C20;
                    local.sp3C[0] = (*(f32 *)((u8 *)(obj) + 0x10)) + (temp_f24 * (*(f32 *)((u8 *)(temp_v0_9) + 0)));
                    local.sp3C[1] = (*(f32 *)((u8 *)(temp_s2) + 4)) + (temp_f26 * (*(f32 *)((u8 *)(temp_v0_9) + 4)));
                    var_s0_2 += 1;
                    local.sp3C[2] = (*(f32 *)((u8 *)(temp_s2) + 8)) + (temp_f24 * (*(f32 *)((u8 *)(temp_v0_9) + 8)));
                    func_8010C9E8((s32) obj, (f32 (*)[3]) &local.sp18[0]);
                    var_a0_2 = var_s0_2 * 0x10;
                } while (var_s0_2 < 3);
                break;
            }
            var_s5 += 1;
        } while (var_s5 < local.sp5C);
    }
}
#else
INCLUDE_ASM("span_1000", func_8010C450);
#endif
#include <ultra64.h>
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_800A9FC4.h"

void func_8010C9E8(s32 unused, f32 (*v)[3]) {
    f32 one = D_8007558C;
    D_80142CC0 += 0x64;
    func_800A9C20();
    func_800AB0A4(one, one);
    func_800A9FC4((*v)[0], (*v)[1], (*v)[2]);
    v++;
    func_800AB0A4(0.0f, one);
    func_800A9FC4((*v)[0], (*v)[1], (*v)[2]);
    v++;
    func_800AB0A4(0.0f, 0.0f);
    func_800A9FC4((*v)[0], (*v)[1], (*v)[2]);
    v++;
    func_800AB0A4(one, 0.0f);
    func_800A9FC4((*v)[0], (*v)[1], (*v)[2]);
    func_800A9CC4();
    func_800AA328(0, 1, 2);
    func_800AA328(0, 2, 3);
}

#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void func_8010CAE8(Unknown8010CAE8 *obj) {
    void *other = obj;

    if (func_8007DBC4() == 0) {
        if (obj->value0C < 2) {
            func_8010BFDC(obj);
        } else {
            func_8010C450(other);
        }
    }
}
void func_8010CB4C(Unknown8009F34C *record, s32 enabled)
{
    if (enabled == 0) {
        record->value1C = 0;
    }
}
