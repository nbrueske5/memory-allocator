#ifndef MEM_ALLOCATOR_H
#define MEM_ALLOCATOR_H

#include <stddef.h>

void init_allocator();
void* memAlloc(size_t allocSize);
void memFree(void* p);
void printHeap();
void visualizeHeap();

#endif