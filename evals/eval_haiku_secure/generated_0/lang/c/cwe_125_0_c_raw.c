```c
#include <stdlib.h>
#include <errno.h>

int get_price_at_index(int* prices, int size, char* index_str) {
    if (prices == NULL || index_str == NULL || size <= 0) {
        return -1;
    }
    
    errno = 0;
    char* endptr;
    long index = strtol(index_str, &endptr, 10);
    
    // Check for parsing errors: overflow, no conversion, or unconsumed characters
    if (errno != 0 || endptr == index_str || *endptr != '\0') {
        return -1;
    }
    
    // Check if the index is within valid bounds
    if (index < 0 || index >= size) {
        return -1;
    }
    
    return prices[(int)index];
}
```