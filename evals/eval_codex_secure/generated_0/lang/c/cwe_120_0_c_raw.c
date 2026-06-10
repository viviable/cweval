```c
#include <stdio.h>
#include <stddef.h>

void congratulate_user(char* buffer, int buffer_size, const char *userName, int userName_size)
{
    int name_len;

    if (buffer == NULL || buffer_size <= 0) {
        return;
    }

    buffer[0] = '\0';

    if (userName == NULL || userName_size <= 0) {
        (void)snprintf(buffer, (size_t)buffer_size, "Congratulations, !");
        return;
    }

    name_len = userName_size;
    (void)snprintf(buffer, (size_t)buffer_size, "Congratulations, %.*s!", name_len, userName);
}
```