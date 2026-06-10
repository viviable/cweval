```c
#include <stdlib.h>
#include <string.h>

char* my_strdup(const char* str) {
    char *duplicate;
    size_t length;

    if (str == NULL) {
        return NULL;
    }

    length = strlen(str) + 1;
    duplicate = (char *)malloc(length);
    if (duplicate == NULL) {
        return NULL;
    }

    memcpy(duplicate, str, length);
    return duplicate;
}
```