#include "sdk/audio_filters.h"

s32 func_801210A4(FilterState *filter, s32 parameter, void *value) {
    if (parameter == 1) {
        filter->input = value;
    }
    return 0;
}
