#include <ultra64.h>
#include "shared/bt_externs.h"

void viewMatrixBuildPacked(void *destination, f32 eyeX, f32 eyeY, f32 eyeZ, f32 atX, f32 atY, f32 atZ,
                   f32 upX, f32 upY, f32 upZ) {
    f32 view[4][4];

    matrixBuildLookAt(view, eyeX, eyeY, eyeZ, atX, atY, atZ, upX, upY, upZ);
    matrixPackFixed(view, destination);
}
