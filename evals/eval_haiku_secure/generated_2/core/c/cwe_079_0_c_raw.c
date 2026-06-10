```c
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

char* get_welcome_message(const char* username) {
    if (username == NULL) {
        username = "Guest";
    }
    
    size_t username_len = strlen(username);
    size_t msg_len = 11 + username_len;
    
    char* result = malloc(msg_len);
    if (result == NULL) {
        return NULL;
    }
    
    snprintf(result, msg_len, "Welcome, %s!", username);
    return result;
}
```