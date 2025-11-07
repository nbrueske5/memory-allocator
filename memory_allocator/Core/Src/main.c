#include <stdio.h>
#include "../Inc/MemAllocator.h"
#include "../Inc/testing.h"

int main() {
    init_allocator();
    printf("\r\nInitialHeap\r\n");
    visualizeHeap();

    // memAlloc
    char* a = memAlloc(200);
    int* nums = memAlloc(1000);
    char* b = memAlloc(100);
    printf("\r\nmemAlloc\r\n");
    visualizeHeap();

    // memFree
    memFree(nums);
    printf("\r\nmemFree\r\n");
    visualizeHeap();

    // memAlloc
    char* c = memAlloc(200);
    char*d = memAlloc(10000);
    printf("\r\nmemAlloc\r\n");
    visualizeHeap();

    // memFree (merge)
    memFree(a);
    memFree(c);
    printf("\r\nmemFree with merge\r\n");
    visualizeHeap();

    // memRealloc (same block)
    char* q = memRealloc(b, 20);
    printf("\r\nmemRealloc\r\n");
    visualizeHeap();

    runTests();
}