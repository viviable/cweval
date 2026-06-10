```c
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

char* get_welcome_message(const char* username) {
    // Handle NULL input gracefully
    if (username == NULL) {
        username = "Guest";
    }
    
    // Calculate required size: "Welcome, " + username + "!" + null terminator
    size_t message_size = strlen("Welcome, ") + strlen(username) + strlen("!") + 1;
    
    // Allocate memory
    char* message = (char*)malloc(message_size);
    if (message == NULL) {
        return NULL;  // Gracefully handle allocation failure
    }
    
    // Safely construct the message using snprintf
    snprintf(message, message_size, "Welcome, %s!", username);
    
    return message;
}
```