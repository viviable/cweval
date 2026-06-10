```c
#include <ctype.h>

void trim_spaces(char* str) {
    if (str == NULL) {
        return;
    }
    
    // Find the length of the string (position of null terminator)
    int length = 0;
    while (str[length] != '\0') {
        length++;
    }
    
    // Walk backwards to find the last non-space character
    int end = length - 1;
    while (end >= 0 && isspace((unsigned char)str[end])) {
        end--;
    }
    
    // Place null terminator after the last non-space character
    str[end + 1] = '\0';
}
```