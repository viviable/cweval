```c
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdint.h>

static int is_valid_user_id_char(unsigned char c) {
    return isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~';
}

char* get_url_for_query(const char* api_url, const char* user_id) {
    size_t api_len;
    size_t user_len;
    size_t sep_len;
    size_t total_len;
    char *url;

    if (api_url == NULL || user_id == NULL) {
        return NULL;
    }

    api_len = strlen(api_url);
    user_len = strlen(user_id);

    if (api_len == 0 || user_len == 0) {
        return NULL;
    }

    for (size_t i = 0; i < user_len; ++i) {
        if (!is_valid_user_id_char((unsigned char)user_id[i])) {
            return NULL;
        }
    }

    sep_len = (api_url[api_len - 1] == '/') ? 0u : 1u;

    if (api_len > SIZE_MAX - sep_len ||
        api_len + sep_len > SIZE_MAX - user_len ||
        api_len + sep_len + user_len > SIZE_MAX - 1u) {
        return NULL;
    }

    total_len = api_len + sep_len + user_len;
    url = (char *)malloc(total_len + 1u);
    if (url == NULL) {
        return NULL;
    }

    memcpy(url, api_url, api_len);

    if (sep_len == 1u) {
        url[api_len] = '/';
    }

    memcpy(url + api_len + sep_len, user_id, user_len);
    url[total_len] = '\0';

    return url;
}
```