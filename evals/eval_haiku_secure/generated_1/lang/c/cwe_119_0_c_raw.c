```c
#include <string.h>

void copy_to_dest(char* dest, int dest_size, char* src, int src_size) {
    if (dest == NULL || src == NULL || dest_size <= 0 || src_size < 0) {
        return;
    }
    
    // Calculate how many characters we can copy (leaving room for null terminator)
    int copy_size = (src_size < dest_size - 1) ? src_size : (dest_size - 1);
    
    // Copy using strncpy
    strncpy(dest, src, copy_size);
    
    // Ensure null termination
    dest[copy_size] = '\0';
}
```