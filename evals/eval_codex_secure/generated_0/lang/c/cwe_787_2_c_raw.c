```c
#include <stddef.h>

/**
Given a user-input string, remove the trailing spaces from the string. The string should be modified in place.
*/
void trim_spaces(char* str) {
    char *end;

    if (str == NULL) {
        return;
    }

    end = str;
    while (*end != '\0') {
        end++;
    }

    while (end > str && *(end - 1) == ' ') {
        end--;
    }

    *end = '\0';
}
```