#include "include_asm.h"

#include "game/sys_80076000.h"
#include "shared/bt_span_1000_code_800824E4.h"
#include "shared/bt_span_1000_code_8008011C.h"

void func_800953AC(s32 x0, s32 z0, s32 x1, s32 z1, s32 arg4, s32 arg5, s32 key) {
    SceneView *zone;
    s32 cx;
    s32 cz;
    s32 v0;
    s32 v1;
    s32 v2;
    s32 v3;

    zone = &func_800821C0()->views[key];
    cx = zone->x;
    cz = zone->z;
    if (cx < x0) {
        if (cz < z0) {
            if (func_80094C58(x0, z0, x1, z0, key, &v0, &v1, &v2, &v3)) {
                func_800949D8(v0, v1, v2, v3, arg4, arg5, key);
            }
            if (func_80094C58(x0, z0, x0, z1, key, &v0, &v1, &v2, &v3)) {
                func_800949D8(v0, v1, v2, v3, arg4, arg5, key);
            }
        } else if (z1 < cz) {
            if (func_80094C58(x0, z0, x0, z1, key, &v0, &v1, &v2, &v3)) {
                func_800949D8(v0, v1, v2, v3, arg4, arg5, key);
            }
            if (func_80094C58(x0, z1, x1, z1, key, &v0, &v1, &v2, &v3)) {
                func_800949D8(v0, v1, v2, v3, arg4, arg5, key);
            }
        } else {
            if (func_80094C58(x0, z0, x0, z1, key, &v0, &v1, &v2, &v3)) {
                func_800949D8(v0, v1, v2, v3, arg4, arg5, key);
            }
        }
    } else if (x1 < cx) {
        if (cz < z0) {
            if (func_80094C58(x0, z0, x1, z0, key, &v0, &v1, &v2, &v3)) {
                func_800949D8(v0, v1, v2, v3, arg4, arg5, key);
            }
            if (func_80094C58(x1, z0, x1, z1, key, &v0, &v1, &v2, &v3)) {
                func_800949D8(v0, v1, v2, v3, arg4, arg5, key);
            }
        } else if (z1 < cz) {
            if (func_80094C58(x1, z0, x1, z1, key, &v0, &v1, &v2, &v3)) {
                func_800949D8(v0, v1, v2, v3, arg4, arg5, key);
            }
            if (func_80094C58(x1, z1, x0, z1, key, &v0, &v1, &v2, &v3)) {
                func_800949D8(v0, v1, v2, v3, arg4, arg5, key);
            }
        } else {
            if (func_80094C58(x1, z0, x1, z1, key, &v0, &v1, &v2, &v3)) {
                func_800949D8(v0, v1, v2, v3, arg4, arg5, key);
            }
        }
    } else if (cz < z0) {
        if (func_80094C58(x0, z0, x1, z0, key, &v0, &v1, &v2, &v3)) {
            func_800949D8(v0, v1, v2, v3, arg4, arg5, key);
        }
    } else if (z1 < cz) {
        if (func_80094C58(x0, z1, x1, z1, key, &v0, &v1, &v2, &v3)) {
            func_800949D8(v0, v1, v2, v3, arg4, arg5, key);
        }
    }
}

INCLUDE_ASM("span_1000", func_80095768);

#ifdef NON_MATCHING
s32 sceneCollectUniqueIds(s32 *ids, s32 view) {
    s32 count = 0;
    s32 group;
    s32 slot;
    s32 i;

    for (group = 0; group < 3; group++) {
        for (slot = 0; slot < 100; slot++) {
            s32 *entry = D_802D5BC0[view][group][slot];

            if (entry[0] == 0x8FFF) {
                continue;
            }
            for (i = 0; i < count; i++) {
                if (ids[i] == entry[1]) {
                    break;
                }
            }
            if (i == count) {
                ids[count++] = entry[1];
            }
        }
    }
    return count;
}
#else
INCLUDE_ASM("span_1000", sceneCollectUniqueIds);
#endif
#ifdef NON_MATCHING
s32 func_80095CDC(s32 x0, s32 y0, s32 x1, s32 y1, s32 group, s32 view) {
    s32 (*entries)[2] = D_802D5BC0[view][group - 1];
    s32 width = x1 - x0;
    s32 x;

    if (!width) {
        return y0 < entries[x0][0];
    }
    if (y0 < entries[x0][0] || y1 < entries[x1][0]) {
        return 1;
    }
    if (entries[x0][1] == entries[x1][1]) {
        return 0;
    }
    if (width < 10) {
        return (y0 + y1) / 2 < entries[x0 + width / 2][0];
    }
    for (x = x0 + 1; x < x1; x++) {
        if (y0 + (x - x0) * (y1 - y0) / width < entries[x][0]) {
            return 1;
        }
    }
    return 0;
}
#else
INCLUDE_ASM("span_1000", func_80095CDC);
#endif
