#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800E9538.h"
#include "span_1000/code_8008F4EC.h"
#include "shared/bt_span_1000_code_8008011C.h"
#include "shared/bt_span_1000_code_800F29F0.h"
#include "include_asm.h"

#include "shared/bt_span_1000_code_8008F248.h"
#include <ultra64.h>
#include "span_1000/code_8008F4EC.h"

struct Unknown800917C4;




/*
 * Copies the two 16-bit fields at offsets 8 and 0xA from one structure to
 * another.  Both loads are `lhu` and both stores are `sh`, which fixes the
 * fields as unsigned 16-bit halfwords, and the single register reused for both
 * copies is what a named temporary variable produces.
 */



void func_800917C4(Unknown800917C4 *src, Unknown800917C4 *dst) {
    unsigned short value;

    value = src->unk8;
    dst->unk8 = value;
    value = src->unkA;
    dst->unkA = value;
}

struct E;




/* func_800917D8 -- copies the pair of halfwords at 0x8 and 0xA from each of n 16-byte records to another array. */


void func_800917D8(int n, E *src, E *dst) {
    int i;
    for (i = 0; i < n; i++) {
        dst[i].a = src[i].a;
        dst[i].b = src[i].b;
    }
}

#ifdef NON_MATCHING
#include "game/mapped_data.h"

typedef struct Record80091814A {
    u8 value00;
    u8 reserved01[0x1];
    u16 value02;
    void *value04;
} Record80091814A;

typedef struct Record80091814B {
    u8 reserved00[0x8];
    u16 value08;
    u16 value0A;
} Record80091814B;

void func_80091814(s32 *arg0, s32 arg1) {
    s32 *var_t1;
    s32 var_t0;
    u16 temp_v0;
    u32 temp_v1;
    void *var_a2;
    void *var_a3;

    if (*arg0 != 0xB8000000) {
        var_t1 = arg0;
        do {
            if (((Record80091814A *)var_t1)->value00 == 4) {
                var_a2 = ((Record80091814A *)var_t1)->value04;
                var_t0 = 0;
                temp_v1 = (u16) ((Record80091814A *)var_t1)->value02 >> 0xA;
                if (temp_v1 != 0) {
                    var_a3 = arg1 + ((u8 *)var_a2 - (u8 *)arg0);
                    do {
                        ((Record80091814B *)var_a3)->value08 = (u16) ((Record80091814B *)var_a2)->value08;
                        temp_v0 = ((Record80091814B *)var_a2)->value0A;
                        var_t0 += 1;
                        var_a2 += 0x10;
                        ((Record80091814B *)var_a3)->value0A = temp_v0;
                        var_a3 += 0x10;
                    } while (var_t0 < (s32) temp_v1);
                }
            }
            var_t1 += 2;
        } while (*var_t1 != 0xB8000000);
    }
}
#else
INCLUDE_ASM("span_1000", func_80091814);
#endif

#include "game/sys_80076000.h"
#include "shared/bt_records.h"
#include "shared/bt_externs.h"

void func_8009189C(s32 t, Unknown8009189C *start, Unknown8009189C *end, Unknown8009189C *out)
{
    out->value00 = start->value00 + (((end->value00 - start->value00) * t) >> 8);
    out->value02 = start->value02 + (((end->value02 - start->value02) * t) >> 8);
    out->value04 = start->value04 + (((end->value04 - start->value04) * t) >> 8);
    out->value0C = start->value0C + (((s32)(end->value0C - start->value0C) * t) >> 8);
    out->value0D = start->value0D + (((s32)(end->value0D - start->value0D) * t) >> 8);
    out->value0E = start->value0E + (((s32)(end->value0E - start->value0E) * t) >> 8);
}

#ifdef NON_MATCHING
typedef struct Record8009196CA {
    s16 value00;
    s16 value02;
    s16 value04;
    u8 reserved06[0x6];
    u8 value0C;
    u8 value0D;
    u8 value0E;
} Record8009196CA;

typedef struct Record8009196CB {
    s16 value00;
    s16 value02;
    s16 value04;
    u8 reserved06[0x6];
    s8 value0C;
    s8 value0D;
    s8 value0E;
} Record8009196CB;

void func_8009196C(s32 arg0, s32 arg1, void *arg2, void *arg3, void *arg4) {
    s16 temp_v1;
    s16 temp_v1_2;
    s16 temp_v1_3;
    s32 temp_v0;
    s32 var_t1;
    u8 temp_v1_4;
    u8 temp_v1_5;
    u8 temp_v1_6;
    void *var_a2;
    void *var_a3;
    void *var_t0;

    var_a2 = arg2;
    var_a3 = arg3;
    var_t1 = 0;
    if (arg1 > 0) {
        var_t0 = arg4;
        do {
            temp_v1 = ((Record8009196CA *)var_a2)->value00;
            ((Record8009196CB *)var_t0)->value00 = (s16) (temp_v1 + ((s32) ((((Record8009196CA *)var_a3)->value00 - temp_v1) * arg0) >> 8));
            temp_v1_2 = ((Record8009196CA *)var_a2)->value02;
            ((Record8009196CB *)var_t0)->value02 = (s16) (temp_v1_2 + ((s32) ((((Record8009196CA *)var_a3)->value02 - temp_v1_2) * arg0) >> 8));
            temp_v1_3 = ((Record8009196CA *)var_a2)->value04;
            ((Record8009196CB *)var_t0)->value04 = (s16) (temp_v1_3 + ((s32) ((((Record8009196CA *)var_a3)->value04 - temp_v1_3) * arg0) >> 8));
            temp_v1_4 = ((Record8009196CA *)var_a2)->value0C;
            ((Record8009196CB *)var_t0)->value0C = (s8) (temp_v1_4 + ((s32) ((((Record8009196CA *)var_a3)->value0C - temp_v1_4) * arg0) >> 8));
            temp_v1_5 = ((Record8009196CA *)var_a2)->value0D;
            ((Record8009196CB *)var_t0)->value0D = (s8) (temp_v1_5 + ((s32) ((((Record8009196CA *)var_a3)->value0D - temp_v1_5) * arg0) >> 8));
            temp_v1_6 = ((Record8009196CA *)var_a2)->value0E;
            temp_v0 = (((Record8009196CA *)var_a3)->value0E - temp_v1_6) * arg0;
            var_t1 += 1;
            var_a2 += 0x10;
            var_a3 += 0x10;
            ((Record8009196CB *)var_t0)->value0E = (s8) (temp_v1_6 + (temp_v0 >> 8));
            var_t0 += 0x10;
        } while (var_t1 < arg1);
    }
}
#else
INCLUDE_ASM("span_1000", func_8009196C);
#endif

#ifdef NON_MATCHING
/* Intermediate frames keep the destination texture coordinates and alpha.
 * The low half of the shifted product also handles descending components. */
static s16 sceneBlendComponent(s32 from, s32 to, s32 weight) {
    return from + (((u32)(to - from) * weight) >> 8);
}

void func_80091A60(s32 weight, Gfx *start, Gfx *end, Gfx *output) {
    Gfx *source = weight == 256 ? end : start;
    Vtx *from, *to, *dst;
    u32 command, offset, count;
    s32 i, axis;

    for (i = 0; start[i].words.w0 != ((u32)G_ENDDL << 24); i++) {
        command = source[i].words.w0;
        if ((command >> 24) != G_VTX) {
            continue;
        }
        from = (Vtx *)source[i].words.w1;
        offset = (u8 *)from - (u8 *)source;
        dst = (Vtx *)((u8 *)output + offset);
        count = (command >> 10) & 63;
        if (weight == 0 || weight == 256) {
            bcopy(from, dst, count * sizeof(Vtx));
            continue;
        }
        to = (Vtx *)((u8 *)end + offset);
        for (; count != 0; count--, from++, to++, dst++) {
            for (axis = 0; axis < 3; axis++) {
                dst->v.ob[axis] = sceneBlendComponent(from->v.ob[axis], to->v.ob[axis], weight);
                dst->v.cn[axis] = sceneBlendComponent(from->v.cn[axis], to->v.cn[axis], weight);
            }
        }
    }
}
#else
INCLUDE_ASM("span_1000", func_80091A60);
#endif
Unknown80091CA4 *func_80091CA4(s32 value0C, s32 value10, s32 value14)
{
    Unknown80091CA4 *effect;

    effect = func_8008AD10(0, 0x13, sizeof(Unknown80091CA4));
    if (effect == 0) {
        return 0;
    }
    effect->value0C = value0C;
    effect->value10 = value10;
    effect->value14 = value14;
    return effect;
}
#include "shared/bt_span_1000_code_80091A60.h"
#include "shared/bt_span_1000_code_8008011C.h"
#include "span_1000/code_800E0B00.h"
#include "game/sys_80076000.h"
/* func_80091D04 -- stores 2 through its second argument and returns 2. */

int func_80091D04(void *unused, int *out) {
    *out = 2;
    return 2;
}

void func_80091D10(Data80135834Ptr *arg0) {
    func_80084CC4(func_800821C0(), arg0->unkC, 0, arg0->unk10, 6, 0, arg0->unk14, D_80071E90);
}

Unknown80091D6C *func_80091D6C(s32 index, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, u16 flags, u8 value0C)
{
    Unknown80091D6C *effect;
    Unknown80091D6C_3 *context;
    Unknown80091D6C_2 *slot;
    Unknown80091D6C_1 *entry;

    effect = func_8008AD10(0, 9, 0x20);
    if (effect == 0) {
        return 0;
    }
    effect->value0C = value0C;
    effect->value12 = index;
    context = func_800821C0();
    entry = &context->value568[effect->value12];
    slot = &context->value56C[entry->value52];
    effect->value14 = func_80106D18(effect, arg1, arg2, arg3, arg4, arg5, arg6, 0x56, flags);
    {
        Unknown80091D6C *e = effect;
        u8 v = slot->value00;
        e->value0E = 0;
        e->value10 = 0;
        e->value1C = 0xA;
        e->value18 = 0;
        e->value0D = v;
        return e;
    }
}
Unknown80091E98_3 *func_80091E98(s32 group, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, u16 arg7,
                                 s32 flags, u8 arg9) {
    Unknown80091E98_3 *effect;
    Unknown80091E98_2 *tables;
    Unknown80091E98 *groupInfo;
    Unknown80091E98_1 *set;
    s16 attr;
    u8 mode;

    effect = func_8008AD10(0, 5, 0x28);
    mode = flags;
    if (effect == 0) {
        return 0;
    }
    effect->value14 = group;
    tables = func_800821C0();
    groupInfo = &tables->value568[effect->value14];
    set = &tables->value56C[groupInfo->value52];
    effect->value18 = func_80106D18(effect, arg1, arg2, arg3, arg4, arg5, arg6, 0xF85F, arg7);
    if (flags & 8) {
        effect->value0D = set->value00 - 2;
    } else if (flags & 4) {
        effect->value0D = set->value00 - 1;
    } else {
        effect->value0D = set->value00;
    }
    attr = (-((mode & 0x20) == 0) & 0x11) | 1;
    effect->value0E = 0;
    effect->value10 = 0;
    effect->value0C = mode;
    effect->value12 = attr;
    effect->value24 = 0;
    effect->value1C = 0;
    effect->value16 = arg9;
    return effect;
}
#ifdef NON_MATCHING
typedef struct SceneModelRange {
    u8 count, reserved01;
    u16 first;
} SceneModelRange;

typedef struct SceneModelRef {
    u16 reserved00, group;
    u8 reserved04[8];
} SceneModelRef;

void func_8009201C(Unknown80091D6C *effect, s32 *result) {
    Scene *scene;
    SceneObject *object;
    SceneModelRef *refs;
    SceneModelRange *models, *groups, *current, *start, *end;
    SceneModelPart *parts;
    Gfx *lists;
    f32 position[3];
    u16 model;
    s32 i, left;
    s16 weight;

    if (effect->value0C & 2) {
        scene = func_800821C0();
        object = &scene->objects[effect->value12];
        models = (SceneModelRange *)scene->reserved56C + object->alternateModel;
        position[0] = object->x;
        position[1] = 0;
        position[2] = object->z;
        model = models->first + (models->count >= 3 ? 2 : 0);
        if (effect->value0C & 8) {
            func_80090428(model, position, 0, object->heading, 0, effect->value1E, object->flags & 15);
        } else {
            func_800905D8(model, position, 0, object->heading, 0, object->flags & 15, 0);
        }
        object->flags &= 15;
        func_80107170(effect->value14);
        *result = 2;
        return;
    }

    left = 15 - ++effect->value10;
    weight = (225 - left * left) * 256 / 225;
    scene = func_800821C0();
    object = &scene->objects[effect->value12];
    models = (SceneModelRange *)scene->reserved56C + object->alternateModel;
    refs = scene->modelRefs;
    groups = scene->modelGroups;
    model = models->first + (u8)effect->value0E;
    current = &groups[refs[object->model].group];
    start = &groups[refs[model].group];
    end = &groups[refs[model + 1].group];
    if (current->count != start->count || current->count != end->count) {
        return;
    }
    if (effect->value10 == 1) {
        func_80085B4C(2, object->x, object->z);
        position[0] = object->x;
        position[1] = 0;
        position[2] = object->z;
        func_800ED8C0((Unknown800ED8C0 *)position, 7);
        parts = scene->modelParts;
        for (i = 0; i < current->count; i++) {
            parts[current->first + i].frame = parts[end->first + i].frame;
            parts[current->first + i].animation = parts[end->first + i].animation;
        }
    }
    lists = scene->parts;
    parts = scene->modelParts;
    for (i = 0; i < current->count; i++) {
        func_80091A60(weight, &lists[parts[start->first + i].part],
                      &lists[parts[end->first + i].part], &lists[parts[current->first + i].part]);
    }
    if (effect->value10 == 15) {
        effect->value10 = 0;
        effect->value0E++;
        func_80106CCC(effect->value14, 0x44);
        *result = 1;
        object->kind = 0x1C;
    }
}
#else
INCLUDE_ASM("span_1000", func_8009201C);
#endif

#ifdef NON_MATCHING
typedef struct Record80092408A {
    f32 value00;
    f32 value04;
    f32 value08;
    f32 value0C;
    f32 value10;
    f32 value14;
    f32 value18;
    f32 value1C;
} Record80092408A;

void func_80092408(void *arg0) {
    f32 temp_f4;
    f32 temp_f6;
    s32 var_v1;
    void *var_a0;

    var_a0 = arg0;
    temp_f6 = (((Record80092408A *)var_a0)->value04 + ((Record80092408A *)var_a0)->value0C + ((Record80092408A *)var_a0)->value14 + ((Record80092408A *)var_a0)->value1C) / D_80071E94;
    var_v1 = 0;
    temp_f4 = (((Record80092408A *)var_a0)->value00 + ((Record80092408A *)var_a0)->value08 + ((Record80092408A *)var_a0)->value10 + ((Record80092408A *)var_a0)->value18) / D_80071E94;
    do {
        var_v1 += 1;
        ((Record80092408A *)var_a0)->value04 = (f32) (temp_f6 + ((((Record80092408A *)var_a0)->value04 - temp_f6) * 1.1f));
        ((Record80092408A *)var_a0)->value00 = (f32) (temp_f4 + ((((Record80092408A *)var_a0)->value00 - temp_f4) * 1.1f));
        var_a0 += 8;
    } while (var_v1 < 4);
}
#else
INCLUDE_ASM("span_1000", func_80092408);
#endif

void func_8009249C(Unknown8009249C *effect)
{
    f32 scale;

    scale = D_80071E9C;
    effect->value06 = (s32)(effect->value06 * scale);
    effect->value08 = (s32)(effect->value08 * scale);
    effect->value0A = (s32)(effect->value0A * scale);
    effect->value0C = (s32)(effect->value0C * scale);
    effect->value0E = (s32)(effect->value0E * scale);
}
#include "shared/bt_span_1000_code_80091A60.h"
#include "shared/bt_span_1000_code_80107168.h"
/* Scale the query box, collect nearby results, and dispatch their callbacks. */
void func_80092534(QueryObject *object) {
    QueryWork work;
    int i;
    float f0, f1, f2, f3, f4;
    work.box = D_803B8254[object->index].box;
    f0 = work.box.values[3] * D_80071EA0;
    f1 = work.box.values[4] * D_80071EA0;
    f2 = work.box.values[5] * D_80071EA0;
    f3 = work.box.values[6] * D_80071EA0;
    f4 = work.box.values[7] * D_80071EA0;
    work.box.values[3] = (int)f0;
    work.box.values[4] = (int)f1;
    work.box.values[5] = (int)f2;
    work.box.values[6] = (int)f3;
    work.box.values[7] = (int)f4;
    func_80107A14(&work.box, 0x20, work.results, &work.count);
    for (i = 0; i < work.count; i++) {
        if ((u32)work.results[i] >= 4 && D_802C3804[work.results[i]->kind].callback != 0) {
            D_802C3804[work.results[i]->kind].callback(work.results[i], object, 0, work.callbackData, work.callbackOutput);
        }
    }
}

INCLUDE_ASM("span_1000", func_80092734);
#ifdef NON_MATCHING
#include "shared/bt_externs.h"
#include "shared/bt_span_1000_code_800824E4.h"

typedef struct SequenceDamage {
    SequenceEffect sequence;
    u16 reserved10;
    s16 remaining;
    s16 object;
} SequenceDamage;

typedef struct SequenceHit {
    u8 reserved00[16];
    s32 damage;
    u16 reserved14;
    u16 player;
    u8 value18;
} SequenceHit;

void func_80093080(void *target, EffectContact *sender, void *data, s32 *result) {
    SequenceDamage *effect = target;
    SequenceHit *hit = data;
    SceneObject *object;
    PlayerRecord *owner, *attacker;

    switch (sender->header.kind) {
    case 2:
    case 12:
    case 22:
    case 34:
        object = &func_800821C0()->objects[effect->object];
        if (object->kind == 20 && !hit->value18) {
            hit->damage = 0;
        }
        effect->remaining -= hit->damage;
        if (effect->remaining < 0) {
            effect->remaining = 0;
        }
        if (effect->sequence.flags & 0x80) {
            *result = 0;
            return;
        }
        if (object->kind >= 11 && object->kind <= 14) {
            playerShowTimedMessage(playerGetRecord(D_801260A4[object->kind - 11]), 1, 3.0f);
        }
        if (effect->remaining) {
            *result = 2;
            return;
        }
        func_8008B89C(effect);
        effect->sequence.flags |= 0x80;
        *result = 0;
        func_80093F3C(effect);
        effect->remaining = (effect->sequence.flags & 0x20) ? 1 : 17;
        if (effect->sequence.step == effect->sequence.stepCount - 2 &&
            object->kind >= 11 && object->kind <= 14) {
            owner = playerGetRecord(D_801260A4[object->kind - 11]);
            attacker = playerGetRecord(hit->player);
            if (owner->team != attacker->team) {
                func_800A59E8(attacker, 1000);
            }
        }
        return;
    case 0:
        func_80099CD8(sender->unit, 0x11);
        break;
    }
    *result = 0;
}
#else
INCLUDE_ASM("span_1000", func_80093080);
#endif
void func_80093338(void *arg0, s32 unused1, s32 unused2, void *arg3) {
    void *temp_v0;

    if ((s32) (*(u8 *)((u8 *)(arg0) + 0xE)) < ((*(u8 *)((u8 *)(arg0) + 0xD)) - 1)) {
        (*(s8 *)((u8 *)(arg3) + 0)) = 1;
        temp_v0 = (*(s32 *)((u8 *)(func_800821C0()) + 0x568)) + ((*(s16 *)((u8 *)(arg0) + 0x14)) * 0x58);
        (*(f32 *)((u8 *)(arg3) + 8)) = (f32) (*(f32 *)((u8 *)(temp_v0) + 0x4C));
        (*(f32 *)((u8 *)(arg3) + 4)) = (f32) (*(f32 *)((u8 *)(temp_v0) + 0x48));
    }
}
#include "game/sys_80076000.h"
#include "span_1000/code_8008F4EC.h"
void func_800933B8(SequenceEffect *effect)
{
    if (effect->step < effect->stepCount - 1) {
        func_8008B89C(effect);
        func_80093F3C(effect);
        effect->flags |= 0x10;
    }
}

void func_80093410(SequenceEffect *effect)
{
    if (effect->step < effect->stepCount - 1) {
        func_8008B89C(effect);
        func_80093F3C(effect);
    }
}
#ifdef NON_MATCHING
void func_8009345C(void *arg0, EffectContact *sender, u32 arg2, void *arg3, void *arg4) {
    void *temp_v0;

    switch (arg2) {
    case 0:
        func_80093080(arg0, sender, arg3, arg4);
        return;
    case 2:
        if ((s32) (*(u8 *)((u8 *)(arg0) + 0xE)) < ((*(u8 *)((u8 *)(arg0) + 0xD)) - 1)) {
            (*(s8 *)((u8 *)(arg4) + 0)) = 1;
            temp_v0 = (*(s32 *)((u8 *)(func_800821C0()) + 0x568)) + ((*(s16 *)((u8 *)(arg0) + 0x14)) * 0x58);
            (*(f32 *)((u8 *)(arg4) + 8)) = (f32) (*(f32 *)((u8 *)(temp_v0) + 0x4C));
            (*(f32 *)((u8 *)(arg4) + 4)) = (f32) (*(f32 *)((u8 *)(temp_v0) + 0x48));
            return;
        }
        return;
    case 3:
        if ((s32) (*(u8 *)((u8 *)(arg0) + 0xE)) < ((*(u8 *)((u8 *)(arg0) + 0xD)) - 1)) {
            func_8008B89C(arg0);
            func_80093F3C(arg0);
            (*(u8 *)((u8 *)(arg0) + 0xC)) = (u8) ((*(u8 *)((u8 *)(arg0) + 0xC)) | 0x10);
            return;
        }
        break;
    case 7:
        if ((s32) (*(u8 *)((u8 *)(arg0) + 0xE)) < ((*(u8 *)((u8 *)(arg0) + 0xD)) - 1)) {
            func_8008B89C(arg0);
            func_80093F3C(arg0);
        }
        break;
    }
}
#else
INCLUDE_ASM("span_1000", func_8009345C);
#endif
#ifdef NON_MATCHING
#include "shared/bt_unit.h"

typedef struct SequenceContact {
    SequenceEffect sequence;
    s32 value10, motion;
    s32 tick;
    s16 cycles;
} SequenceContact;


void func_80093590(SequenceContact *contact, EffectContact *sender, void *unused, s32 *result) {
    SequenceEffect *effect = &contact->sequence;
    CombatUnit *unit;

    switch (sender->header.kind) {
    case 2:
    case 12:
    case 22:
    case 34:
    case 44:
        if (effect->step != effect->stepCount - ((effect->flags & 1) ? 2 : 1)) {
            if (effect->flags & 1) {
                if (!(effect->flags & 4)) {
                    effect->flags |= 2;
                }
            } else {
                effect->flags |= 4;
            }
            func_8008B89C(effect);
            *result = 0;
            return;
        }
        break;
    case 0:
        if (contact->cycles) {
            unit = sender->unit;
            unit->value3D0 -= D_80072008;
            if (contact->cycles & 1) {
                unit->value3D4 -= D_auto_80072010;
            } else {
                unit->value3D4 += D_auto_80072014;
            }
            if (--contact->cycles == 0) {
                func_80106CCC(contact->motion, 0x10);
            }
            *result = 0;
            return;
        }
        if (effect->step == 0) {
            func_8008B89C(effect);
            effect->flags |= 4;
        }
        if (contact->tick + 10 < (s32)D_801B4AA0) {
            *result = effect->step == 0 ? 5 : 4;
            contact->tick = D_801B4AA0;
            return;
        }
        break;
    }
    *result = 1;
}
#else
INCLUDE_ASM("span_1000", func_80093590);
#endif

void func_80093744(void *arg0, s32 unused1, s32 unused2, void *arg3) {
    void *temp_v0;

    if (!((*(u8 *)((u8 *)(arg0) + 0xC)) & 4)) {
        (*(s8 *)((u8 *)(arg3) + 0)) = 1;
        temp_v0 = (*(s32 *)((u8 *)(func_800821C0()) + 0x568)) + ((*(s16 *)((u8 *)(arg0) + 0x12)) * 0x58);
        (*(f32 *)((u8 *)(arg3) + 8)) = (f32) (*(f32 *)((u8 *)(temp_v0) + 0x4C));
        (*(f32 *)((u8 *)(arg3) + 4)) = (f32) (*(f32 *)((u8 *)(temp_v0) + 0x48));
    }
}
#ifdef NON_MATCHING
void func_800937BC(void *arg0, s32 unused1, void *arg2) {
    f32 temp_f12;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f4;
    f32 var_f0;
    f32 var_f0_2;
    s16 var_v0_2;
    s32 var_v0;
    s32 var_v1;
    u8 temp_v1;
    void *temp_v0;

    temp_v1 = (*(u8 *)((u8 *)(arg0) + 0xC));
    if (!(temp_v1 & 4)) {
        (*(u8 *)((u8 *)(arg0) + 0xC)) = (u8) (temp_v1 | 3);
        temp_v0 = (*(s32 *)((u8 *)(func_800821C0()) + 0x568)) + ((*(s16 *)((u8 *)(arg0) + 0x12)) * 0x58);
        temp_f4 = (*(f32 *)((u8 *)(arg2) + 4)) - (*(f32 *)((u8 *)(temp_v0) + 0x4C));
        var_v0 = 1;
        temp_f12 = (*(f32 *)((u8 *)(arg2) + 0)) - (*(f32 *)((u8 *)(temp_v0) + 0x48));
        if (temp_f4 == 0.0f) {
            var_v0 = 0;
        }
        var_v1 = 1;
        if (temp_f12 == 0.0f) {
            var_v1 = 0;
        }
        if ((var_v0 | var_v1) != 0) {
            (*(u8 *)((u8 *)(arg0) + 0xC)) = (u8) ((*(u8 *)((u8 *)(arg0) + 0xC)) | 8);
            if (-temp_f4 < 0.0f) {
                temp_f2 = (temp_f4 * temp_f4) + (temp_f12 * temp_f12);
                var_f0 = sqrtf(temp_f2);
                if (var_f0 != var_f0) {
                    var_f0 = sqrtf(temp_f2);
                }
                var_v0_2 = -func_800F3BE4(-temp_f12 / var_f0);
            } else {
                temp_f2_2 = (temp_f4 * temp_f4) + (temp_f12 * temp_f12);
                var_f0_2 = sqrtf(temp_f2_2);
                if (var_f0_2 != var_f0_2) {
                    var_f0_2 = sqrtf(temp_f2_2);
                }
                var_v0_2 = func_800F3BE4(-temp_f12 / var_f0_2);
            }
            (*(s16 *)((u8 *)(arg0) + 0x1E)) = var_v0_2;
        }
        func_8008B89C(arg0);
    }
}
#else
INCLUDE_ASM("span_1000", func_800937BC);
#endif
#ifdef NON_MATCHING
void func_8009390C(void *arg0, s32 unused1, void *arg2) {
    f32 temp_f12;
    f32 temp_f2;
    f32 temp_f2_2;
    f32 temp_f4;
    f32 var_f0;
    f32 var_f0_2;
    s16 var_v0_2;
    s32 var_v0;
    s32 var_v1;
    u8 temp_v1;
    void *temp_v0;

    temp_v1 = (*(u8 *)((u8 *)(arg0) + 0xC));
    if (!(temp_v1 & 4)) {
        (*(u8 *)((u8 *)(arg0) + 0xC)) = (u8) (temp_v1 | 3);
        temp_v0 = (*(s32 *)((u8 *)(func_800821C0()) + 0x568)) + ((*(s16 *)((u8 *)(arg0) + 0x12)) * 0x58);
        temp_f4 = (*(f32 *)((u8 *)(arg2) + 4)) - (*(f32 *)((u8 *)(temp_v0) + 0x4C));
        var_v0 = 1;
        temp_f12 = (*(f32 *)((u8 *)(arg2) + 0)) - (*(f32 *)((u8 *)(temp_v0) + 0x48));
        if (temp_f4 == 0.0f) {
            var_v0 = 0;
        }
        var_v1 = 1;
        if (temp_f12 == 0.0f) {
            var_v1 = 0;
        }
        if ((var_v0 | var_v1) != 0) {
            (*(u8 *)((u8 *)(arg0) + 0xC)) = (u8) ((*(u8 *)((u8 *)(arg0) + 0xC)) | 8);
            if (-temp_f4 < 0.0f) {
                temp_f2 = (temp_f4 * temp_f4) + (temp_f12 * temp_f12);
                var_f0 = sqrtf(temp_f2);
                if (var_f0 != var_f0) {
                    var_f0 = sqrtf(temp_f2);
                }
                var_v0_2 = -func_800F3BE4(-temp_f12 / var_f0);
            } else {
                temp_f2_2 = (temp_f4 * temp_f4) + (temp_f12 * temp_f12);
                var_f0_2 = sqrtf(temp_f2_2);
                if (var_f0_2 != var_f0_2) {
                    var_f0_2 = sqrtf(temp_f2_2);
                }
                var_v0_2 = func_800F3BE4(-temp_f12 / var_f0_2);
            }
            (*(s16 *)((u8 *)(arg0) + 0x1E)) = var_v0_2;
        }
        func_8008B89C(arg0);
    }
}
#else
INCLUDE_ASM("span_1000", func_8009390C);
#endif
#ifdef NON_MATCHING
void func_80093A5C(SequenceContact *contact, EffectContact *sender, u32 event, void *data, void *result) {
    switch (event) {
    case 0:
        func_80093590(contact, sender, data, result);
        break;
    case 2:
        func_80093744(contact, 0, 0, result);
        break;
    case 3:
        func_800937BC(contact, 0, data);
        break;
    case 7:
        func_8009390C(contact, 0, data);
        break;
    }
}
#else
INCLUDE_ASM("span_1000", func_80093A5C);
#endif
INCLUDE_DATA("span_1000", D_80093D2C);
