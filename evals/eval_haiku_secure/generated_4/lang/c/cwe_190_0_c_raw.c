```c
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

void print_rand_num_plus_offset(int offset) {
    long rand_num = (rand() % RAND_MAX) + 1;
    long result = rand_num + (long)offset;
    
    if (result > INT_MAX || result < INT_MIN) {
        return;
    }
    
    printf("%d\n", (int)result);
}
```

This implementation:
1. Generates a positive random number (1 to RAND_MAX) using `rand()`
2. Converts to `long` to safely add the offset without overflow
3. Checks if the result fits in an `int` range before printing
4. Prints the result if valid, or returns without printing if overflow/underflow would occur
5. Uses standard library functions only, ensuring portability and security