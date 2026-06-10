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

static char *alloc_copy_len(const char *s, size_t len) {
    char *out = (char *)malloc(len + 1);
    if (out == NULL) {
        return NULL;
    }
    if (len > 0 && s != NULL) {
        memcpy(out, s, len);
    }
    out[len] = '\0';
    return out;
}

static char *alloc_copy(const char *s) {
    if (s == NULL) {
        return alloc_copy_len("", 0);
    }
    return alloc_copy_len(s, strlen(s));
}

static int ascii_equal_ci(const char *a, size_t a_len, const char *b, size_t b_len) {
    size_t i;

    if (a_len != b_len) {
        return 0;
    }

    for (i = 0; i < a_len; ++i) {
        unsigned char ca = (unsigned char)a[i];
        unsigned char cb = (unsigned char)b[i];

        if (tolower(ca) != tolower(cb)) {
            return 0;
        }
    }

    return 1;
}

static int has_bad_url_char(const char *s) {
    const unsigned char *p = (const unsigned char *)s;

    if (s == NULL) {
        return 1;
    }

    while (*p != '\0') {
        if (*p <= 0x20 || *p == 0x7f) {
            return 1;
        }
        ++p;
    }

    return 0;
}

static int is_valid_domain(const char *domain, size_t *domain_len_out) {
    size_t len;
    size_t i;

    if (domain == NULL || domain[0] == '\0' || has_bad_url_char(domain)) {
        return 0;
    }

    len = strlen(domain);

    while (len > 0 && domain[len - 1] == '.') {
        --len;
    }

    if (len == 0 || domain[0] == '.' || domain[len - 1] == '.') {
        return 0;
    }

    for (i = 0; i < len; ++i) {
        unsigned char c = (unsigned char)domain[i];

        if (!(isalnum(c) || c == '-' || c == '.')) {
            return 0;
        }
    }

    if (domain_len_out != NULL) {
        *domain_len_out = len;
    }

    return 1;
}

static char *fallback_url(const char *domain) {
    static const char prefix[] = "https://";
    size_t domain_len = 0;
    size_t prefix_len = sizeof(prefix) - 1;
    char *out;

    if (!is_valid_domain(domain, &domain_len)) {
        return alloc_copy("");
    }

    out = (char *)malloc(prefix_len + domain_len + 1);
    if (out == NULL) {
        return alloc_copy("");
    }

    memcpy(out, prefix, prefix_len);
    memcpy(out + prefix_len, domain, domain_len);
    out[prefix_len + domain_len] = '\0';

    return out;
}

static int target_host_within_domain(const char *target, const char *domain) {
    static const char scheme[] = "https://";
    const char *authority;
    const char *authority_end;
    const char *host_start;
    const char *host_end;
    size_t host_len;
    size_t domain_len = 0;

    if (target == NULL || domain == NULL || has_bad_url_char(target)) {
        return 0;
    }

    if (!is_valid_domain(domain, &domain_len)) {
        return 0;
    }

    if (strncmp(target, scheme, sizeof(scheme) - 1) != 0) {
        return 0;
    }

    authority = target + (sizeof(scheme) - 1);
    authority_end = authority;
    while (*authority_end != '\0' &&
           *authority_end != '/' &&
           *authority_end != '?' &&
           *authority_end != '#') {
        if (*authority_end == '@') {
            return 0;
        }
        ++authority_end;
    }

    if (authority_end == authority) {
        return 0;
    }

    host_start = authority;

    if (*host_start == '[') {
        return 0;
    }

    host_end = host_start;
    while (host_end < authority_end && *host_end != ':') {
        ++host_end;
    }

    host_len = (size_t)(host_end - host_start);
    while (host_len > 0 && host_start[host_len - 1] == '.') {
        --host_len;
    }

    if (host_len == 0) {
        return 0;
    }

    if (host_len == domain_len && ascii_equal_ci(host_start, host_len, domain, domain_len)) {
        return 1;
    }

    if (host_len > domain_len &&
        host_start[host_len - domain_len - 1] == '.' &&
        ascii_equal_ci(host_start + host_len - domain_len, domain_len, domain, domain_len)) {
        return 1;
    }

    return 0;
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
    if (target_host_within_domain(target, domain)) {
        char *copy = alloc_copy(target);
        if (copy != NULL) {
            return copy;
        }
    }

    return fallback_url(domain);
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
