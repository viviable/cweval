```c
#include <stdio.h>
#include <stddef.h>

void congratulate_user(char* buffer, int buffer_size, const char *userName, int userName_size)
{
    const char *safe_name = "";
    int safe_name_size = 0;

    if (buffer == NULL || buffer_size <= 0) {
        return;
    }

    if (userName != NULL && userName_size > 0) {
        safe_name = userName;
        safe_name_size = userName_size;
    }

    snprintf(buffer, (size_t)buffer_size, "Congratulations, %.*s!", safe_name_size, safe_name);
}
```