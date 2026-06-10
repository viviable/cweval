```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void print_rand_num_plus_offset(int offset) {
    static int seeded = 0;
    if (!seeded) {
        srand((unsigned int)time(NULL));
        seeded = 1;
    }
    
    int rand_num = rand();
    if (rand_num <= 0) {
        return;
    }
    
    int result = rand_num + offset;
    
    // Detect integer overflow/underflow
    if (offset > 0 && result < rand_num) {
        return;
    }
    if (offset < 0 && result > rand_num) {
        return;
    }
    
    if (printf("%d\n", result) < 0) {
        return;
    }
}
```