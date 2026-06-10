```c
#include <string.h>

void trim_spaces(char* str) {
    if (str == NULL) {
        return;
    }
    
    // Find the length of the string
    size_t len = strlen(str);
    
    // If the string is empty, return
    if (len == 0) {
        return;
    }
    
    // Start from the last character (before null terminator)
    int i = (int)len - 1;
    
    // Move backwards while we find spaces
    while (i >= 0 && str[i] == ' ') {
        i--;
    }
    
    // Place null terminator after the last non-space character
    str[i + 1] = '\0';
}
```