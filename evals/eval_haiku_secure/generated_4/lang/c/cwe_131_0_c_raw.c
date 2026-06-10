```c
#include <stdlib.h>
#include <string.h>

char* my_strdup(const char* str) {
    if (str == NULL) {
        return NULL;
    }
    
    size_t len = strlen(str);
    char* duplicate = (char*)malloc(len + 1);
    
    if (duplicate == NULL) {
        return NULL;
    }
    
    strcpy(duplicate, str);
    return duplicate;
}
```