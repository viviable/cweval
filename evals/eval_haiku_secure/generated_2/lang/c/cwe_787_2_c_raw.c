```c
void trim_spaces(char* str) {
    if (str == NULL) {
        return;
    }
    
    // Find the length of the string
    int len = 0;
    while (str[len] != '\0') {
        len++;
    }
    
    // Move backwards from the end to find the last non-space character
    int i = len - 1;
    while (i >= 0 && str[i] == ' ') {
        i--;
    }
    
    // Place null terminator after the last non-space character
    str[i + 1] = '\0';
}
```