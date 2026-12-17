#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800E9538.h"
#include "include_asm.h"

#ifdef NON_MATCHING
#include "shared/bt_span_1000_code_8008B1F0.h"
#include "span_1000/code_8008F4EC.h"
#include "shared/bt_span_1000_code_800F29F0.h"

#include "game/offset_effect.h"

s32 func_800EDB20(void *source, u32 indexX, u32 yz) {
    OffsetEffect *effect = func_8008AD10(1, 39, 64);
    f32 *position = source;

    if (!effect) {
        return 1;
    }
    effect->index = indexX >> 16;
    effect->velocity.x = effect->velocity.y = effect->velocity.z = effect->gravity = 0.0f;
    effect->state[0] = effect->state[1] = 0;
    effect->size = D_auto_80137940[effect->index]->initialSize;
    effect->start = effect->timer = func_8007B268() >> 16;
    effect->elapsed = 0;
    effect->position.x = position[6] + (s16)indexX;
    effect->position.y = position[7] + (s16)(yz >> 16);
    effect->position.z = position[8] + (s16)yz;
    effect->angle = func_800F38F4();
    effect->spin = (effect->angle & 1) ? -100 : 100;
    return 1;
}
#else
INCLUDE_ASM("span_1000", func_800EDB20);
#endif

#ifdef NON_MATCHING
void func_800EDC64(OffsetEffect *effect, s32 *result) {
    Vec3f offset;
    EffectProfile *profile = D_auto_80137940[effect->index];

    effect->timer = (u32)func_8007B268() >> 16;
    effect->elapsed = effect->timer - effect->start;
    if (effect->elapsed > profile->duration) {
        if (profile->flags & 0x100) {
            effect->elapsed = 0;
            effect->state[0]++;
            effect->index++;
            effect->start = effect->timer;
        } else {
            *result = 2;
        }
        return;
    }
    effect->angle += effect->spin;
    effect->size = profile->initialSize + effect->elapsed *
        ((f32)(profile->finalSize - profile->initialSize) / profile->duration);
    effect->position.x += effect->velocity.x;
    effect->position.y += effect->velocity.y;
    effect->velocity.y += effect->gravity;
    effect->position.z += effect->velocity.z;
    if (profile->flags & 0x80) {
        offset.x = 0.0f;
        offset.z = D_auto_80074B48;
        offset.y = D_auto_80074B4C;
        func_800A7D10((f32 (*)[4])(effect->owner + 0x40C), &offset, &effect->position);
    }
    if ((profile->flags & 1) && effect->position.y <= effect->size) {
        effect->position.y = effect->size;
        effect->velocity.y = -effect->velocity.y / D_auto_80074B50;
        if (func_800F38F4() & 1) {
            effect->spin = -effect->spin;
        }
    }
}
#else
INCLUDE_ASM("span_1000", func_800EDC64);
#endif

INCLUDE_ASM("span_1000", func_800EDE64);
#ifdef NON_MATCHING
void func_8008C2EC(void *position, s32 radius);

s32 func_800EE000(void *source, u32 indexX, u32 yz) {
    OffsetEffect *effect = func_8008AD10(1, 40, 64);
    f32 *position = source;

    if (!effect) {
        return 1;
    }
    effect->index = indexX >> 16;
    effect->velocity.x = effect->velocity.y = effect->velocity.z = effect->gravity = 0.0f;
    effect->state[0] = effect->state[1] = 0;
    effect->size = D_auto_80137940[effect->index]->initialSize;
    effect->start = effect->timer = func_8007B268() >> 16;
    effect->elapsed = 0;
    effect->position.x = position[6] + (s16)indexX;
    effect->position.y = position[7] + (s16)(yz >> 16);
    effect->position.z = position[8] + (s16)yz;
    effect->angle = func_800F38F4();
    effect->spin = 0;
    if (D_auto_80137940[effect->index]->flags & 0x10) {
        func_8008C2EC(&effect->position, D_auto_80137940[effect->index]->finalSize);
    }
    return 1;
}
#else
INCLUDE_ASM("span_1000", func_800EE000);
#endif

#ifdef NON_MATCHING
void func_8008C6F0(s32 radius);

void func_800EE164(OffsetEffect *effect, s32 *result) {
    EffectProfile *profile = D_auto_80137940[effect->index];

    effect->timer = (u32)func_8007B268() >> 16;
    effect->elapsed = effect->timer - effect->start;
    if (effect->elapsed > profile->duration) {
        *result = 2;
        return;
    }
    effect->angle += effect->spin;
    effect->size = profile->initialSize + effect->elapsed *
        ((f32)(profile->finalSize - profile->initialSize) / profile->duration);
    if (profile->flags & 0x10) {
        func_8008C6F0(effect->size);
    }
}
#else
INCLUDE_ASM("span_1000", func_800EE164);
#endif

INCLUDE_ASM("span_1000", func_800EE28C);
#include <ultra64.h>
#include "game/sys_80076000.h"


void func_800EE4BC(void) {
    D_8033B631 = 0;
    D_8033B630 = 0;
}

INCLUDE_ASM("span_1000", func_800EE4D4);
INCLUDE_ASM("span_1000", func_800EE75C);
INCLUDE_ASM("span_1000", func_800EE8B4);
void func_800EEBEC(void *arg0, void *arg1, s32 unused2, void *arg3) {
    if ((*(s32 *)((u8 *)(arg1) + 8)) == 0) {
        if (func_800E3470((*(CombatUnit **)((u8 *)(arg1) + 0xC))) != 0) {
            if ((*(f32 *)((u8 *)(arg0) + 0x24)) < 0.0f) {
                if (D_8033B630 != 0) {
                    (*(s32 *)((u8 *)(arg3) + 0)) = 0xA;
                    (*(s32 **)((u8 *)(arg3) + 4)) = &D_auto_8013957C;
                    return;
                }
                goto block_7;
            }
            if (D_8033B631 != 0) {
                (*(s32 *)((u8 *)(arg3) + 0)) = 0xA;
                (*(s32 **)((u8 *)(arg3) + 4)) = &D_801395B8;
                return;
            }
            goto block_7;
        }
block_7:
        (*(s32 *)((u8 *)(arg3) + 0)) = 1;
    }
}
#ifdef NON_MATCHING
void func_800EECA0(void *arg0, void *arg1, s32 arg2, s32 unused3, void *arg4) {
    if ((arg2 == 0) && ((*(s32 *)((u8 *)(arg1) + 8)) == 0)) {
        if (func_800E3470((*(CombatUnit **)((u8 *)(arg1) + 0xC))) != 0) {
            if ((*(f32 *)((u8 *)(arg0) + 0x24)) < 0.0f) {
                if (D_8033B630 != 0) {
                    (*(s32 *)((u8 *)(arg4) + 0)) = 0xA;
                    (*(s32 **)((u8 *)(arg4) + 4)) = &D_auto_8013957C;
                    return;
                }
                goto block_8;
            }
            if (D_8033B631 != 0) {
                (*(s32 *)((u8 *)(arg4) + 0)) = 0xA;
                (*(s32 **)((u8 *)(arg4) + 4)) = &D_801395B8;
                return;
            }
            goto block_8;
        }
block_8:
        (*(s32 *)((u8 *)(arg4) + 0)) = 1;
    }
}
#else
INCLUDE_ASM("span_1000", func_800EECA0);
#endif
#ifdef NON_MATCHING
void func_800EED5C(u8 *owner) {
    Vec3f offset;
    Vec3f position;
    OffsetEffect *effect;

    offset.x = 0.0f;
    offset.z = D_80074BE0;
    offset.y = D_auto_80074BE4;
    func_800A7D10((f32 (*)[4])(owner + 0x40C), &offset, &position);
    effect = func_8008AD10(1, 42, 64);
    if (!effect) {
        return;
    }
    effect->index = 36;
    effect->owner = owner;
    effect->velocity.x = effect->velocity.y = effect->velocity.z = effect->gravity = 0.0f;
    effect->state[0] = 0;
    effect->state[1] = 1;
    effect->size = D_auto_80137940[effect->index]->initialSize;
    effect->start = effect->timer = func_8007B268() >> 16;
    effect->elapsed = 0;
    effect->position = position;
    effect->angle = func_800F38F4();
    effect->spin = (effect->angle & 1) ? -100 : 100;
}
#else
INCLUDE_ASM("span_1000", func_800EED5C);
#endif

INCLUDE_ASM("span_1000", func_800EEE58);
#ifdef NON_MATCHING
s32 func_800EF020(Vec3f *position, Vec3f *velocity) {
    OffsetEffect *effect = func_8008AD10(1, 39, 64);

    if (!effect) {
        return 1;
    }
    effect->index = 0;
    effect->velocity.x = velocity->x;
    effect->velocity.y = velocity->y < 0.0f ? -velocity->y : velocity->y;
    effect->velocity.z = velocity->z;
    effect->gravity = 0.0f;
    effect->state[0] = 0;
    effect->state[1] = 1;
    effect->size = D_auto_80137940[effect->index]->initialSize;
    effect->start = effect->timer = func_8007B268() >> 16;
    effect->elapsed = 0;
    effect->position = *position;
    effect->angle = func_800F38F4();
    effect->spin = (effect->angle & 1) ? -100 : 100;
    return 1;
}
#else
INCLUDE_ASM("span_1000", func_800EF020);
#endif

#include "game/sys_80076000.h"

s32 func_800EF11C(s32 arg0) {
    func_800EF16C(arg0 + 0x18, 0x23, 2);
    return 1;
}

s32 func_800EF144(s32 arg0) {
    func_800EF16C(arg0 + 0x18, 0x20, 0);
    return 1;
}

#ifdef NON_MATCHING
s32 func_800EF16C(s32 position, s32 index, s32 stage) {
    OffsetEffect *effect = func_8008AD10(1, 39, 64);
    f32 speed;

    if (!effect) {
        return 1;
    }
    speed = D_80074BF4;
    effect->index = index;
    effect->velocity.x = func_800F3880(speed);
    if (func_800F38F4() & 1) {
        effect->velocity.x = -effect->velocity.x;
    }
    effect->velocity.y = func_800F3880(D_auto_80074BF8) + D_auto_80074BFC;
    effect->velocity.z = func_800F3880(speed);
    if (func_800F38F4() & 1) {
        effect->velocity.z = -effect->velocity.z;
    }
    effect->state[0] = stage;
    effect->state[1] = 0;
    effect->gravity = D_auto_80074C00;
    effect->size = D_auto_80137940[effect->index]->initialSize;
    effect->start = effect->timer = func_8007B268() >> 16;
    effect->elapsed = 0;
    effect->position = *(Vec3f *)position;
    effect->angle = func_800F38F4();
    effect->spin = (effect->angle & 1) ? -2000 : 2000;
    return 1;
}
#else
INCLUDE_ASM("span_1000", func_800EF16C);
#endif
