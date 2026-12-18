#include <ultra64.h>

void entriesRelocate(void *arg0, s32 arg1) {
    s32 i;
    u8 *entry;

    i = 0;
    entry = arg0;
    if ((*(s16 *)((u8 *)(arg0) + 2)) > 0) {
        do {
            *(s32 *)(entry + 4) += arg1;
            i += 1;
            entry += 8;
        } while (i < (*(s16 *)((u8 *)(arg0) + 2)));
    }
}
