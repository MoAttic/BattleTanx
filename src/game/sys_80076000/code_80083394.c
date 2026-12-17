#ifdef NON_MATCHING
#include "ultra64.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "span_1000/code_800E9538.h"
#endif
#include <ultra64.h>
#include "game/mapped_calls.h"
#include "game/mapped_data.h"
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_8007A470.h"
#include "span_1000/code_8008011C.h"
#include "span_1000/code_800824E4.h"

#include "include_asm.h"

#include "shared/bt_span_1000_code_800824E4.h"
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_8007A470.h"


static inline void draw_scene_object(Scene *scene, SceneObject *object, s32 view)
{
    switch (object->kind) {
    case 0:
        func_800824E4(scene, object->model, 0, object->transform, 0,
            ((object->flags & 15) < 14) ? (object->flags & 15) : (object->flags & 15) - 16, view);
        break;
    case 28:
        func_800824E4(scene, object->model, 0, object->transform, 6,
            ((object->flags & 15) < 14) ? (object->flags & 15) : (object->flags & 15) - 16, view);
        break;
    case 29:
        func_800827AC(scene, object->model, 0, object->transform, 2, 6,
            ((object->flags & 15) < 14) ? (object->flags & 15) : (object->flags & 15) - 16, view);
        break;
    default:
        func_800824E4(scene, object->model, 0, object->transform, 2,
            ((object->flags & 15) < 14) ? (object->flags & 15) : (object->flags & 15) - 16, view);
        break;
    }
}

void func_80083394(Scene *scene)
{
    s32 positions[4][2];
    s32 state[4] = {0, 0, 0, 0};
    s32 modes[4];
    s32 limits[4][2];
    s32 ids[256];
    s32 views, count, sorted;
    SceneObject *objects;
    SceneBound *bounds;
    SceneBound *bound;
    SceneObject *object;
    s32 key, minimum, finished, group, view, index, found;
    f32 *rectangle;

    finished = 0;
    minimum = 1000000;
    if (D_801C9178 != D_80125858) {
        D_801C9178 = D_80125858;
        D_801C9174 = D_80125858 * D_80125858;
        func_800A5EB0(D_80125858);
    }
    view = 0;
    func_8009491C();
    views = func_8007AAA0();
    count = scene->boundCount;
    sorted = scene->sortedCount;
    bounds = scene->bounds;
    objects = scene->objects;
    for (view = 0; view < views; view++) {
        positions[view][0] = scene->views[view].x;
        positions[view][1] = scene->views[view].z;
        limits[view][0] = positions[view][0] - D_80125858 - 450;
        limits[view][1] = positions[view][0] + D_80125858 + 450;
        if (limits[view][0] < minimum) minimum = limits[view][0];
        modes[view] = scene->views[view].mode;
    }
    for (group = 0; group < sorted && bounds[group].key < minimum; group++) {}
    for (; group < sorted; group++) {
        bound = &bounds[group];
        key = bound->key;
        object = &objects[bound->object];
        for (view = 0; view < views; view++) {
            if (state[view] == 0 && key >= limits[view][0])
                state[view] = modes[view] != 0 ? 2 : 1;
            switch (state[view]) {
            case 1:
                if (limits[view][1] < key) {
                    state[view] = 3;
                    if (++finished == views) goto collected;
                    continue;
                }
                if (!(object->mode & 128)) continue;
                if (!((object->flags >> (view + 4)) & 1)) continue;
            func_80095768(bound->rectangle[0], bound->rectangle[1], bound->rectangle[2], bound->rectangle[3],
                object->mode & ~128, bound->object, view, D_80125858, D_801C9174);
                break;
            case 2:
                if (limits[view][1] < key) {
                    state[view] = 3;
                    if (++finished == views) goto collected;
                    continue;
                }
                if (!(object->mode & 128)) continue;
                if ((object->mode & ~128) < 2) continue;
                if (!((object->flags >> (view + 4)) & 1)) continue;
            func_80095768(bound->rectangle[0], bound->rectangle[1], bound->rectangle[2], bound->rectangle[3],
                object->mode & ~128, bound->object, view, D_80125858, D_801C9174);
                break;
            default:
                continue;
            }
        }
    }
collected:
    for (view = 0; view < views; view++) {
        found = sceneCollectUniqueIds(ids, view);
        for (index = 0; index < found; index++) {
            object = &objects[ids[index]];
            func_800824E4(scene, object->model, 0, object->transform, 2,
                ((object->flags & 15) < 14) ? (object->flags & 15) : (object->flags & 15) - 16, view);
        }
    }
    finished = 0;
    state[0] = 0;
    state[1] = 0;
    state[2] = 0;
    state[3] = 0;
    for (group = 0; group < sorted && bounds[group].key < minimum; group++) {}
    for (; group < sorted; group++) {
        bound = &bounds[group];
        key = bound->key;
        object = &objects[bound->object];
        rectangle = bound->rectangle;
        for (view = 0; view < views; view++) {
            if (state[view] == 0 && key >= limits[view][0])
                state[view] = modes[view] != 0 ? 2 : 1;
            switch (state[view]) {
            case 1:
                if (limits[view][1] < key) {
                    state[view] = 3;
                    if (++finished == views) goto unsorted;
                    continue;
                }
                if (object->mode & 128) continue;
                if (!((object->flags >> (view + 4)) & 1)) continue;
                if (func_800962B4(rectangle[0], rectangle[1], rectangle[2], rectangle[3],
                    object->mode & ~128, view, D_80125858, D_801C9174))
                    draw_scene_object(scene, object, view);
                break;
            case 2:
                if (limits[view][1] < key) {
                    state[view] = 3;
                    if (++finished == views) goto unsorted;
                    continue;
                }
                if ((object->mode & 128) && (object->mode & ~128) != 1) continue;
                if (!((object->flags >> (view + 4)) & 1)) continue;
                if (func_800962B4(rectangle[0], rectangle[1], rectangle[2], rectangle[3],
                    object->mode & ~128, view, D_80125858, D_801C9174))
                    draw_scene_object(scene, object, view);
                break;
            }
        }
    }
unsorted:
    finished = 0;
    state[0] = 0;
    state[1] = 0;
    state[2] = 0;
    state[3] = 0;
    for (group = sorted; group < count && bounds[group].key < minimum; group++) {}
    for (; group < count; group++) {
        bound = &bounds[group];
        object = &objects[bound->object];
        if (!object->flags) continue;
        key = bound->key;
        rectangle = bound->rectangle;
        for (view = 0; view < views; view++) {
            switch (state[view]) {
            case 0:
                if (key < limits[view][0]) continue;
                state[view] = 1;
            case 1:
                if (limits[view][1] < key) {
                    state[view] = 3;
                    if (++finished == views) return;
                    continue;
                }
                if (!((object->flags >> (view + 4)) & 1)) continue;
                if (func_800962B4(rectangle[0], rectangle[1], rectangle[2], rectangle[3],
                    object->mode & 127, view, D_80125858, D_801C9174))
                    draw_scene_object(scene, object, view);
                break;
            }
        }
    }
}

INCLUDE_DATA("span_1000", D_800714E8);
#include "shared/bt_span_1000_code_800824E4.h"
#include <ultra64.h>
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_8007A470.h"
#include "span_1000/code_8007EBA0.h"





static inline void submit_level_object(Scene *level, SceneObject *obj, s32 view)
{
    switch (obj->kind) {
    case 0:
        func_800824E4(level, obj->model, 0, obj->transform, 0, ((((obj)->flags & 0xF) < 14) ? ((obj)->flags & 0xF) : ((obj)->flags & 0xF) - 16), view);
        break;
    case 0x1C:
        func_800824E4(level, obj->model, 0, obj->transform, 6, ((((obj)->flags & 0xF) < 14) ? ((obj)->flags & 0xF) : ((obj)->flags & 0xF) - 16), view);
        break;
    case 0x1D:
        func_800827AC(level, obj->model, 0, obj->transform, 2, 6, ((((obj)->flags & 0xF) < 14) ? ((obj)->flags & 0xF) : ((obj)->flags & 0xF) - 16), view);
        break;
    default:
        func_800824E4(level, obj->model, 0, obj->transform, 2, ((((obj)->flags & 0xF) < 14) ? ((obj)->flags & 0xF) : ((obj)->flags & 0xF) - 16), view);
        break;
    }
}
void func_80083F04(Scene *level)
{
    s32 view[4][2];
    s32 modes[4];
    s32 slots[256];
    s32 objectCount;
    s32 groupCount;
    SceneObject *objects;
    SceneBound *groups;
    SceneBound *group;
    SceneObject *obj;
    s32 views;
    s32 i;
    s32 g;
    s32 k;
    s32 count;
    s32 flags;
    f32 *rect;
    s32 zoneFlags;
    func_8009491C();
    i = 0;
    views = func_8007AAA0();
    objectCount = level->boundCount;
    groupCount = level->sortedCount;
    groups = level->bounds;
    objects = level->objects;
    for (i = 0; i < views; i++) {
        view[i][0] = level->views[i].x;
        view[i][1] = level->views[i].z;
        modes[i] = level->views[i].mode;
    }
    for (g = 0; g < groupCount; g++) {
        group = &groups[g];
        obj = &objects[group->object];
        for (i = 0; i < views; i++) {
            if (modes[i] == 0) {
                zoneFlags = obj->mode;
                if ((zoneFlags & 0x80) && ((obj->flags >> (i + 4)) & 1)) {
                    func_800953AC(group->rectangle[0], group->rectangle[1], group->rectangle[2], group->rectangle[3], zoneFlags & ~0x80,
                                                  group->object, i);
                }
            } else {
                zoneFlags = obj->mode;
                if (!(zoneFlags & 0x80)) {
                    continue;
                }
                zoneFlags &= ~0x80;
                if (zoneFlags >= 2 && ((obj->flags >> (i + 4)) & 1)) {
                    func_800953AC(group->rectangle[0], group->rectangle[1], group->rectangle[2], group->rectangle[3], zoneFlags, group->object,
                                                  i);
                }
            }
        }
    }
    for (i = 0; i < views; i++) {
        count = sceneCollectUniqueIds(slots, i);
        for (k = 0; k < count; k++) {
            obj = &objects[slots[k]];
            func_800824E4(level, obj->model, 0, obj->transform, 2, ((((obj)->flags & 0xF) < 14) ? ((obj)->flags & 0xF) : ((obj)->flags & 0xF) - 16), i);
        }
    }
    for (g = 0; g < groupCount; g++) {
        group = &groups[g];
        obj = &objects[group->object];
        rect = group->rectangle;
        for (i = 0; i < views; i++) {
            if (modes[i] == 0) {
                flags = obj->mode;
                if (!(flags & 0x80) && ((obj->flags >> (i + 4)) & 1)) {
                    if (func_80095F30(rect[0], rect[1], rect[2], rect[3], flags & ~0x80, i)) {
                        submit_level_object(level, obj, i);
                    }
                }
            } else {
                flags = obj->mode;
                if ((!(flags & 0x80) || (flags & ~0x80) == 1) && ((obj->flags >> (i + 4)) & 1)) {
                    if (func_80095F30(rect[0], rect[1], rect[2], rect[3], flags & ~0x80, i)) {
                        submit_level_object(level, obj, i);
                    }
                }
            }
        }
    }
    for (g = groupCount; g < objectCount; g++) {
        group = &groups[g];
        obj = &objects[group->object];
        if (obj->flags == 0) {
            continue;
        }
        rect = group->rectangle;
        for (i = 0; i < views; i++) {
            if (!((obj->flags >> (i + 4)) & 1)) {
                continue;
            }
            if (func_80095F30(rect[0], rect[1], rect[2], rect[3], obj->mode & 0x7F, i)) {
                submit_level_object(level, obj, i);
            }
        }
    }
}

#ifdef NON_MATCHING
typedef struct Record8008463CA {
    u8 reserved00[0x20];
    f32 value20;
    f32 value24;
} Record8008463CA;

typedef struct Record8008463CB {
    f32 value00;
    f32 value04;
} Record8008463CB;

void func_8008463C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, void *arg5, s32 arg6) {
    f32 temp_f0;
    f32 temp_f2;
    s32 temp_v0;
    s32 var_a0;
    s32 var_s0;
    s32 var_s1;
    s32 var_v0;
    Record8008463CA *temp_a2;
    void *var_v1;

    temp_v0 = func_8007AAA0();
    var_s0 = 0;
    if (temp_v0 > 0) {
        var_s1 = 0x584;
        do {
            var_a0 = 0;
            temp_a2 = arg0 + var_s1;
            var_v1 = arg5;
loop_3:
            temp_f2 = temp_a2->value24 - ((Record8008463CB *)var_v1)->value04;
            temp_f0 = temp_a2->value20 - ((Record8008463CB *)var_v1)->value00;
            var_v0 = 0;
            if (((temp_f2 * temp_f2) + (temp_f0 * temp_f0)) < (f32) D_801C9174) {
                var_v0 = 1;
            }
            var_a0 += 1;
            if (var_v0 != 0) {
                if (func_800942A8(arg5, arg6, temp_a2) == 0) {
                    func_800824E4(arg0, arg1, arg2, 0, arg3, arg4, var_s0);
                    var_s0 += 1;
                } else {
                    goto block_9;
                }
            } else {
                var_v1 += 8;
                if (var_a0 >= 4) {
block_9:
                    var_s0 += 1;
                } else {
                    goto loop_3;
                }
            }
            var_s1 += 0x2C;
        } while (var_s0 < temp_v0);
    }
}
#else
INCLUDE_ASM("span_1000", func_8008463C);
#endif

#include "game/sys_80076000.h"
static inline s32 within_radius(f32 px, f32 py, f32 x, f32 y) {
    f32 dy = y - py;
    f32 dx = x - px;
    s32 inside = 0;
    if (dy * dy + dx * dx < (f32)D_801C9174) inside = 1;
    return inside;
}
s32 func_80084778(Scene *scene, f32 (*quad)[2])
{
    s32 i = 0;
    u8 mask = 0;
    s32 count = func_8007AAA0();
    s32 j;
    SceneView *view;
    while (i < count) {
        j = 0;
        view = &scene->views[i];
        for (; j < 4; j++) {
            if (within_radius(quad[j][0], quad[j][1], view->z, view->x)) {
                if (func_800942A8(quad, 4, view) == 0) mask |= 1 << i;
                break;
            }
        }
        i++;
    }
    return mask;
}

#include "shared/bt_records.h"
#include "shared/bt_externs.h"

u8 func_8008488C(Unknown8008488C_1 *table, f32 x, f32 y, f32 radius) {
    u8 mask = 0;
    s32 count = func_8007AAA0();
    s32 i;
    s32 j;

    for (i = 0; i < count; i++) {
        Unknown8008488C *point;

        j = 0;
        point = &table->value584[i];
        for (; j < 4; j++) {
            f32 dx = point->value24 - x;
            f32 dy = point->value20 - y;
            s32 inRange = 0;

            if (dx * dx + dy * dy < D_801C9174) {
                inRange = 1;
            }
            if (inRange) {
                if (func_800941E0(x, y, radius, point) == 0) {
                    mask |= 1 << i;
                }
                break;
            }
        }
    }
    return mask;
}
#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_8007A470.h"
void func_800849B0(Scene *level, s32 arg1, void *arg2, s32 arg3, s32 arg4, u8 mask) {
    s32 i = 0;
    s32 count = func_8007AAA0();
    for (; i < count; i++) {
        if ((mask >> i) & 1) {
            func_800824E4(level, arg1, arg2, 0, arg3, arg4, i);
        }
    }
}

#ifdef NON_MATCHING
typedef struct Record80084A74A {
    f32 value00;
    f32 value04;
} Record80084A74A;

typedef struct Record80084A74B {
    u8 reserved00[0x20];
    f32 value20;
    f32 value24;
} Record80084A74B;

void func_80084A74(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, void *arg5) {
    Record80084A74A *arg5Record = arg5;
    f32 temp_f0;
    f32 temp_f12;
    f32 temp_f14;
    f32 temp_f2;
    s32 temp_v0;
    s32 var_s0;
    s32 var_s1;
    s32 var_v0;
    Record80084A74B *temp_a2;

    temp_v0 = func_8007AAA0();
    var_s0 = 0;
    if (temp_v0 > 0) {
        var_s1 = 0x584;
        do {
            temp_f12 = arg5Record->value04;
            temp_a2 = arg0 + var_s1;
            temp_f0 = temp_a2->value24 - temp_f12;
            temp_f14 = arg5Record->value00;
            temp_f2 = temp_a2->value20 - temp_f14;
            var_v0 = 0;
            if (((temp_f0 * temp_f0) + (temp_f2 * temp_f2)) < (f32) D_801C9174) {
                var_v0 = 1;
            }
            if ((var_v0 != 0) && (func_800940AC(temp_f12, temp_f14, temp_a2) == 0)) {
                func_800824E4(arg0, arg1, arg2, 0, arg3, arg4, var_s0);
            }
            var_s0 += 1;
            var_s1 += 0x2C;
        } while (var_s0 < temp_v0);
    }
}
#else
INCLUDE_ASM("span_1000", func_80084A74);
#endif

#ifdef NON_MATCHING
typedef struct Record80084B90A {
    f32 value00;
    f32 value04;
} Record80084B90A;

typedef struct Record80084B90B {
    u8 reserved00[0x20];
    f32 value20;
    f32 value24;
} Record80084B90B;

void func_80084B90(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, void *arg5, u8 arg6) {
    Record80084B90A *arg5Record = arg5;
    f32 temp_f0;
    f32 temp_f12;
    f32 temp_f14;
    f32 temp_f2;
    s32 temp_v0;
    s32 var_s0;
    s32 var_s1;
    s32 var_v0;
    Record80084B90B *temp_a2;

    temp_v0 = func_8007AAA0();
    var_s0 = 0;
    if (temp_v0 > 0) {
        var_s1 = 0x584;
        do {
            if (arg6 & 0xFF) {
                temp_a2 = arg0 + var_s1;
                if ((1 << var_s0) != 0) {
                    temp_f12 = arg5Record->value04;
                    temp_f0 = temp_a2->value24 - temp_f12;
                    temp_f14 = arg5Record->value00;
                    temp_f2 = temp_a2->value20 - temp_f14;
                    var_v0 = 0;
                    if (((temp_f0 * temp_f0) + (temp_f2 * temp_f2)) < (f32) D_801C9174) {
                        var_v0 = 1;
                    }
                    if ((var_v0 != 0) && (func_800940AC(temp_f12, temp_f14, temp_a2) == 0)) {
                        func_800824E4(arg0, arg1, arg2, 0, arg3, arg4, var_s0);
                    }
                }
            }
            var_s0 += 1;
            var_s1 += 0x2C;
        } while (var_s0 < temp_v0);
    }
}
#else
INCLUDE_ASM("span_1000", func_80084B90);
#endif

#include "game/sys_80076000.h"
static inline s32 level_point_in_radius(f32 y, f32 x, SceneView *view) {
    f32 dy = view->x - y;
    f32 dx = view->z - x;
    if (dy * dy + dx * dx < (f32)D_801C9174) return 1;
    return 0;
}
void func_80084CC4(Scene *scene, s32 model, void *matrix, void *anchor, s32 layer, s32 phase, f32 *pos, f32 radius)
{
    f32 y;
    s32 count = func_8007AAA0();
    s32 i;
    SceneView *view;
    for (i = 0; i < count; i++) {
        y = pos[1];
        view = &scene->views[i];
        if (level_point_in_radius(y, pos[0], view) && func_800941E0(pos[1], pos[0], radius, view) == 0) {
            func_800824E4(scene, model, matrix, anchor, layer, phase, i);
        }
    }
}

#ifdef NON_MATCHING
typedef struct Record80084DF4A {
    f32 value00;
    f32 value04;
} Record80084DF4A;

typedef struct Record80084DF4B {
    u8 reserved00[0x20];
    f32 value20;
    f32 value24;
} Record80084DF4B;

void func_80084DF4(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, void *arg8, f32 arg9) {
    Record80084DF4A *arg8Record = arg8;
    s32 sp2C;
    f32 temp_f0;
    f32 temp_f12;
    f32 temp_f14;
    f32 temp_f2;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_s0;
    s32 var_s1;
    s32 var_s2;
    s32 var_v0;
    Record80084DF4B *temp_a3;

    var_s2 = 0;
    sp2C = arg1;
    temp_v0 = func_8007AAA0();
    var_s0 = 0;
    if (temp_v0 > 0) {
        var_s1 = 0x584;
        do {
            temp_f12 = arg8Record->value04;
            temp_a3 = arg0 + var_s1;
            temp_f0 = temp_a3->value24 - temp_f12;
            temp_f14 = arg8Record->value00;
            temp_f2 = temp_a3->value20 - temp_f14;
            var_v0 = 0;
            if (((temp_f0 * temp_f0) + (temp_f2 * temp_f2)) < (f32) D_801C9174) {
                var_v0 = 1;
            }
            if ((var_v0 != 0) && (func_800941E0(temp_f12, temp_f14, arg9, temp_a3) == 0)) {
                var_s2 |= 1 << var_s0;
            }
            var_s0 += 1;
            var_s1 += 0x2C;
        } while (var_s0 < temp_v0);
    }
    temp_v0_2 = var_s2 & 0xFF;
    if (temp_v0_2 != 0) {
        func_80082D60(arg0, sp2C, arg2, arg3, arg4, arg5, arg6, arg7, temp_v0_2);
    }
}
#else
INCLUDE_ASM("span_1000", func_80084DF4);
#endif

#include "game/sys_80076000.h"

void func_80084F4C(void *table, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6,
                              s32 a7) {
    func_80082D60(table, a1, a2, a3, a4, a5, a6, a7, 0xF);
}

#ifdef NON_MATCHING
void func_80084F90(void *arg0, s32 arg1, void *arg2, s32 arg3, f32 arg4, f32 arg5, u16 arg6, Gfx *arg7, s32 arg8, f32 arg9) {
    u16 sp2E;
    Gfx *temp_s4;
    SceneView *temp_a3;
    f32 temp_f0;
    f32 temp_f12;
    f32 temp_f14;
    f32 temp_f2;
    s32 temp_a0;
    s32 temp_v0;
    s32 var_s0;
    s32 var_s0_2;
    s32 var_s0_3;
    s32 var_s1;
    s32 var_s1_2;
    s32 var_s1_3;
    s32 var_s2;
    s32 var_v0;
    s32 var_v0_2;
    s32 var_v0_3;
    void *temp_a2;
    void *temp_s2;

    var_s2 = 0;
    sp2E = arg6;
    temp_v0 = func_8007AAA0();
    var_s0 = 0;
    if (temp_v0 > 0) {
        var_s1 = 0x584;
        do {
            temp_f12 = (*(f32 *)((u8 *)(arg2) + 0));
            temp_a3 = arg0 + var_s1;
            temp_f0 = temp_a3->x - temp_f12;
            temp_f14 = (*(f32 *)((u8 *)(arg2) + 8));
            temp_f2 = temp_a3->z - temp_f14;
            var_v0 = 0;
            if (((temp_f0 * temp_f0) + (temp_f2 * temp_f2)) < (f32) D_801C9174) {
                var_v0 = 1;
            }
            if ((var_v0 != 0) && (func_800941E0(temp_f12, temp_f14, arg9, temp_a3) == 0)) {
                var_s2 |= 1 << var_s0;
            }
            var_s0 += 1;
            var_s1 += 0x2C;
        } while (var_s0 < temp_v0);
    }
    temp_a0 = var_s2 & 0xFF;
    if ((temp_a0 != 0) && (arg1 != -1)) {
        temp_s2 = (*(s32 *)((u8 *)(arg0) + 0x574)) + ((*(u16 *)((u8 *)(((*(s32 *)((u8 *)(arg0) + 0x570)) + (arg1 * 0xC))) + 2)) * 4);
        if (arg8 > 0) {
            var_s1_2 = 0;
            if ((s32) (*(u8 *)((u8 *)(temp_s2) + 0)) > 0) {
loop_13:
                var_s0_2 = 0;
                temp_s4 = func_8008067C(arg7, arg8, (*(s32 *)((u8 *)(arg0) + 0x580)) + ((*(s32 *)((u8 *)(((*(s32 *)((u8 *)(arg0) + 0x578)) + (((*(u16 *)((u8 *)(temp_s2) + 2)) + var_s1_2) * 0xC))) + 4)) * 8));
                var_v0_2 = temp_a0 >> 0;
                do {
                    if (var_v0_2 & 1) {
                        func_80080910((*(s32 *)((u8 *)(arg0) + 0x57C)) + (*(s32 *)((*(s32 *)((u8 *)(arg0) + 0x578)) + (((*(u16 *)((u8 *)(temp_s2) + 2)) + var_s1_2) * 0xC)) * 8), temp_s4, arg2, arg4, arg5, (s32) sp2E, var_s0_2, arg3);
                    }
                    var_s0_2 += 1;
                    var_v0_2 = temp_a0 >> var_s0_2;
                } while (var_s0_2 < 4);
                var_s1_2 += 1;
                if (var_s1_2 < (s32) (*(u8 *)((u8 *)(temp_s2) + 0))) {
                    goto loop_13;
                }
            }
        } else {
            var_s0_3 = 0;
            var_v0_3 = temp_a0 >> 0;
            do {
                if (var_v0_3 & 1) {
                    var_s1_3 = 0;
                    if ((s32) (*(u8 *)((u8 *)(temp_s2) + 0)) > 0) {
                        do {
                            temp_a2 = (*(s32 *)((u8 *)(arg0) + 0x578)) + (((*(u16 *)((u8 *)(temp_s2) + 2)) + var_s1_3) * 0xC);
                            func_80080910((*(s32 *)((u8 *)(arg0) + 0x57C)) + ((*(s32 *)((u8 *)(temp_a2) + 0)) * 8), (*(s32 *)((u8 *)(arg0) + 0x580)) + ((*(s32 *)((u8 *)(temp_a2) + 4)) * 8), arg2, arg4, arg5, (s32) sp2E, var_s0_3, arg3);
                            var_s1_3 += 1;
                        } while (var_s1_3 < (s32) (*(u8 *)((u8 *)(temp_s2) + 0)));
                    }
                }
                var_s0_3 += 1;
                var_v0_3 = temp_a0 >> var_s0_3;
            } while (var_s0_3 < 4);
        }
    }
}
#else
INCLUDE_ASM("span_1000", func_80084F90);
#endif
#include "shared/bt_gfx.h"
#include "game/sys_80076000.h"
void func_80085290(Gfx *list, s32 count, s32 offset) {
    s32 i;
    for (i = 0; i < count; i++) {
        if (list[i].words.w0 == 0xB8000000) {
            break;
        }
        if ((*(u8 *)&list[i]) == 0x04) {
            list[i].words.w1 += offset;
        }
    }
}

void func_800852E0(Gfx *commands, s32 count, s32 offset) {
    s32 i;
    for (i = 0; i < count; i++) {
        if (commands[i].words.w0 == 0xB8000000) {
            break;
        }
        if ((*(u8 *)&commands[i]) == 0xFD) {
            commands[i].words.w1 += offset;
        }
    }
}

#include "shared/bt_span_1000_code_800824E4.h"
/* Original packets use the classic F3DEX command encoding. */
#undef F3DEX_GBI_2

#include "span_1000/code_800824E4.h"


                          /* unable to generate initializer: unknown type */







/* unable to generate initializer: unknown type */

/* Rewrites matching display-list entries using the paired lookup tables. */
void func_80085330(void *list, s32 count) {
    const Gfx *pattern;
    const Gfx *replacement;
    s32 end;
    s32 index;
    Gfx *command = list;
    Gfx *entry;

    if (count > 0) {
        u32 endCommand = (u32)G_ENDDL << 24;
        const Gfx *patterns = D_80125860;
        const Gfx *replacements = D_801258D8;

        end = (count << 3) + (u32)command;
nextCommand:
        if (command->words.w0 != endCommand) {
            index = 0;
            entry = command;
            replacement = replacements;
            pattern = patterns;
            do {
                if (pattern->words.w0 == entry->words.w0 && pattern->words.w1 == entry->words.w1) {
                    u32 first = replacement->words.w0;
                    u32 second = replacement->words.w1;

                    entry->words.w0 = first;
                    entry->words.w1 = second;
                }
                replacement++;
                index++;
                pattern++;
            } while (index < 15);
            command++;
            if ((s32)command < end) {
                goto nextCommand;
            }
        }
    }
}

#ifdef NON_MATCHING
typedef struct Record800853C8A {
    s32 value00;
    s32 value04;
} Record800853C8A;

void func_800853C8(void *arg0, s32 arg1) {
    s32 *var_a1;
    s32 *var_a2;
    s32 temp_t1;
    s32 var_t0;
    void *var_a0;

    var_a0 = arg0;
    if (arg1 > 0) {
        temp_t1 = (arg1 * 8) + var_a0;
loop_2:
        if (((Record800853C8A *)var_a0)->value00 != 0xB8000000) {
            var_t0 = 0;
            var_a2 = &D_80125860;
            var_a1 = &D_801258D8;
            do {
                if ((((Record800853C8A *)var_a1)->value00 == ((Record800853C8A *)var_a0)->value00) && (((Record800853C8A *)var_a1)->value04 == ((Record800853C8A *)var_a0)->value04)) {
                    ((Record800853C8A *)var_a0)->value00 = (s32) ((Record800853C8A *)var_a2)->value00;
                    ((Record800853C8A *)var_a0)->value04 = (s32) ((Record800853C8A *)var_a2)->value04;
                }
                var_a2 += 2;
                var_t0 += 1;
                var_a1 += 2;
            } while (var_t0 < 0xF);
            var_a0 += 8;
            if ((s32) var_a0 < temp_t1) {
                goto loop_2;
            }
        }
    }
}
#else
INCLUDE_ASM("span_1000", func_800853C8);
#endif

#include "shared/bt_span_1000_code_800824E4.h"

/* func_80085460 -- does nothing.
 *
 * Two words: the return and an empty delay slot. The cartridge keeps the entry point, so
 * something calls it; what it was meant to do, if anything, is not in the image.
 */

void func_80085460(void) {
}

/* func_80085468 -- does nothing.
 *
 * Two words: the return and an empty delay slot. The cartridge keeps the entry point, so
 * something calls it; what it was meant to do, if anything, is not in the image.
 */

void func_80085468(void) {
}

#ifdef NON_MATCHING
s32 func_800F3BE4(f32);
s32 func_80106D08(s32, s32, s32, s32, s32, s32 *);
s32 matrixUnpackFixed(f32 (*)[4], void *, s32 *, f32 *);
#include "game/scene_resources.h"

void func_80085470(void *arg0, void *arg1, s32 arg2) {
    f32 corners[12];
    f32 matrix[4][4];
    Vec3f sp48[4];
    s32 sp78[8];
    s32 *var_a2;
    s32 *var_s1;
    Vec3f *var_s0;
    f32 *var_a3;
    f32 *var_s2;
    f32 temp_f0;
    f32 temp_f20;
    f32 temp_f22;
    f32 var_f0;
    f32 var_f0_2;
    f32 var_f2;
    f32 var_f2_2;
    s32 var_s3;
    s32 var_v0;
    void *temp_v1;

    var_a3 = &corners[0];
    var_a2 = &D_800714E8;
    do {
        (*(f32 *)((u8 *)(var_a3) + 0)) = (*(f32 *)((u8 *)(var_a2) + 0));
        (*(s32 *)((u8 *)(var_a3) + 4)) = (s32) (*(s32 *)((u8 *)(var_a2) + 4));
        (*(s32 *)((u8 *)(var_a3) + 8)) = (s32) (*(s32 *)((u8 *)(var_a2) + 8));
        (*(s32 *)((u8 *)(var_a3) + 0xC)) = (s32) (*(s32 *)((u8 *)(var_a2) + 0xC));
        var_a2 += 4;
        var_a3 += 4;
    } while (var_a2 != (&D_800714E8 + 12));
    temp_v1 = (*(s32 *)((u8 *)(arg0) + 0x570)) + ((*(u16 *)((u8 *)(arg1) + 0x54)) * 0xC);
    corners[0] = (f32) (*(s16 *)((u8 *)(temp_v1) + 4));
    corners[2] = (f32) (*(s16 *)((u8 *)(temp_v1) + 6));
    corners[3] = (f32) (*(s16 *)((u8 *)(temp_v1) + 8));
    corners[5] = (f32) (*(s16 *)((u8 *)(temp_v1) + 6));
    corners[6] = (f32) (*(s16 *)((u8 *)(temp_v1) + 8));
    var_s3 = 0;
    corners[8] = (f32) (*(s16 *)((u8 *)(temp_v1) + 0xA));
    var_s1 = sp78;
    var_s0 = sp48;
    corners[9] = (f32) (*(s16 *)((u8 *)(temp_v1) + 4));
    var_s2 = &corners[0];
    corners[11] = (f32) (*(s16 *)((u8 *)(temp_v1) + 0xA));
    matrixUnpackFixed((f32 (*)[4]) matrix, arg1 + 8, var_a2, var_a3);
    do {
        func_800A7D10((f32 (*)[4]) matrix, (Vec3f *) var_s2, var_s0);
        var_s2 += 3;
        var_s3 += 1;
        (*(f32 *)((u8 *)(var_s1) + 4)) = (f32) var_s0->x;
        temp_f0 = var_s0->z;
        var_s0++;
        (*(f32 *)((u8 *)(var_s1) + 0)) = temp_f0;
        var_s1 += 2;
    } while (var_s3 < 4);
    if (sqrtf((corners[3] * corners[3]) + (corners[5] * corners[5])) < sqrtf((corners[0] * corners[0]) + (corners[2] * corners[2]))) {
        var_f0 = corners[2];
        var_f2 = corners[0] * corners[0];
    } else {
        var_f2 = corners[3] * corners[3];
        var_f0 = corners[5];
    }
    temp_f22 = sqrtf(var_f2 + (var_f0 * var_f0));
    if (sqrtf((corners[9] * corners[9]) + (corners[11] * corners[11])) < sqrtf((corners[6] * corners[6]) + (corners[8] * corners[8]))) {
        if (sqrtf((corners[6] * corners[6]) + (corners[8] * corners[8])) < temp_f22) {
            goto block_11;
        }
        goto block_14;
    }
    if (sqrtf((corners[9] * corners[9]) + (corners[11] * corners[11])) < temp_f22) {
block_11:
        if (sqrtf((corners[3] * corners[3]) + (corners[5] * corners[5])) < sqrtf((corners[0] * corners[0]) + (corners[2] * corners[2]))) {
            var_f0_2 = corners[2];
            var_f2_2 = corners[0] * corners[0];
        } else {
            var_f0_2 = corners[5];
            var_f2_2 = corners[3] * corners[3];
        }
    } else {
block_14:
        if (sqrtf((corners[9] * corners[9]) + (corners[11] * corners[11])) < sqrtf((corners[6] * corners[6]) + (corners[8] * corners[8]))) {
            var_f0_2 = corners[8];
            var_f2_2 = corners[6] * corners[6];
        } else {
            var_f2_2 = corners[9] * corners[9];
            var_f0_2 = corners[11];
        }
    }
    temp_f20 = sqrtf(var_f2_2 + (var_f0_2 * var_f0_2));
    if (matrix[2][0] < 0.0f) {
        var_v0 = -func_800F3BE4(matrix[2][2]);
    } else {
        var_v0 = func_800F3BE4(matrix[2][2]);
    }
    func_80106D08(arg2, (s32) matrix[3][0], (s32) matrix[3][2], (s32) temp_f20, var_v0 & 0xFFFF, sp78);
}
#else
INCLUDE_ASM("span_1000", func_80085470);
#endif
#ifdef NON_MATCHING
void func_80085978(s32 session, s32 model, Unknown8008FC9C *xf, void *position, s32 frame)
{
    s32 count = func_8007AAA0();
    s32 view;
    f32 *point = position;
    u8 *camera = (u8 *)session + 0x584;
    s32 *offsets = (s32 *)model;
    Gfx **lists = (Gfx **)(session + 0x57C);

    for (view = 0; view < count; view++, camera += 0x2C) {
        f32 dx = *(f32 *)(camera + 0x24) - point[0];
        f32 dz = *(f32 *)(camera + 0x20) - point[2];
        Gfx *commands = NULL;
        u16 animation;

        if (!(dx * dx + dz * dz < (f32)D_801C9174) ||
            func_800940AC(point[0], point[2], camera)) {
            continue;
        }
        animation = *(u16 *)(model + 8);
        if (animation) {
            u32 index = frame;
            if (frame < 0) {
                u32 tick = frame == -1 ? D_801B4AA0 : D_801B4AA0 >> 1;
                index = tick % (animation >> 11);
            }
            commands = lists[0] + offsets[0] + (animation & 0x7FF) + index;
        }
        func_80080728(lists[0] + offsets[0], lists[1] + offsets[1], xf, NULL, commands, view, 3);
    }
}
#else
INCLUDE_ASM("span_1000", func_80085978);
#endif

#ifdef NON_MATCHING
typedef struct Record80085B4CA {
    u8 reserved00[0x5A4];
    f32 value5A4;
    f32 value5A8;
} Record80085B4CA;

s32 func_80085B4C(s32 soundId, f32 x, f32 z) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f2;
    f32 var_f20;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_a0;
    void *var_v1;

    temp_v0_2 = func_8007AAA0();
    var_f20 = 0.0f;
    var_a0 = 0;
    if (temp_v0_2 > 0) {
        var_v1 = D_801C9170;
        do {
            temp_f0 = x - ((Record80085B4CA *)var_v1)->value5A8;
            temp_f2 = z - ((Record80085B4CA *)var_v1)->value5A4;
            temp_f0_2 = (f32) (D_80071520 / (((f64) ((temp_f0 * temp_f0) + (temp_f2 * temp_f2)) * D_80071518) + D_80071520));
            if (var_f20 < temp_f0_2) {
                var_f20 = temp_f0_2;
            }
            var_a0 += 1;
            var_v1 += 0x2C;
        } while (var_a0 < temp_v0_2);
    }
    if (!(0.2 < (f64) var_f20)) {
        return -1;
    }
    temp_v0 = func_800796F0(soundId, 0);
    func_800799D0(temp_v0, (s16) (s32) (var_f20 * 28672.0f));
    return temp_v0;
}
#else
INCLUDE_ASM("span_1000", func_80085B4C);
#endif

#ifdef NON_MATCHING
typedef struct Record80085C68A {
    u8 reserved00[0x5A4];
    f32 value5A4;
    f32 value5A8;
} Record80085C68A;

void func_80085C68(s32 arg0, f32 arg1, f32 arg2, f32 arg3) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f2;
    f32 var_f20;
    s32 temp_v0;
    s32 var_a0;
    void *var_v1;

    temp_v0 = func_8007AAA0();
    var_f20 = 0.0f;
    var_a0 = 0;
    if (temp_v0 > 0) {
        var_v1 = D_801C9170;
        do {
            temp_f0 = arg1 - ((Record80085C68A *)var_v1)->value5A8;
            temp_f2 = arg2 - ((Record80085C68A *)var_v1)->value5A4;
            temp_f0_2 = (f32) (1.0 / (((f64) ((temp_f0 * temp_f0) + (temp_f2 * temp_f2)) * D_80071538) + 1.0));
            if (var_f20 < temp_f0_2) {
                var_f20 = temp_f0_2;
            }
            var_a0 += 1;
            var_v1 += 0x2C;
        } while (var_a0 < temp_v0);
    }
    if (0.2 < (f64) var_f20) {
        func_800799D0(func_800796F0(arg0, 0), (s16) (s32) (arg3 * var_f20 * 28672.0f));
    }
}
#else
INCLUDE_ASM("span_1000", func_80085C68);
#endif

typedef struct Record80085D84A {
    f32 value00;
    f32 value04;
    f32 value08;
    f32 value0C;
} Record80085D84A;

s32 func_80085D84(f32 arg0, f32 arg1) {
    s32 var_v0;

    var_v0 = 0;
    if ((((Record80085D84A *)D_801C9170)->value00 < arg0) && (arg0 < ((Record80085D84A *)D_801C9170)->value08) && (((Record80085D84A *)D_801C9170)->value04 < arg1) && (arg1 < ((Record80085D84A *)D_801C9170)->value0C)) {
        var_v0 = 1;
    }
    return var_v0;
}

#ifdef NON_MATCHING
void func_80085DE4(s32 arg0) {
    if (arg0 != -1) {
        *(s32 *)((*(s32 *)((u8 *)(D_801C9170) + 0x570)) + (arg0 * 0xC)) = 1;
    }
}
#else
INCLUDE_ASM("span_1000", func_80085DE4);
#endif
#ifdef NON_MATCHING
void func_80085E18(void) {
    s32 i;

    for (i = 0; i < 36; i++) {
        if (i < 4 || (i >= 6 && i < 10) || i == 14 ||
            (i >= 16 && i < 24) || i >= 28) {
            func_80085DE4(D_auto_802D5A46[i]);
        }
    }
}
#else
INCLUDE_ASM("span_1000", func_80085E18);
#endif
#include "game/sys_80076000.h"
void func_800862B4(void)
{
    s32 value = D_80125858;
    if (value >= 1801) {
        D_80125858 = value - 100;
        D_801C9174 = (value - 100) * (value - 100);
    }
}

void func_800862E8(void) {
    if (D_80125858 < func_80086AE8()) {
        D_80125858 += 50;
        D_801C9174 = D_80125858 * D_80125858;
    }
}
