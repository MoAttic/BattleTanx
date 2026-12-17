#include <ultra64.h>
#include "sdk/libultra.h"
#include "sdk/voice_lists.h"

typedef struct VoiceLists {
    s32 reserved;
    struct ListNode free;
    struct ListNode active;
    struct ListNode *retired;
} VoiceLists;

void func_8011DC60(s32 base, struct ListNode *entry) {
    func_8011C150(entry);
    func_8011C180(entry, (struct ListNode *)(base + 0x14));
}

void func_8011DC98(void *driver) {
    VoiceLists *voices = driver;
    struct ListNode *entry;

    while ((entry = voices->retired) != NULL) {
        func_8011C150(entry);
        func_8011C180(entry, &voices->free);
    }
}

typedef struct UpdatePool {
    u8 reserved[0x2C];
    s32 *free;
} UpdatePool;

void func_8011DCF8(s32 *entry) {
    UpdatePool *pool = (UpdatePool *)D_80145E10;

    *entry = (s32)pool->free;
    pool->free = entry;
}

s32 *func_8011DD10(void) {
    UpdatePool *pool = (UpdatePool *)D_80145E10;
    s32 *result = NULL;
    s32 *entry = pool->free;

    if (entry) {
        result = entry;
        pool->free = (s32 *)*entry;
        *entry = 0;
    }
    return result;
}
