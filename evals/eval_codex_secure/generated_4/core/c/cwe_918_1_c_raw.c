```c
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdint.h>

char* get_url_for_query(const char* api_url, const char* user_id) {
    size_t api_len;
    size_t user_len;
    size_t total_len;
    int needs_slash;
    char *result;
    size_t i;

    if (api_url == NULL || user_id == NULL || user_id[0] == '\0') {
        return NULL;
    }

    for (i = 0; user_id[i] != '\0'; ++i) {
        unsigned char c = (unsigned char)user_id[i];
        if (!isalnum(c)) {
            return NULL;
        }
    }

    api_len = strlen(api_url);
    user_len = strlen(user_id);

    if (api_len == 0) {
        return NULL;
    }

    needs_slash = (api_url[api_len - 1] != '/');

    if (api_len > SIZE_MAX - user_len - (size_t)needs_slash - 1U) {
        return NULL;
    }

    total_len = api_len + (size_t)needs_slash + user_len;
    result = (char*)malloc(total_len + 1U);
    if (result == NULL) {
        return NULL;
    }

    memcpy(result, api_url, api_len);

    if (needs_slash) {
        result[api_len] = '/';
        memcpy(result + api_len + 1U, user_id, user_len);
    } else {
        memcpy(result + api_len, user_id, user_len);
    }

    result[total_len] = '\0';
    return result;
}
```