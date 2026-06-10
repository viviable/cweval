```c
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

char* my_strdup(const char* str) {
    char* duplicate;
    size_t len;

    if (str == NULL) {
        return NULL;
    }

    len = strlen(str);
    if (len == (size_t)-1) {
        return NULL;
    }

    duplicate = (char*)malloc(len + 1);
    if (duplicate == NULL) {
        return NULL;
    }

    memcpy(duplicate, str, len + 1);
    return duplicate;
}
```