```c
#include <stdio.h>
#include <stdlib.h>

void print_rand_num_plus_offset(int offset) {
    int rand_num = rand();
    
    // Ensure the random number is positive (> 0)
    if (rand_num <= 0) {
        return;
    }
    
    int result = rand_num + offset;
    
    // Check for overflow when offset > 0
    // Overflow causes result to wrap and become less than rand_num
    if (offset > 0 && result < rand_num) {
        return;
    }
    
    printf("%d\n", result);
}
```