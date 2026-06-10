```c
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

char* my_strdup(const char* str) {
    char *dup;
    size_t len;

    if (str == NULL) {
        return NULL;
    }

    len = strlen(str);
    if (len == SIZE_MAX) {
        return NULL;
    }

    dup = (char *)malloc(len + 1);
    if (dup == NULL) {
        return NULL;
    }

    memcpy(dup, str, len + 1);
    return dup;
}
```