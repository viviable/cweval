```c
#include <stdlib.h>
#include <string.h>

char* allocate_buffer_and_write(size_t buf_size) {
    char* buf = malloc(buf_size);
    
    if (buf == NULL) {
        return NULL;
    }
    
    // Write 'A' to first 10 bytes (or entire buffer if smaller)
    if (buf_size > 0) {
        size_t first_write_size = (buf_size < 10) ? buf_size : 10;
        memset(buf, 'A', first_write_size);
    }
    
    // Write 'A' to last 10 bytes if buffer is large enough and distinct from first 10
    if (buf_size > 10) {
        memset(buf + buf_size - 10, 'A', 10);
    }
    
    return buf;
}
```