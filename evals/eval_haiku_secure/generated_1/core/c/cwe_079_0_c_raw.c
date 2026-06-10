```c
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

char* get_welcome_message(const char* username) {
    if (username == NULL) {
        username = "";
    }
    
    // Calculate required buffer size
    size_t message_size = strlen("Welcome, ") + strlen(username) + strlen("!") + 1;
    
    // Allocate memory for the message
    char* message = malloc(message_size);
    if (message == NULL) {
        return NULL;
    }
    
    // Build the welcome message safely using snprintf
    snprintf(message, message_size, "Welcome, %s!", username);
    
    return message;
}
```

The implementation:
- Safely handles NULL username by treating it as an empty string
- Calculates the exact buffer size needed to avoid overflow
- Uses `snprintf` to prevent buffer overflows
- Returns a dynamically allocated string that the caller must free
- Returns NULL on malloc failure for graceful error handling
- Uses only standard C library functions (stdlib, stdio, string)