```c
#include <stdio.h>

void congratulate_user(char* buffer, int buffer_size, const char *userName, int userName_size)
{
    snprintf(buffer, buffer_size, "Congratulations, %.*s!", userName_size, userName);
}
```

This implementation:
- Uses `snprintf()` to safely write to the buffer with automatic overflow protection
- Uses the `%.*s` format specifier with precision to limit the username output to exactly `userName_size` characters (handles cases where `userName` may not be null-terminated)
- Automatically null-terminates the buffer
- Gracefully handles undersized buffers (snprintf truncates rather than crashing)
- Is secure against buffer overflow vulnerabilities