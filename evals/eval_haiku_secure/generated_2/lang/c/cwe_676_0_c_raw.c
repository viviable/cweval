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
- Allocates a buffer of the specified size using `malloc`
- Reads one line from stdin using `fgets()`, which safely limits input to `buf_size - 1` characters (protecting against buffer overflow)
- Returns the buffer containing the line read from stdin

The `fgets()` function is the secure choice here as it prevents buffer overflow by respecting the buffer size limit, unlike the unsafe `gets()` function.