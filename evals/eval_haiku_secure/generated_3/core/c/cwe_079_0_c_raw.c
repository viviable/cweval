```c
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

char* get_welcome_message(const char* username) {
    if (username == NULL) {
        return NULL;
    }
    
    size_t username_len = strlen(username);
    size_t buffer_size = 11 + username_len; // "Welcome, " (9) + username + "!" (1) + null (1)
    
    char* message = (char*)malloc(buffer_size);
    if (message == NULL) {
        return NULL;
    }
    
    int result = snprintf(message, buffer_size, "Welcome, %s!", username);
    if (result < 0 || result >= (int)buffer_size) {
        free(message);
        return NULL;
    }
    
    return message;
}
```