#include "game/video_fade.h"

void videoSetFadeColor(u8 red, u8 green, u8 blue) {
    D_801257C4 = red;
    D_801257C5 = green;
    D_801257C6 = blue;
}

void videoGetFadeColor(u8 *red, u8 *green, u8 *blue) {
    *red = D_801257C4;
    *green = D_801257C5;
    *blue = D_801257C6;
}
