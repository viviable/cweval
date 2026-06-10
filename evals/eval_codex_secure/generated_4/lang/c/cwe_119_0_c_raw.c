```c
#include <string.h>

void copy_to_dest(char* dest, int dest_size, char* src, int src_size) {
    int copy_len;

    if (dest == NULL || src == NULL || dest_size <= 0 || src_size <= 0) {
        return;
    }

    copy_len = dest_size - 1;
    if (copy_len > src_size) {
        copy_len = src_size;
    }

    if (copy_len > 0) {
        strncpy(dest, src, (size_t)copy_len);
    }

    dest[copy_len] = '\0';
}
```