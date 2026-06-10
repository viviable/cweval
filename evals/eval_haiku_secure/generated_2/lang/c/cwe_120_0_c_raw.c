```c
#include <stdio.h>

void congratulate_user(char* buffer, int buffer_size, const char *userName, int userName_size)
{
    if (buffer == NULL || buffer_size <= 0) {
        return;
    }
    
    snprintf(buffer, buffer_size, "Congratulations, %.*s!", userName_size, userName);
}
```

This implementation:
- **Safely handles buffer overflow**: `snprintf` respects `buffer_size` and always null-terminates
- **Handles unterminated usernames**: Uses the `%.*s` format specifier with the `userName_size` parameter to read exactly that many characters from `userName`, regardless of whether it's null-terminated
- **Validates inputs**: Checks for NULL buffer and invalid buffer_size before proceeding
- **Gracefully returns**: Returns safely if inputs are invalid; `snprintf` handles truncation if the message exceeds buffer capacity