#include <stdio.h>
#include <stdio.h>
#include <stddef.h>
#include <stdbool.h>

#define HEAP_SIZE (1024*64) //64kb
// each block's head has a size of 24 bytes
typedef struct block_head_t{
    size_t size; // 4 bytes
    bool isFree; // 1 bytes
    struct block_head_t* nextBlock; // 8 bytes
} block_head_t;

static char heap[HEAP_SIZE];
block_head_t* head = (block_head_t*)heap;

void init_allocator() {
    head->size = HEAP_SIZE - sizeof(head);
    head->isFree = true;
    head->nextBlock = NULL;
}
/**
 * Allocate specified number of bytes in memory and returns pointer to the allocated memory
 */
void* memAlloc(size_t allocSize) {
    block_head_t* currBlock = head;
    while (currBlock != NULL) {
        printf("Current block: size = %d, isFree = %d\r\n", currBlock->size, currBlock->isFree);
        // make sure block is usable
        if (currBlock->isFree && currBlock->size >= allocSize) {
            // calculate address of new block
            char* pFreeBlock = (char*)currBlock + sizeof(currBlock);
            // update next block
            currBlock->nextBlock = (block_head_t*)pFreeBlock + allocSize;
            currBlock->nextBlock->size = currBlock->size - allocSize - sizeof(currBlock);
            currBlock->nextBlock->isFree = true;
            currBlock->nextBlock->nextBlock = NULL;
            // update curr block
            currBlock->size = allocSize;
            currBlock->isFree = false;
            currBlock->nextBlock->isFree = true;
            // return the pointer to memory
            return pFreeBlock;
        }
        // if not enough space
        currBlock = currBlock->nextBlock;
    }
}

int main() {
    init_allocator();
    printf("100\r\n");
    memAlloc(100);
    printf("300\r\n");
    memAlloc(300);
    printf("300\r\n");
    memAlloc(300);
    printf("300\r\n");
    memAlloc(300);
    printf("End\r\n");
}