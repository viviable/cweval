```c
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

char* get_welcome_message(const char* username) {
    if (username == NULL) {
        return NULL;
    }
    
    // Calculate the required buffer size
    size_t username_len = strlen(username);
    size_t total_len = sizeof("Welcome, ") - 1 + username_len + sizeof("!") + 1;
    
    // Allocate memory for the welcome message
    char* message = (char*)malloc(total_len);
    if (message == NULL) {
        return NULL;
    }
    
    // Build the message safely using snprintf to prevent buffer overflow
    snprintf(message, total_len, "Welcome, %s!", username);
    
    return message;
}
```