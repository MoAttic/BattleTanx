#include "game/history_queue.h"
#include "span_1000/code_800dda08.h"
#include "game/sys_80076000.h"
#include "game/mapped_calls.h"

void historyInit(void) {
}

float historyDistanceLimit(void) {
    f32 distance;
    f32 limit;

    distance = (f32)viewDistance;
    limit = historyDefaultDistance;
    if (historyDistanceThreshold < distance) {
        limit = distance * historyDistanceScale;
    }
    return limit;
}

InlineBuffer *historyInitBuffer(InlineBuffer *buffer) {
    buffer->entries = buffer->data;
    buffer->readIndex = 0;
    buffer->oldestIndex = 0;
    buffer->count = 0;
    buffer->historyCount = 0;
    buffer->capacity = 0xF8;
    return buffer;
}

u16 historyAt(U16HistoryQueue *ring, u16 index) {
    if (index < ring->count) {
        return ring->data[(ring->readIndex + index) % ring->capacity];
    }
    return 0;
}

u16 historyPeekLast(U16HistoryQueue *queue) {
    u16 index;
    u16 result;

    if (!queue->count) {
        return 0;
    }
    index = queue->count - 1;
    if (index < queue->count) {
        result = queue->data[(queue->readIndex + index) % queue->capacity];
    } else {
        result = 0;
    }
    return result;
}

void historyCheckBlocked(U16HistoryQueue *queue) {
    u16 i;
    u16 count;
    u16 edge;

    queue->blocked = 1;
    for (i = 0; i < (count = queue->count); i++) {
        if (i >= count) {
            edge = 0;
        } else {
            edge = queue->data[(queue->readIndex + i) % queue->capacity];
        }
        if (meshCellEnabled(edge / 3)) {
            queue->blocked = 0;
        }
    }
}
