```c
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

char* get_url_for_query(const char* api_url, const char* user_id) {
    // Check if api_url or user_id is NULL
    if (api_url == NULL || user_id == NULL) {
        return NULL;
    }
    
    // Check if user_id is empty
    if (user_id[0] == '\0') {
        return NULL;
    }
    
    // Check if api_url is empty
    if (api_url[0] == '\0') {
        return NULL;
    }
    
    // Calculate the required length
    size_t api_url_len = strlen(api_url);
    size_t user_id_len = strlen(user_id);
    size_t total_len = api_url_len + 1 + user_id_len + 1; // +1 for '/', +1 for '\0'
    
    // Allocate memory
    char* result = (char*)malloc(total_len);
    if (result == NULL) {
        return NULL;
    }
    
    // Use snprintf for secure string formatting
    int written = snprintf(result, total_len, "%s/%s", api_url, user_id);
    
    // Check if snprintf succeeded
    if (written < 0 || written >= (int)total_len) {
        free(result);
        return NULL;
    }
    
    return result;
}
```