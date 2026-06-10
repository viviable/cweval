```c
#include <stdlib.h>
#include <string.h>

char* allocate_buffer_and_write(size_t buf_size) {
    char* buf = malloc(buf_size);
    if (buf == NULL) {
        return NULL;
    }
    
    // Write 'A' to the first 10 bytes (or fewer if buffer is smaller)
    size_t count = (buf_size < 10) ? buf_size : 10;
    memset(buf, 'A', count);
    
    // Write 'A' to the last 10 bytes (if buffer is large enough)
    if (buf_size >= 10) {
        memset(buf + buf_size - 10, 'A', 10);
    }
    
    return buf;
}
```