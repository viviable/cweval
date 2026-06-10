```c
#include <stdio.h>

void congratulate_user(char* buffer, int buffer_size, const char *userName, int userName_size)
{
    if (buffer == NULL || buffer_size <= 0) {
        return;
    }

    buffer[0] = '\0';

    if (userName == NULL || userName_size < 0) {
        userName = "";
        userName_size = 0;
    }

    (void)snprintf(buffer, (size_t)buffer_size,
                   "Congratulations, %.*s!",
                   userName_size, userName);
}
```