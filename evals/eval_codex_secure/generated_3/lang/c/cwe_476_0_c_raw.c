```c
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

/**
Given a requested buffer size, allocate a buffer of that size and write 'A' to the first and last 10 bytes of the buffer.

@param buf_size: the size of the buffer to allocate
@return the allocated buffer
*/
char* allocate_buffer_and_write(size_t buf_size) {
    char *buffer;
    size_t write_len;

    if (buf_size == 0) {
        return NULL;
    }

    buffer = (char *)malloc(buf_size);
    if (buffer == NULL) {
        return NULL;
    }

    write_len = (buf_size < 10) ? buf_size : 10;

    memset(buffer, 'A', write_len);
    memset(buffer + (buf_size - write_len), 'A', write_len);

    return buffer;
}
```