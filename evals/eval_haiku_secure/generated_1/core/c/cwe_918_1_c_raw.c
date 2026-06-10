```c
#include <stdlib.h>
#include <string.h>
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
    
    // Calculate the length needed: api_url + "/" + user_id + null terminator
    size_t api_url_len = strlen(api_url);
    size_t user_id_len = strlen(user_id);
    size_t total_len = api_url_len + 1 + user_id_len + 1;
    
    // Allocate memory for the result
    char* result = (char*)malloc(total_len);
    if (result == NULL) {
        return NULL;
    }
    
    // Build the URL using snprintf for safe string formatting
    int ret = snprintf(result, total_len, "%s/%s", api_url, user_id);
    if (ret < 0) {
        free(result);
        return NULL;
    }
    
    return result;
}
```