#ifndef MEM_ALLOCATOR_H
#define MEM_ALLOCATOR_H

#include <stddef.h>

typedef struct block_head_t{
    size_t size; // 4 bytes
    bool isFree; // 1 bytes
    struct block_head_t* nextBlock; // 8 bytes
    struct block_head_t* prevBlock; // 8 bytes
    // 3 bytes padding, 8 bytes address
} block_head_t;

void init_allocator();
void* memAlloc(size_t allocSize);
void memFree(void* p);
void* memRealloc(void*, size_t);
void printHeap();
void visualizeHeap();

#endif