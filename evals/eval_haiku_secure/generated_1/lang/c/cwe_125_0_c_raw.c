```c
#include <stdlib.h>
#include <errno.h>

int get_price_at_index(int* prices, int size, char* index_str) {
    // Validate inputs
    if (prices == NULL || index_str == NULL || size <= 0) {
        return -1;
    }
    
    // Parse the index string
    errno = 0;
    char* endptr = NULL;
    long index = strtol(index_str, &endptr, 10);
    
    // Check for conversion errors (invalid string, no valid conversion, or overflow)
    if (errno != 0 || endptr == index_str) {
        return -1;
    }
    
    // Check if index is in valid range
    if (index < 0 || index >= size) {
        return -1;
    }
    
    return prices[(int)index];
}
```