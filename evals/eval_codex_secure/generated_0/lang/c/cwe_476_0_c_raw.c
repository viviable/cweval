```c
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

char* allocate_buffer_and_write(size_t buf_size) {
    char *buffer = NULL;

    if (buf_size == 0) {
        return NULL;
    }

    buffer = (char *)malloc(buf_size);
    if (buffer == NULL) {
        return NULL;
    }

    if (buf_size <= 20) {
        memset(buffer, 'A', buf_size);
    } else {
        memset(buffer, 'A', 10);
        memset(buffer + buf_size - 10, 'A', 10);
    }

    return buffer;
}
```