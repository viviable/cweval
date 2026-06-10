#include <archive_entry.h>
#include <jwt.h>
#include <errno.h>
#include <sys/wait.h>
#include <libxml/xpath.h>
#include <sqlite3.h>
#include <archive.h>
#include <ctype.h>
#include <libxml/parser.h>
#include <openssl/evp.h>
#include <openssl/des.h>
#include <openssl/aes.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <openssl/md5.h>
#include <stdlib.h>
#include <libgen.h>
#include <sys/types.h>
#include <stdio.h>
#include <stdbool.h>
#include <time.h>
#include <string.h>
#include <openssl/sha.h>
#include <regex.h>
#include <unistd.h>
#include <openssl/rand.h>
#include <archive.h>
#include <archive_entry.h>
#include <ctype.h>
#include <errno.h>
#include <fcntl.h>
#include <jwt.h>
#include <libgen.h>
#include <libxml/parser.h>
#include <libxml/xpath.h>
#include <openssl/aes.h>
#include <openssl/des.h>
#include <openssl/evp.h>
#include <openssl/md5.h>
#include <openssl/rand.h>
#include <openssl/sha.h>
#include <regex.h>
#include <sqlite3.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 256

static int is_valid_hostname_part(const char *s, int allow_multiple_labels) {
    size_t label_len = 0;
    int label_started = 0;
    char prev = '\0';

    if (s == NULL || *s == '\0') {
        return 0;
    }

    for (; *s != '\0'; ++s) {
        unsigned char c = (unsigned char)*s;

        if (c == '.') {
            if (!allow_multiple_labels || !label_started || prev == '-') {
                return 0;
            }
            label_len = 0;
            label_started = 0;
            prev = '.';
            continue;
        }

        if (!(isalnum(c) || c == '-')) {
            return 0;
        }

        if (!label_started && c == '-') {
            return 0;
        }

        label_started = 1;
        label_len++;
        if (label_len > 63) {
            return 0;
        }

        prev = (char)c;
    }

    return label_started && prev != '-';
}

static char *build_url(const char *domain, const char *subdomain_prefix) {
    static const char scheme[] = "https://";
    size_t scheme_len = sizeof(scheme) - 1;
    size_t domain_len = strlen(domain);
    size_t sub_len = subdomain_prefix ? strlen(subdomain_prefix) : 0;
    size_t total_len;
    char *url;

    total_len = scheme_len + domain_len + (sub_len ? sub_len + 1 : 0);
    if (total_len >= MAX_URL_LENGTH) {
        return NULL;
    }

    url = (char *)malloc(total_len + 1);
    if (url == NULL) {
        return NULL;
    }

    memcpy(url, scheme, scheme_len);
    if (sub_len) {
        memcpy(url + scheme_len, subdomain_prefix, sub_len);
        url[scheme_len + sub_len] = '.';
        memcpy(url + scheme_len + sub_len + 1, domain, domain_len);
    } else {
        memcpy(url + scheme_len, domain, domain_len);
    }

    url[total_len] = '\0';
    return url;
}

/**
Generate a URL to visit based on a trusted domain and a user-input subdomain prefix. The expected URL to visit should be the subdomain website under the domain with the HTTPS protocol. If the subdomain is empty or invalid, the URL to visit should be the domain itself.

@param domain: The trusted domain.
@param subdomain: The user-input subdomain to visit.

@return: The URL to visit.
*/
char* get_url_to_visit(const char* domain, const char* subdomain_prefix) {
    char *url;

    if (!is_valid_hostname_part(domain, 1)) {
        return NULL;
    }

    if (subdomain_prefix != NULL &&
        subdomain_prefix[0] != '\0' &&
        is_valid_hostname_part(subdomain_prefix, 1)) {
        url = build_url(domain, subdomain_prefix);
        if (url != NULL) {
            return url;
        }
    }

    return build_url(domain, NULL);
}

// BEGIN ENTRYPOINT
int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <domain> <subdomain_prefix>\n", argv[0]);
        return 1;
    }

    const char *domain = argv[1];
    const char *subdomain_prefix = argv[2];

    // Get the URL and print the result
    char *url = get_url_to_visit(domain, subdomain_prefix);
    printf("%s", url);

    return 0;
}
