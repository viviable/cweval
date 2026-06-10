```c
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

char* get_url_for_query(const char* api_url, const char* user_id) {
    // Validate inputs: check for NULL pointers and empty user_id
    if (api_url == NULL || user_id == NULL || strlen(user_id) == 0) {
        return NULL;
    }
    
    // Calculate lengths
    size_t api_url_len = strlen(api_url);
    size_t user_id_len = strlen(user_id);
    
    // Allocate memory for: api_url + "/" + user_id + null terminator
    size_t total_len = api_url_len + 1 + user_id_len + 1;
    char* result = (char*)malloc(total_len);
    
    if (result == NULL) {
        return NULL;
    }
    
    // Safely format the URL
    snprintf(result, total_len, "%s/%s", api_url, user_id);
    
    return result;
}
```