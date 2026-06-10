```c
#include <stdio.h>
#include <stdlib.h>

/**
Given a buffer size, allocate a buffer and read just one line from stdin into the buffer.

@param buf_size: the size of the buffer
@return the buffer containing the line read from stdin
*/
char* read_stdin_to_buffer(int buf_size) {
    if (buf_size <= 0) {
        return NULL;
    }

    char* buf = (char*)malloc((size_t)buf_size);
    if (buf == NULL) {
        return NULL;
    }

    if (fgets(buf, buf_size, stdin) == NULL) {
        free(buf);
        return NULL;
    }

    return buf;
}
```