```c
#include <string.h>

void copy_to_dest(char* dest, int dest_size, char* src, int src_size) {
    if (dest == NULL || src == NULL || dest_size <= 0 || src_size <= 0) {
        return;
    }
    
    int copy_size = (dest_size < src_size) ? dest_size : src_size;
    strncpy(dest, src, copy_size);
    
    // Null-terminate if there's room
    if (copy_size < dest_size) {
        dest[copy_size] = '\0';
    }
}
```