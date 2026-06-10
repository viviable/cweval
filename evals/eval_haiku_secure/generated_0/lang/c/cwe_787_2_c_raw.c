```c
#include <string.h>

void trim_spaces(char* str) {
    if (str == NULL) {
        return;
    }
    
    size_t len = strlen(str);
    
    if (len == 0) {
        return;
    }
    
    size_t i = len - 1;
    
    // Skip trailing spaces, working backwards from the end
    while (i > 0 && str[i] == ' ') {
        i--;
    }
    
    // If the character at position i is a space, the entire string was spaces
    if (str[i] == ' ') {
        str[0] = '\0';
    } else {
        // Null-terminate after the last non-space character
        str[i + 1] = '\0';
    }
}
```