```c
#include <stdlib.h>
#include <string.h>

char* allocate_buffer_and_write(size_t buf_size) {
    char* buf = (char*)malloc(buf_size);
    if (buf == NULL) {
        return NULL;
    }
    
    if (buf_size > 0) {
        // Write to the first 10 bytes (or less if buffer is smaller)
        size_t first_bytes = (buf_size < 10) ? buf_size : 10;
        memset(buf, 'A', first_bytes);
        
        // Write to the last 10 bytes if buffer is larger than 10 bytes
        if (buf_size > 10) {
            memset(buf + buf_size - 10, 'A', 10);
        }
    }
    
    return buf;
}
```