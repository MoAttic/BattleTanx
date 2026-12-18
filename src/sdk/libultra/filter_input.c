#include "sdk/audio_filters.h"

s32 filterSetInput(FilterState *filter, s32 parameter, void *value) {
    if (parameter == 1) {
        filter->input = value;
    }
    return 0;
}
