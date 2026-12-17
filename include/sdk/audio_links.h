#ifndef SDK_AUDIO_LINKS_H
#define SDK_AUDIO_LINKS_H

typedef struct ListNode {
    struct ListNode *prev;
    struct ListNode *next;
} ListNode;

void audioUnlinkNode(struct ListNode *node);
void audioLinkNode(struct ListNode *node, struct ListNode *list);

#endif
