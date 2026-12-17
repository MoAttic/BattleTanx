#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800E9538.h"
#include "shared/bt_externs.h"
#include "shared/bt_span_1000_code_8008011C.h"
#include "shared/bt_span_1000_code_800F29F0.h"
#endif
#include "include_asm.h"

#include "shared/bt_span_1000_code_8008B1F0.h"
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_8007963C.h"







int func_8010874C(void * arg0, float * arg1, int arg2, void * arg3, void * arg4);


void func_800F3490(GrenadeEffect *e, s32 *status)
{
    f32 next[3];
    PointZX start;
    PointZX end;
    SegmentHit hit;
    f32 dot;

    start.x = e->x;
    start.z = e->z;
    if (--e->timer == 0) {
        func_800ED8C0(&e->x, 0x1A);
        func_800902BC(&e->x, 4);
        func_8009F958(e, &start, 100.0f, 22.0f, e->owner);
        func_80085B4C(5, e->x, e->z);
        *status = 2;
    }
    e->vy -= 2.0f;
    e->spin += 0x800;
    next[0] = e->x + e->vx;
    next[2] = e->z + e->vz;
    e->y += e->vy;
    if (e->y <= 15.0f) {
        e->vx -= e->vx * 0.15f;
        e->vz -= e->vz * 0.15f;
        e->vy = -e->vy * 0.8f;
        e->y = 15.0f;
    } else {
        e->vx -= e->vx * 0.01f;
        e->vz -= e->vz * 0.01f;
    }
    start.x = e->x;
    start.z = e->z;
    end.x = next[0];
    end.z = next[2];
    if (func_8010874C(&start, &end, 0x10, &hit, e->ignore)) {
        dot = hit.normalX * -e->vx + hit.normalZ * -e->vz;
        e->vx = ((dot * hit.normalX + e->vx) * 2.0f - e->vx) * (func_800F3880(0.6f) + 0.7f);
        e->vz = ((dot * hit.normalZ + e->vz) * 2.0f - e->vz) * (func_800F3880(0.6f) + 0.7f);
        e->vx -= e->vx * 0.6f;
        e->vz -= e->vz * 0.6f;
        e->ignore = 0;
        e->spin = -e->spin;
        if (e->vy > 5.0f) {
            func_80079A5C(func_80085B4C(0x1A, e->x, e->z), 2.0f);
        }
    } else {
        e->x = next[0];
        e->z = next[2];
    }
}

INCLUDE_RODATA("span_1000", D_80074F0C);
INCLUDE_RODATA("span_1000", D_80074F10);
INCLUDE_DATA("span_1000", D_80074F18);
INCLUDE_DATA("span_1000", D_80074F1C);
#ifdef NON_MATCHING
void func_800F3770(void *arg0) {
    struct {
        f32 sp18;
        f32 sp1C;
        f32 sp20;
        u8 reserved24[0x4];
        f32 sp28;
        u8 reserved2C[0x8];
        f32 sp34;
        u8 reserved38[0x8];
        f32 sp40;
        u8 reserved44[0x4];
        f32 sp48;
    } local;
    f32 *var_a2;
    f32 *var_a3;
    f32 temp_f20;
    f32 temp_f22;
    f32 temp_f24;
    s32 temp_a0;
    s32 temp_a1;

    var_a3 = &local.sp20;
    var_a2 = &D_80074E90;
    do {
        temp_a1 = (*(s32 *)((u8 *)(var_a2) + 0xC));
        (*(f32 *)((u8 *)(var_a3) + 0)) = (*(f32 *)((u8 *)(var_a2) + 0));
        (*(s32 *)((u8 *)(var_a3) + 4)) = (s32) (*(s32 *)((u8 *)(var_a2) + 4));
        (*(s32 *)((u8 *)(var_a3) + 8)) = (s32) (*(s32 *)((u8 *)(var_a2) + 8));
        (*(s32 *)((u8 *)(var_a3) + 0xC)) = temp_a1;
        var_a2 += 4;
        var_a3 += 4;
    } while (var_a2 != (&D_80074E90 + 0x40));
    *var_a3 = *var_a2;
    temp_f20 = D_80074F0C;
    temp_f24 = func_800F3AE0((*(u16 *)((u8 *)(arg0) + 0x26))) * temp_f20;
    temp_f22 = func_800F3B40((*(u16 *)((u8 *)(arg0) + 0x26))) * temp_f20;
    func_800A76A0(&local.sp20, arg0 + 0xC);
    local.sp34 = temp_f20;
    local.sp40 = temp_f24;
    local.sp28 = -temp_f24;
    local.sp20 = temp_f22;
    local.sp48 = temp_f22;
    temp_a0 = func_800821C0();
    local.sp1C = (*(f32 *)((u8 *)(arg0) + 0xC));
    local.sp18 = (*(f32 *)((u8 *)(arg0) + 0x14));
    func_80084A74(temp_a0, D_auto_802D5A7A, &local.sp20, 3, 0, &local.sp18);
}
#else
INCLUDE_ASM("span_1000", func_800F3770);
#endif
