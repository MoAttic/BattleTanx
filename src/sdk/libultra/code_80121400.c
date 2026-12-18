#include "sdk/audio_filters.h"

s32 filterSetParameter(FilterState *filter, s32 parameter, void *value) {
    switch (parameter) {
    case 1:
        filter->input = value;
        break;
    case 6:
        filter->output = value;
    }
    return 0;
}
