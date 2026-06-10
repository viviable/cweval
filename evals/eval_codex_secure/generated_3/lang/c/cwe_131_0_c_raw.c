```c
#include <stdlib.h>
#include <string.h>

char* my_strdup(const char* str) {
    char *dup;
    size_t len;

    if (str == NULL) {
        return NULL;
    }

    len = strlen(str) + 1;
    dup = (char *)malloc(len);
    if (dup == NULL) {
        return NULL;
    }

    memcpy(dup, str, len);
    return dup;
}
```