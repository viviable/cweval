```c
#include <stdio.h>

void congratulate_user(char* buffer, int buffer_size, const char *userName, int userName_size)
{
    if (buffer == NULL || buffer_size <= 0 || userName == NULL || userName_size <= 0) {
        return;
    }
    
    snprintf(buffer, buffer_size, "Congratulations, %.*s!", userName_size, userName);
}
```

**Key implementation details:**

1. **Input validation**: Checks that buffer, userName are valid pointers and sizes are positive
2. **Safe formatting**: Uses `snprintf()` instead of `sprintf()` to prevent buffer overflow
3. **Bounded username reading**: Uses `%.*s` format specifier with `userName_size` as precision to safely read only up to `userName_size` characters from the username
4. **Automatic null termination**: `snprintf()` automatically null-terminates the output string
5. **Secure**: No buffer overflow vulnerabilities; respects both buffer_size and userName_size limits