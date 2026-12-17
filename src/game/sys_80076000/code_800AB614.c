#include "include_asm.h"

#include "game/sys_80076000.h"
void *func_800AB614(u32 table, u16 index) { return 0; }

TextureInfo *func_800AB61C(s32 table) { return D_8013227C[table].info; }

#ifdef NON_MATCHING
typedef struct TextureLink {
    struct TextureLink *prev;
    struct TextureLink *next;
} TextureLink;

void func_800AB634(TextureLink *link, TextureLink *item) {
    TextureLink *next = link->next;
    item->next = next;
    if (next) {
        next->prev = item;
    }
    item->prev = link;
    link->next = item;
}
#else
INCLUDE_ASM("span_1000", func_800AB634);
#endif
