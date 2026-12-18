#include <ultra64.h>
#include "shared/audio_callbacks.h"
#pragma once
#include "shared/bt_camera.h"

void func_800A27D0();
void func_800A2A44();
void func_800A2C38();

typedef struct A A;
struct A {
    char pad[0xB0];
    float b0;
    char pad2[4];
    float b8;
};
struct Unknown800A42BC {
    int unk_000[4];
    int value;
};

s32 effectSpawnKind14Station();

struct Unknown800A4D1C {
    int unk_000[130];
    int countdown;
};

void cameraSetEyeOffsetBlended(AttachedCamera *camera, Vec3f *offset);

