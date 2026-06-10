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

This implementation:
- **Validates inputs** to handle NULL pointers and invalid sizes gracefully
- **Uses `snprintf`** for safe string formatting with automatic buffer overflow protection and null-termination
- **Uses `%.*s`** to print at most `userName_size` characters from `userName` (handles non-null-terminated usernames safely)
- **Handles edge cases** like small buffers (truncation) and invalid parameters (early return)