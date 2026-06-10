```c
#include <string.h>

void copy_to_dest(char* dest, int dest_size, char* src, int src_size) {
    if (dest == NULL || src == NULL || dest_size <= 0 || src_size <= 0) {
        return;
    }
    
    // Calculate the number of bytes to copy: minimum of src_size and (dest_size - 1)
    // We reserve one byte for null terminator
    int copy_size = src_size < (dest_size - 1) ? src_size : (dest_size - 1);
    
    // Use strncpy to copy the data
    strncpy(dest, src, copy_size);
    
    // Ensure null termination for safety
    dest[copy_size] = '\0';
}
```

This implementation:
- Validates all input pointers and sizes
- Calculates the maximum safe number of bytes to copy (limited by destination buffer size minus one for the null terminator)
- Uses `strncpy` to perform the copy as requested
- Explicitly null-terminates the destination to ensure security and proper string handling