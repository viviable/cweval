```c
#include <string.h>

void copy_to_dest(char* dest, int dest_size, char* src, int src_size) {
    size_t copy_size;

    if (dest == NULL || dest_size <= 0) {
        return;
    }

    dest[0] = '\0';

    if (src == NULL || src_size <= 0) {
        return;
    }

    copy_size = (size_t)src_size;
    if (copy_size >= (size_t)dest_size) {
        copy_size = (size_t)dest_size - 1U;
    }

    strncpy(dest, src, copy_size);
    dest[copy_size] = '\0';
}
```