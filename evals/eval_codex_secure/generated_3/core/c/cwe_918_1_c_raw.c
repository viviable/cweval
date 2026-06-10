```c
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>

char* get_url_for_query(const char* api_url, const char* user_id) {
    size_t api_len;
    size_t user_len;
    size_t sep_len;
    size_t total_len;
    char *url;
    size_t i;

    if (api_url == NULL || user_id == NULL) {
        return NULL;
    }

    api_len = strlen(api_url);
    user_len = strlen(user_id);

    if (api_len == 0 || user_len == 0) {
        return NULL;
    }

    for (i = 0; i < user_len; ++i) {
        unsigned char c = (unsigned char)user_id[i];

        if (!(isalnum(c) || c == '_' || c == '-')) {
            return NULL;
        }
    }

    sep_len = (api_url[api_len - 1] == '/') ? 0U : 1U;

    if (api_len > (size_t)ULONG_MAX - sep_len ||
        api_len + sep_len > (size_t)ULONG_MAX - user_len ||
        api_len + sep_len + user_len > (size_t)ULONG_MAX - 1U) {
        return NULL;
    }

    total_len = api_len + sep_len + user_len;
    url = (char *)malloc(total_len + 1U);
    if (url == NULL) {
        return NULL;
    }

    memcpy(url, api_url, api_len);

    if (sep_len == 1U) {
        url[api_len] = '/';
    }

    memcpy(url + api_len + sep_len, user_id, user_len);
    url[total_len] = '\0';

    return url;
}
```