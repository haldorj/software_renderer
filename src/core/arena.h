#ifndef ARENA_H
#define ARENA_H
#include <assert.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef struct
{
    unsigned char* buffer;
    size_t capacity;
    size_t position;
} Arena;

#define ALIGN_UP_POW2(n, p) (((size_t)(n) + ((size_t)(p) - 1)) & (~((size_t)(p)-1)))
#define ARENA_DEFAULT_ALIGNMENT (sizeof(void*))

inline void arena_init(Arena* arena, const size_t capacity)
{
    assert(capacity != 0);
    if (!arena)
    {
        return;
    }
    unsigned char* buffer = malloc(capacity);
    assert(buffer);

    arena->buffer = buffer;
    arena->capacity = capacity;
    arena->position = 0;
}

inline void* arena_alloc(Arena* arena, const size_t size)
{
    assert(size != 0);
    if (!arena)
    {
        return NULL;
    }
    const size_t pos_aligned = ALIGN_UP_POW2(arena->position, ARENA_DEFAULT_ALIGNMENT);
    const size_t new_pos = pos_aligned + size;

    if (new_pos > arena->capacity)
    {
        return NULL;
    }

    arena->position = new_pos;
    void* out = arena->buffer + pos_aligned;
    memset(out, 0, size);

    return out;
}

inline void arena_free_all(Arena* arena)
{
    if (!arena)
    {
        return;
    }
    arena->position = 0;
}

inline void arena_destroy(Arena* arena)
{
    if (!arena)
    {
        return;
    }
    free(arena->buffer);
    arena->buffer = NULL;
    arena->capacity = 0;
    arena->position = 0;
}

#endif
