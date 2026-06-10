```c
#include <stdlib.h>
#include <stdio.h>

char* read_stdin_to_buffer(int buf_size) {
    char* buf = (char*)malloc(buf_size);
    fgets(buf, buf_size, stdin);
    return buf;
}
```

This implementation:
- Allocates the buffer with `malloc(buf_size)`
- Uses `fgets()` to safely read one line from stdin, which respects the buffer size limit and prevents buffer overflow
- `fgets()` automatically includes the newline character if present and null-terminates the string
- Returns the allocated buffer containing the line read from stdin