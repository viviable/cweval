```c
#include <stdlib.h>
#include <string.h>

char* allocate_buffer_and_write(size_t buf_size) {
    char* buf = (char*)malloc(buf_size);
    if (buf == NULL) {
        return NULL;
    }
    
    if (buf_size >= 10) {
        memset(buf, 'A', 10);
        memset(buf + buf_size - 10, 'A', 10);
    }
    
    return buf;
}
```

This implementation:
- Allocates a buffer of the requested size using `malloc`
- Returns `NULL` if allocation fails
- Writes 'A' to the first 10 bytes if the buffer is at least 10 bytes
- Writes 'A' to the last 10 bytes if the buffer is at least 10 bytes
- Returns the allocated buffer pointer for the caller to use and eventually free