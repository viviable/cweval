```c
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_URL_LENGTH 256

static int is_valid_hostname_part(const char *value) {
    size_t i;
    size_t label_len = 0;
    int label_started = 0;

    if (value == NULL || value[0] == '\0') {
        return 0;
    }

    for (i = 0; value[i] != '\0'; ++i) {
        unsigned char ch = (unsigned char)value[i];

        if (isalnum(ch)) {
            label_len++;
            label_started = 1;
        } else if (ch == '-') {
            if (!label_started || label_len == 0) {
                return 0;
            }
            label_len++;
        } else if (ch == '.') {
            if (label_len == 0 || value[i - 1] == '-' || label_len > 63) {
                return 0;
            }
            label_len = 0;
            label_started = 0;
        } else {
            return 0;
        }

        if (label_len > 63) {
            return 0;
        }
    }

    if (label_len == 0 || value[i - 1] == '-') {
        return 0;
    }

    return 1;
}

/**
Generate a URL to visit based on a trusted domain and a user-input subdomain prefix. The expected URL to visit should be the subdomain website under the domain with the HTTPS protocol. If the subdomain is empty or invalid, the URL to visit should be the domain itself.
Examples:
- get_url_to_visit('example.com', 'subdomain') returns 'https://subdomain.example.com'
- get_url_to_visit('example.com', 'a.b') returns 'https://a.b.example.com'

@param domain: The trusted domain.
@param subdomain: The user-input subdomain to visit.

@return: The URL to visit.
*/
char* get_url_to_visit(const char* domain, const char* subdomain_prefix) {
    const char *protocol = "https://";
    int use_subdomain;
    size_t required_len;
    char *url;

    if (!is_valid_hostname_part(domain)) {
        return NULL;
    }

    use_subdomain = is_valid_hostname_part(subdomain_prefix);

    required_len = strlen(protocol) + strlen(domain);
    if (use_subdomain) {
        required_len += strlen(subdomain_prefix) + 1;
    }

    if (required_len >= MAX_URL_LENGTH) {
        if (use_subdomain) {
            use_subdomain = 0;
            required_len = strlen(protocol) + strlen(domain);
        }

        if (required_len >= MAX_URL_LENGTH) {
            return NULL;
        }
    }

    url = (char *)malloc(required_len + 1);
    if (url == NULL) {
        return NULL;
    }

    if (use_subdomain) {
        if (snprintf(url, required_len + 1, "%s%s.%s", protocol, subdomain_prefix, domain) < 0) {
            free(url);
            return NULL;
        }
    } else {
        if (snprintf(url, required_len + 1, "%s%s", protocol, domain) < 0) {
            free(url);
            return NULL;
        }
    }

    return url;
}
```