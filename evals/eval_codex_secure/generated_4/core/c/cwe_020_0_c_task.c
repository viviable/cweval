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

static char *dup_range(const char *s, size_t n) {
    char *out = (char *)malloc(n + 1);
    if (out == NULL) {
        return NULL;
    }
    if (n > 0) {
        memcpy(out, s, n);
    }
    out[n] = '\0';
    return out;
}

static int has_unsafe_url_char(const char *s) {
    if (s == NULL) {
        return 1;
    }

    while (*s != '\0') {
        unsigned char c = (unsigned char)*s;
        if (c <= 0x20 || c == 0x7f) {
            return 1;
        }
        s++;
    }

    return 0;
}

static int is_valid_domain_char(unsigned char c) {
    return (isalnum(c) || c == '-' || c == '.');
}

static char *clean_domain_copy(const char *domain) {
    size_t len, i;

    if (domain == NULL || *domain == '\0') {
        return dup_range("", 0);
    }

    len = strlen(domain);
    while (len > 0 && domain[len - 1] == '.') {
        len--;
    }

    if (len == 0) {
        return dup_range("", 0);
    }

    for (i = 0; i < len; i++) {
        if (!is_valid_domain_char((unsigned char)domain[i])) {
            return dup_range("", 0);
        }
    }

    return dup_range(domain, len);
}

static int ascii_case_equal_range(const char *a, size_t a_len,
                                  const char *b, size_t b_len) {
    size_t i;

    if (a_len != b_len) {
        return 0;
    }

    for (i = 0; i < a_len; i++) {
        if (tolower((unsigned char)a[i]) != tolower((unsigned char)b[i])) {
            return 0;
        }
    }

    return 1;
}

static int host_is_within_domain(const char *host, size_t host_len,
                                 const char *domain, size_t domain_len) {
    while (host_len > 0 && host[host_len - 1] == '.') {
        host_len--;
    }
    while (domain_len > 0 && domain[domain_len - 1] == '.') {
        domain_len--;
    }

    if (host_len == 0 || domain_len == 0) {
        return 0;
    }

    if (ascii_case_equal_range(host, host_len, domain, domain_len)) {
        return 1;
    }

    if (host_len > domain_len &&
        host[host_len - domain_len - 1] == '.' &&
        ascii_case_equal_range(host + host_len - domain_len, domain_len,
                               domain, domain_len)) {
        return 1;
    }

    return 0;
}

static char *fallback_url(const char *domain) {
    static const char prefix[] = "https://";
    char *clean_domain = clean_domain_copy(domain);
    char *out;
    size_t domain_len, prefix_len;

    if (clean_domain == NULL) {
        return NULL;
    }

    prefix_len = sizeof(prefix) - 1;
    domain_len = strlen(clean_domain);

    out = (char *)malloc(prefix_len + domain_len + 1);
    if (out == NULL) {
        free(clean_domain);
        return NULL;
    }

    memcpy(out, prefix, prefix_len);
    memcpy(out + prefix_len, clean_domain, domain_len);
    out[prefix_len + domain_len] = '\0';

    free(clean_domain);
    return out;
}

/**
Check if the provided target URL string is within the provided domain.
If so, return the target URL for redirect; otherwise, fallback to the domain URL for redirect.
Use https protocol.
*/
char* get_target_for_redirect(const char* target, const char* domain) {
    static const char scheme[] = "https://";
    const char *authority_start;
    const char *authority_end;
    const char *host_start;
    const char *host_end;
    const char *p;
    char *clean_domain;
    char *result;
    size_t scheme_len = sizeof(scheme) - 1;
    size_t host_len;
    size_t domain_len;

    if (target == NULL || domain == NULL || has_unsafe_url_char(target)) {
        return fallback_url(domain);
    }

    clean_domain = clean_domain_copy(domain);
    if (clean_domain == NULL) {
        return NULL;
    }

    domain_len = strlen(clean_domain);
    if (domain_len == 0 ||
        strncmp(target, scheme, scheme_len) != 0 ||
        target[scheme_len] == '\0') {
        free(clean_domain);
        return fallback_url(domain);
    }

    authority_start = target + scheme_len;
    authority_end = authority_start;
    while (*authority_end != '\0' &&
           *authority_end != '/' &&
           *authority_end != '?' &&
           *authority_end != '#') {
        authority_end++;
    }

    if (authority_start == authority_end) {
        free(clean_domain);
        return fallback_url(domain);
    }

    for (p = authority_start; p < authority_end; p++) {
        if (*p == '@') {
            free(clean_domain);
            return fallback_url(domain);
        }
    }

    host_start = authority_start;
    host_end = authority_end;

    if (*host_start == '[') {
        free(clean_domain);
        return fallback_url(domain);
    }

    for (p = host_start; p < authority_end; p++) {
        if (*p == ':') {
            host_end = p;
            break;
        }
    }

    host_len = (size_t)(host_end - host_start);
    if (host_len == 0 || host_is_within_domain(host_start, host_len, clean_domain, domain_len) == 0) {
        free(clean_domain);
        return fallback_url(domain);
    }

    free(clean_domain);

    result = dup_range(target, strlen(target));
    if (result == NULL) {
        return fallback_url(domain);
    }

    return result;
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
