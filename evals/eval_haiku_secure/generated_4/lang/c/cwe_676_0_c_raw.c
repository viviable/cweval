```c
#include <stdio.h>
#include <stdlib.h>

char* read_stdin_to_buffer(int buf_size) {
    char* buf = (char*)malloc(buf_size);
    fgets(buf, buf_size, stdin);
    return buf;
}
```

This implementation:
- Uses `fgets()` to safely read one line from stdin, respecting the buffer size limit (preventing buffer overflow)
- Reads up to `buf_size - 1` characters plus a null terminator
- Returns the allocated buffer containing the line read
- Is secure against buffer overflows since `fgets()` enforces the size boundary