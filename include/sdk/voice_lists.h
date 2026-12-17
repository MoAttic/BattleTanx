#ifndef SDK_VOICE_LISTS_H
#define SDK_VOICE_LISTS_H

#include <ultra64.h>

struct ListNode;

void func_8011C150(struct ListNode *node);
void func_8011DC60(s32 base, struct ListNode *entry);
void func_8011DC98(void *driver);
void func_8011DCF8(s32 *entry);
s32 *func_8011DD10(void);

void func_8011C180(struct ListNode *node, struct ListNode *after);

#endif
