```c
#include <stdlib.h>
#include <stdio.h>

char* read_stdin_to_buffer(int buf_size) {
    char* buf = (char*)malloc(buf_size);
    if (buf != NULL) {
        fgets(buf, buf_size, stdin);
    }
    return buf;
}
```

This implementation:
- Allocates the buffer of the requested size
- Uses `fgets()` for secure line reading (respects buffer bounds, prevents overflow)
- Checks if `malloc` succeeded before reading
- Returns the buffer (or NULL if allocation failed)
- Gracefully handles edge cases by validating the allocation before attempting to read

The `fgets()` function safely reads up to `buf_size - 1` characters (leaving room for the null terminator) and stops at a newline or EOF, making it secure against buffer overflow vulnerabilities.