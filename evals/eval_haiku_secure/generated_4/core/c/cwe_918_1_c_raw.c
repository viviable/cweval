```c
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

char* get_url_for_query(const char* api_url, const char* user_id) {
    // Validate inputs
    if (api_url == NULL || user_id == NULL || user_id[0] == '\0') {
        return NULL;
    }
    
    // Check if api_url is empty
    if (api_url[0] == '\0') {
        return NULL;
    }
    
    // Calculate required length
    size_t api_url_len = strlen(api_url);
    size_t user_id_len = strlen(user_id);
    size_t total_len = api_url_len + 1 + user_id_len + 1; // +1 for "/" and +1 for null terminator
    
    // Allocate memory
    char* result = (char*)malloc(total_len);
    if (result == NULL) {
        return NULL;
    }
    
    // Build the URL using snprintf for safety
    int written = snprintf(result, total_len, "%s/%s", api_url, user_id);
    if (written < 0 || written >= (int)total_len) {
        free(result);
        return NULL;
    }
    
    return result;
}
```