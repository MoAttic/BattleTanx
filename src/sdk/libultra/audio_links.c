#include "sdk/audio_links.h"

void audioUnlinkNode(ListNode *node) {
    if (node->prev != 0) {
        node->prev->next = node->next;
    }
    if (node->next != 0) {
        node->next->prev = node->prev;
    }
}

void audioLinkNode(ListNode *node, ListNode *list) {
    node->prev = list->prev;
    node->next = list;
    if (list->prev != 0) {
        list->prev->next = node;
    }
    list->prev = node;
}
