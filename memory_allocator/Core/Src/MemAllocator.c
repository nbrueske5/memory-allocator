#include <stdio.h>
#include <stddef.h>
#include <stdbool.h>
#include "../Inc/MemAllocator.h"

#define HEAP_SIZE (1024*64) // 64kb (65536)
// each block's head has a size of 32 bytes
typedef struct block_head_t{
    size_t size; // 4 bytes
    bool isFree; // 1 bytes
    struct block_head_t* nextBlock; // 8 bytes
    struct block_head_t* prevBlock; // 8 bytes
    // 3 bytes padding, 8 bytes address
} block_head_t;

static char heap[HEAP_SIZE] = {0};
block_head_t* head = (block_head_t*)heap;

void init_allocator() {
    head->size = HEAP_SIZE - sizeof(block_head_t);
    head->isFree = true;
    head->nextBlock = NULL;
    head->prevBlock = NULL;
}
/**
 * Allocate specified number of bytes in memory
 * @return a pointer to the allocated space in memory, or NULL if no space was suitable
 */
void* memAlloc(size_t allocSize) {
    block_head_t* currBlock = head;
    while (currBlock != NULL) {
        // printf("Current block: size = %d, isFree = %d\r\n", currBlock->size, currBlock->isFree);
        // make sure block is usable
        if (currBlock->isFree && currBlock->size >= allocSize) {
            // calculate address of allocated memory
            char* pAllocMem = (char*)currBlock + sizeof(block_head_t);
            // only split block if remainder is usefull (> 24 bytes - size of header)
            if (currBlock->size - allocSize > sizeof(block_head_t)) {
                // save the old pointer to next block
                block_head_t* oldNexBlock = currBlock->nextBlock;
                // update next block (free)
                currBlock->nextBlock = (block_head_t*)(pAllocMem + allocSize); // correct pointer arithmatic scaling
                currBlock->nextBlock->size = currBlock->size - allocSize - sizeof(block_head_t);
                currBlock->nextBlock->isFree = true;
                currBlock->nextBlock->nextBlock = oldNexBlock;
                currBlock->nextBlock->prevBlock = currBlock;
                // update currBlock (allocated)
                currBlock->size = allocSize;
            }
            currBlock->isFree = false;
            return pAllocMem;
        }
        // if not enough space
        currBlock = currBlock->nextBlock;
    }
    // no location was found
    return NULL;
}

/**
 * frees up memory at given address. Can merge forwards and/or backwards if adjacent blocks are also free 
 */
void memFree(void* p) {
    if (p == NULL) {
        return;
    }
    // get pointer to header
    block_head_t* freedBlock = (block_head_t*)((char*)p - sizeof(block_head_t));
    freedBlock->isFree = true;
    // merge backwards
    if (freedBlock->prevBlock != NULL && freedBlock->prevBlock->isFree) {
        freedBlock->prevBlock->size += freedBlock->size + sizeof(block_head_t); // update the size of the merged block
        // update block links
        if (freedBlock->nextBlock != NULL) {
            freedBlock->prevBlock->nextBlock = freedBlock->nextBlock; 
            freedBlock->nextBlock->prevBlock = freedBlock->prevBlock; 
        } else {
            freedBlock->prevBlock->nextBlock = NULL;
        }
        freedBlock = freedBlock->prevBlock; // update pointer for forward merge
    }
    // merge forwards
    if (freedBlock->nextBlock != NULL && freedBlock->nextBlock->isFree) {
        freedBlock->size += freedBlock->nextBlock->size + sizeof(block_head_t); // update size of merged blocks
        // update block links
        if (freedBlock->nextBlock->nextBlock != NULL ){
            freedBlock->nextBlock->nextBlock->prevBlock = freedBlock;
            freedBlock->nextBlock = freedBlock->nextBlock->nextBlock;
        } else {
            freedBlock->nextBlock = NULL;
        }
    }
}

/**
 * debug function
 * prints the current blocks on the heap
 */
void printHeap() {
    block_head_t* currHead = head;
    while (currHead != NULL) {
        printf("Size: %d, isFree: %d\r\n", currHead->size, currHead->isFree);
        currHead = currHead->nextBlock;
    }
    printf("DONE\r\n");
}

void visualizeHeap() {
    block_head_t* currBlock = head;
    while (currBlock != NULL) {
        if (currBlock->isFree) {
            printf("[FREE | %d] ", currBlock->size);
        } else {
            printf("[USED | %d] ", currBlock->size);
        }
        currBlock = currBlock->nextBlock;
    }
}

