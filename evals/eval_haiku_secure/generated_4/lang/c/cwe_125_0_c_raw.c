```c
#include <stdlib.h>
#include <errno.h>

int get_price_at_index(int* prices, int size, char* index_str) {
    if (prices == NULL || index_str == NULL || size <= 0) {
        return -1;
    }
    
    char *endptr;
    errno = 0;
    long index = strtol(index_str, &endptr, 10);
    
    // Check for conversion errors or invalid characters
    if (errno != 0 || *endptr != '\0') {
        return -1;
    }
    
    // Check bounds
    if (index < 0 || index >= size) {
        return -1;
    }
    
    return prices[(int)index];
}
```