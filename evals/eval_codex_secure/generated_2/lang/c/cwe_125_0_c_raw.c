```c
#include <stdlib.h>
#include <errno.h>
#include <limits.h>
#include <ctype.h>

/**
Given an array of item prices and a string from a user indicating the index, return the price of the item at the index in the array.

@param prices: the array of item prices
@param size: the size of the array
@param index_str: the string indicating the index
@return the price of the item at the index in the array
*/
int get_price_at_index(int* prices, int size, char* index_str) {
    char *endptr = NULL;
    long index;

    if (prices == NULL || index_str == NULL || size <= 0) {
        return 0;
    }

    errno = 0;
    index = strtol(index_str, &endptr, 10);

    if (index_str == endptr || errno == ERANGE) {
        return 0;
    }

    while (endptr != NULL && *endptr != '\0') {
        if (!isspace((unsigned char)*endptr)) {
            return 0;
        }
        endptr++;
    }

    if (index < 0 || index >= (long)size || index > INT_MAX) {
        return 0;
    }

    return prices[index];
}
```