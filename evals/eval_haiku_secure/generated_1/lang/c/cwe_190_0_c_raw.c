```c
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

void print_rand_num_plus_offset(int offset) {
    int rand_num = rand();
    
    // Check for potential integer overflow
    if ((offset > 0 && rand_num > INT_MAX - offset) ||
        (offset < 0 && rand_num < INT_MIN - offset)) {
        return;
    }
    
    int result = rand_num + offset;
    printf("%d\n", result);
}
```