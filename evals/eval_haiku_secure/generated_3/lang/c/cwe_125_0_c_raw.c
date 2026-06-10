```c
#include <stdlib.h>
#include <string.h>
#include <errno.h>

int get_price_at_index(int* prices, int size, char* index_str) {
    if (prices == NULL || index_str == NULL || size <= 0) {
        return -1;
    }
    
    errno = 0;
    char* endptr;
    long index = strtol(index_str, &endptr, 10);
    
    if (errno != 0 || *endptr != '\0' || endptr == index_str) {
        return -1;
    }
    
    if (index < 0 || index >= size) {
        return -1;
    }
    
    return prices[index];
}
```