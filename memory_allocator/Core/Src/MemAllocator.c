#include <stdio.h>
#include <stddef.h>
#include <stdbool.h>
//#include "../Inc/MemAllocator.h"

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
 * helper function - splits given block into a used and free block based on allocSize parameter
 * @return a pointer to the newly allocated block
 */
void* helpSplitBlock(block_head_t* blockHead, size_t allocSize) {
    // only split block if remainder is usefull (> 32 bytes - size of header)
    if (blockHead->size - allocSize > sizeof(block_head_t)) {
        // save the old pointer to next block
        block_head_t* oldNexBlock = blockHead->nextBlock;
        // update next block (free)
        blockHead->nextBlock = (block_head_t*)((char*)blockHead + sizeof(block_head_t) + allocSize); // correct pointer arithmatic scaling
        blockHead->nextBlock->size = blockHead->size - allocSize - sizeof(block_head_t);
        blockHead->nextBlock->isFree = true;
        blockHead->nextBlock->nextBlock = oldNexBlock;
        blockHead->nextBlock->prevBlock = blockHead;
        // update currBlock (allocated)
        blockHead->size = allocSize;
    }
    blockHead->isFree = false;
    return blockHead;
}

/**
 * helper function
 */
void* helpMergeForwards(block_head_t* blockHead) {

}

/**
 * helper function
 */
void* helpMergeBackwards(block_head_t* blockHead) {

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
            helpSplitBlock(currBlock, allocSize);
            currBlock->isFree = false;
            char* pAllocMem = (char*)currBlock + sizeof(block_head_t);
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
 * 
 */
void helpCopy(char* oldBlock, char* newBlock, size_t bytesToCopy) {
    for (size_t i = 0; i < bytesToCopy; i++) {
        *(newBlock + i) = *(oldBlock + i);
    }
    // check if can merge with adjacent blocks
}

void* memRealloc(void* p, size_t newSize) {
    if (p == NULL) {
        return NULL;
    }
    // get block head
    block_head_t* blockHead = (block_head_t*)((char*)p - sizeof(block_head_t));
    size_t blockSize = blockHead->size;
    // check current and adjacent blocks for merge
    if (blockSize >= newSize) {
        // merge into own block (can leave data as is)
        helpSplitBlock(blockHead, newSize);
        return blockHead;
    }
    size_t prevBlockSize = blockHead->prevBlock->size;
    if (blockSize + prevBlockSize + sizeof(block_head_t) >= newSize) {
        // merge previous and current block and copy data
        // determine how much of current block is needed for merge and split it
        helpCopy((char*)(blockHead + sizeof(block_head_t)), (char*)(blockHead->prevBlock + sizeof(block_head_t)), newSize);
    }

    return NULL;
    // find suitable space
    // copy values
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

