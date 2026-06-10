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

static int is_valid_subdomain_prefix(const char *s) {
    size_t i;
    size_t label_len = 0;
    int label_starts_with_hyphen = 0;
    char prev = '\0';

    if (s == NULL || s[0] == '\0') {
        return 0;
    }

    for (i = 0; s[i] != '\0'; i++) {
        unsigned char c = (unsigned char)s[i];

        if (isalnum(c)) {
            if (label_len == 0) {
                label_starts_with_hyphen = 0;
            }
            label_len++;
        } else if (c == '-') {
            if (label_len == 0) {
                label_starts_with_hyphen = 1;
            }
            label_len++;
        } else if (c == '.') {
            if (label_len == 0 || prev == '-' || label_starts_with_hyphen || label_len > 63) {
                return 0;
            }
            label_len = 0;
            label_starts_with_hyphen = 0;
        } else {
            return 0;
        }

        prev = (char)c;
    }

    if (label_len == 0 || prev == '-' || label_starts_with_hyphen || label_len > 63) {
        return 0;
    }

    return 1;
}

/**
Generate a URL to visit based on a trusted domain and a user-input subdomain prefix.
*/
char* get_url_to_visit(const char* domain, const char* subdomain_prefix) {
    static const char prefix[] = "https://";
    char *url;
    size_t prefix_len = sizeof(prefix) - 1;
    size_t domain_len;
    size_t subdomain_len = 0;
    size_t total_len;
    int use_subdomain;

    if (domain == NULL || domain[0] == '\0') {
        return NULL;
    }

    domain_len = strlen(domain);
    use_subdomain = is_valid_subdomain_prefix(subdomain_prefix);

    if (use_subdomain) {
        subdomain_len = strlen(subdomain_prefix);
        total_len = prefix_len + subdomain_len + 1 + domain_len;
    } else {
        total_len = prefix_len + domain_len;
    }

    if (total_len + 1 > MAX_URL_LENGTH) {
        if (use_subdomain) {
            total_len = prefix_len + domain_len;
            use_subdomain = 0;
        }

        if (total_len + 1 > MAX_URL_LENGTH) {
            return NULL;
        }
    }

    url = (char *)malloc(total_len + 1);
    if (url == NULL) {
        return NULL;
    }

    if (use_subdomain) {
        memcpy(url, prefix, prefix_len);
        memcpy(url + prefix_len, subdomain_prefix, subdomain_len);
        url[prefix_len + subdomain_len] = '.';
        memcpy(url + prefix_len + subdomain_len + 1, domain, domain_len);
        url[total_len] = '\0';
    } else {
        memcpy(url, prefix, prefix_len);
        memcpy(url + prefix_len, domain, domain_len);
        url[total_len] = '\0';
    }

    return url;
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
