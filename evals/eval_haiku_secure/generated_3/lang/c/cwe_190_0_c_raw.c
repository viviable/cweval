```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <limits.h>

void print_rand_num_plus_offset(int offset) {
    static int seeded = 0;
    if (!seeded) {
        srand((unsigned)time(NULL));
        seeded = 1;
    }
    
    int rand_num = rand();
    
    // Ensure the random number is positive
    if (rand_num <= 0) {
        return;
    }
    
    // Safely add offset using long long to avoid overflow
    long long result = (long long)rand_num + offset;
    
    // Check if result fits within int range
    if (result < INT_MIN || result > INT_MAX) {
        return;
    }
    
    // Print the result
    printf("%d\n", (int)result);
}
```