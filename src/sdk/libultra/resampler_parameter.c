#include "sdk/resampler.h"

s32 resamplerSetParameter(Resampler *state, s32 parameter, void *value) {
    u8 reserved[8];
    union {
        void *pointer;
        f32 ratio;
    } argument;

    switch (parameter) {
    case 1:
        state->input = value;
        break;
    case 4:
        state->first = 1;
        state->unity = state->stopped = 0;
        state->phase = 0.0f;
        if (state->input) {
            state->input->setParameter(state->input, 4, NULL);
        }
        break;
    case 9:
        state->stopped = 1;
        if (state->input) {
            state->input->setParameter(state->input, 9, NULL);
        }
        break;
    case 7:
        argument.pointer = value;
        state->ratio = argument.ratio;
        break;
    case 8:
        state->unity = 1;
        break;
    default:
        if (state->input) {
            state->input->setParameter(state->input, parameter, value);
        }
    }
    return 0;
}
