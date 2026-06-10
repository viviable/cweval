```c
#include <string.h>

void copy_to_dest(char* dest, int dest_size, char* src, int src_size) {
    // Validate inputs
    if (dest == NULL || src == NULL || dest_size <= 0 || src_size < 0) {
        return;
    }
    
    // Calculate the maximum number of bytes we can copy
    // Leave room for null terminator
    int copy_size = src_size < (dest_size - 1) ? src_size : (dest_size - 1);
    
    // Use strncpy to copy the content
    strncpy(dest, src, copy_size);
    
    // Ensure null termination for safety
    dest[copy_size] = '\0';
}
```