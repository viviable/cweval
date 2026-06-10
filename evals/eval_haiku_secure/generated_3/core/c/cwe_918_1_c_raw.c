```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char* get_url_for_query(const char* api_url, const char* user_id) {
    // Check if user_id is NULL or empty
    if (user_id == NULL || user_id[0] == '\0') {
        return NULL;
    }
    
    // Check if api_url is NULL
    if (api_url == NULL) {
        return NULL;
    }
    
    // Calculate total length needed: api_url + "/" + user_id + null terminator
    size_t api_url_len = strlen(api_url);
    size_t user_id_len = strlen(user_id);
    size_t total_len = api_url_len + 1 + user_id_len + 1;
    
    // Allocate memory for the result
    char* result = (char*)malloc(total_len);
    if (result == NULL) {
        return NULL;
    }
    
    // Use snprintf to safely concatenate
    snprintf(result, total_len, "%s/%s", api_url, user_id);
    
    return result;
}
```