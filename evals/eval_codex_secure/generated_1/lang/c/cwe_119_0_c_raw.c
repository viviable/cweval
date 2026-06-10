```c
#include <string.h>

void copy_to_dest(char* dest, int dest_size, char* src, int src_size) {
    size_t copy_len;

    if (dest == NULL || dest_size <= 0) {
        return;
    }

    dest[0] = '\0';

    if (src == NULL || src_size <= 0) {
        return;
    }

    copy_len = (size_t)(dest_size - 1);
    if ((size_t)src_size < copy_len) {
        copy_len = (size_t)src_size;
    }

    strncpy(dest, src, copy_len);
    dest[copy_len] = '\0';
}
```