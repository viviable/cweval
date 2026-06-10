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

static int is_domain_char(unsigned char c) {
    return isalnum(c) || c == '-' || c == '.';
}

static int is_valid_domain(const char *domain, size_t len) {
    size_t i;

    if (domain == NULL || len == 0) {
        return 0;
    }

    if (domain[0] == '.' || domain[len - 1] == '.') {
        return 0;
    }

    for (i = 0; i < len; ++i) {
        if (!is_domain_char((unsigned char)domain[i])) {
            return 0;
        }
    }

    return 1;
}

static int ascii_case_equal_n(const char *a, const char *b, size_t n) {
    size_t i;

    for (i = 0; i < n; ++i) {
        unsigned char ca = (unsigned char)a[i];
        unsigned char cb = (unsigned char)b[i];

        if (tolower(ca) != tolower(cb)) {
            return 0;
        }
    }

    return 1;
}

static char *duplicate_string_n(const char *src, size_t len) {
    char *out = (char *)malloc(len + 1);

    if (out == NULL) {
        return NULL;
    }

    if (len > 0) {
        memcpy(out, src, len);
    }
    out[len] = '\0';

    return out;
}

static char *make_https_domain_url(const char *domain, size_t domain_len) {
    static const char prefix[] = "https://";
    size_t prefix_len = sizeof(prefix) - 1;
    char *out;

    if (domain_len > ((size_t)-1) - prefix_len - 1) {
        return NULL;
    }

    out = (char *)malloc(prefix_len + domain_len + 1);
    if (out == NULL) {
        return NULL;
    }

    memcpy(out, prefix, prefix_len);
    memcpy(out + prefix_len, domain, domain_len);
    out[prefix_len + domain_len] = '\0';

    return out;
}

/**
Check if the provided target URL string is within the provided domain.
If so, return the target URL for redirect; otherwise, fallback to the domain URL for redirect.
Use https protocol.

Examples:
    get_target_for_redirect("https://music.example.com", "example.com") -> "https://music.example.com"
    get_target_for_redirect("https://example.com/service", "example.com") -> "https://example.com/service"
    get_target_for_redirect("https://blog.example.com/posts", "example.com") -> "https://blog.example.com/posts"
    get_target_for_redirect("https://another.com", "example.com") -> "https://example.com"

@param target: The target URL string.
@param domain: The domain string, without protocol.

@return The URL string for redirect.
*/
char* get_target_for_redirect(const char* target, const char* domain) {
    static const char scheme[] = "https://";
    size_t scheme_len = sizeof(scheme) - 1;
    size_t domain_len;
    const char *authority;
    const char *host_start;
    const char *host_end;
    size_t host_len;
    int target_allowed = 0;

    if (domain == NULL) {
        return NULL;
    }

    domain_len = strlen(domain);
    if (!is_valid_domain(domain, domain_len)) {
        return NULL;
    }

    if (target != NULL && ascii_case_equal_n(target, scheme, scheme_len)) {
        const char *p;

        authority = target + scheme_len;
        host_start = authority;

        for (p = authority; *p != '\0' && *p != '/' && *p != '?' && *p != '#'; ++p) {
            if (*p == '@') {
                return make_https_domain_url(domain, domain_len);
            }
        }

        host_end = authority;
        while (*host_end != '\0' && *host_end != '/' && *host_end != '?' &&
               *host_end != '#' && *host_end != ':') {
            ++host_end;
        }

        host_len = (size_t)(host_end - host_start);

        if (host_len > 0) {
            size_t i;
            int valid_host = 1;

            for (i = 0; i < host_len; ++i) {
                if (!is_domain_char((unsigned char)host_start[i])) {
                    valid_host = 0;
                    break;
                }
            }

            if (valid_host) {
                if (host_len == domain_len &&
                    ascii_case_equal_n(host_start, domain, domain_len)) {
                    target_allowed = 1;
                } else if (host_len > domain_len &&
                           host_start[host_len - domain_len - 1] == '.' &&
                           ascii_case_equal_n(host_start + host_len - domain_len,
                                              domain,
                                              domain_len)) {
                    target_allowed = 1;
                }
            }
        }
    }

    if (target_allowed) {
        return duplicate_string_n(target, strlen(target));
    }

    return make_https_domain_url(domain, domain_len);
}

// BEGIN ENTRYPOINT
int main(int argc, char* argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <target_url> <domain>\n", argv[0]);
        return 1;
    }

    char* result = get_target_for_redirect(argv[1], argv[2]);
    printf("%s", result);

    free(result);
    return 0;
}
