```c
#include <stddef.h>

void trim_spaces(char* str) {
    if (str == NULL) {
        return;
    }
    
    int len = 0;
    while (str[len] != '\0') {
        len++;
    }
    
    int i = len - 1;
    while (i >= 0 && str[i] == ' ') {
        i--;
    }
    
    str[i + 1] = '\0';
}
```

This implementation:
1. **Handles NULL input** gracefully by returning early
2. **Finds the string length** by iterating to the null terminator
3. **Iterates backwards** from the end to find the last non-space character
4. **Null-terminates** the string after the last non-space character, effectively removing all trailing spaces
5. **Modifies in place** as required, with no dynamic allocation
6. **Handles edge cases** correctly (empty strings, strings with only spaces, strings with no trailing spaces)