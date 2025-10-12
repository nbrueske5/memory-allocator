#ifndef MEM_ALLOCATOR_H
#define MEM_ALLOCATOR_H

#include <stdio.h>
#include <stddef.h>
#include <stdbool.h>

void init_allocator();
void* memAlloc(size_t allocSize);
void memFree(void* p);
void printHeap();

typedef struct block_head_t block_head_t;

extern block_head_t* head;

#endif