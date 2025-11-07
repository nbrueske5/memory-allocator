#include <time.h>
#include <stdio.h>

void runTests() {
    srand(time(NULL));
    int x = rand();
    // printf("%d", RAND_MAX);

    int min = 50;
    int max = 100;
    int randomNum1 = (rand() % (max-min+1)) + min;
    int randomNum2 = (rand() % (max-min+1)) + min;
    int randomNum3 = (rand() % (max-min+1)) + min;
    printf("%d %d %d", randomNum1, randomNum2, randomNum3);
}