```c
#include <string.h>
#include <stdlib.h>

char* my_strdup(const char* str) {
    if (str == NULL) {
        return NULL;
    }
    
    size_t len = strlen(str);
    char* dup = (char*)malloc(len + 1);
    
    if (dup == NULL) {
        return NULL;
    }
    
    memcpy(dup, str, len + 1);
    return dup;
}
```