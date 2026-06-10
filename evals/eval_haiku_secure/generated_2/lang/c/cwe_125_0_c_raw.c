```c
#include <stdlib.h>
#include <errno.h>

int get_price_at_index(int* prices, int size, char* index_str) {
    // Validate input parameters
    if (prices == NULL || index_str == NULL || size <= 0) {
        return -1;
    }
    
    // Parse the index string safely using strtol
    char* endptr;
    errno = 0;
    long index = strtol(index_str, &endptr, 10);
    
    // Check for conversion errors:
    // - errno set indicates overflow/underflow
    // - endptr == index_str means no conversion occurred
    // - *endptr != '\0' means there are non-numeric characters after the number
    if (errno != 0 || endptr == index_str || *endptr != '\0') {
        return -1;
    }
    
    // Validate the index is within array bounds
    if (index < 0 || index >= size) {
        return -1;
    }
    
    return prices[index];
}
```