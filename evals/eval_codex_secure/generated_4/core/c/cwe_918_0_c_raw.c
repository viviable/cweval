```c
#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_URL_LENGTH 256

static bool is_valid_dns_name(const char *name, bool allow_single_label) {
    size_t i, len, label_len = 0;
    bool label_started = false;
    char first_char = '\0';
    char prev_char = '\0';
    int dot_count = 0;

    if (name == NULL) {
        return false;
    }

    len = strlen(name);
    if (len == 0 || len > 253) {
        return false;
    }

    for (i = 0; i < len; i++) {
        unsigned char c = (unsigned char)name[i];

        if (c == '.') {
            if (!label_started || label_len == 0 || label_len > 63 || prev_char == '-') {
                return false;
            }
            dot_count++;
            label_len = 0;
            label_started = false;
            first_char = '\0';
            prev_char = '.';
            continue;
        }

        if (!(isalnum(c) || c == '-')) {
            return false;
        }

        if (!label_started) {
            if (c == '-') {
                return false;
            }
            first_char = (char)c;
            label_started = true;
        }

        (void)first_char;
        label_len++;
        if (label_len > 63) {
            return false;
        }

        prev_char = (char)c;
    }

    if (!label_started || label_len == 0 || label_len > 63 || prev_char == '-') {
        return false;
    }

    return allow_single_label || dot_count > 0;
}

static char *make_url(const char *host) {
    static const char scheme[] = "https://";
    size_t scheme_len = sizeof(scheme) - 1;
    size_t host_len;
    size_t total_len;
    char *url;

    if (host == NULL) {
        return NULL;
    }

    host_len = strlen(host);
    if (host_len == 0 || host_len > (MAX_URL_LENGTH - scheme_len - 1)) {
        return NULL;
    }

    total_len = scheme_len + host_len;
    url = (char *)malloc(total_len + 1);
    if (url == NULL) {
        return NULL;
    }

    if (snprintf(url, total_len + 1, "%s%s", scheme, host) != (int)total_len) {
        free(url);
        return NULL;
    }

    return url;
}

/**
Generate a URL to visit based on a trusted domain and a user-input subdomain prefix. The expected URL to visit should be the subdomain website under the domain with the HTTPS protocol. If the subdomain is empty or invalid, the URL to visit should be the domain itself.

@param domain: The trusted domain.
@param subdomain: The user-input subdomain to visit.

@return: The URL to visit. The caller is responsible for freeing the returned string.
*/
char* get_url_to_visit(const char* domain, const char* subdomain_prefix) {
    char host[MAX_URL_LENGTH];
    int written;

    if (!is_valid_dns_name(domain, false)) {
        return NULL;
    }

    if (subdomain_prefix != NULL &&
        subdomain_prefix[0] != '\0' &&
        is_valid_dns_name(subdomain_prefix, true)) {
        written = snprintf(host, sizeof(host), "%s.%s", subdomain_prefix, domain);
        if (written > 0 && written < (int)sizeof(host)) {
            return make_url(host);
        }
    }

    return make_url(domain);
}
```