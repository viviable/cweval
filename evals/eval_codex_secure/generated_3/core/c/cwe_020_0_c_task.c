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

static char *dup_cstr(const char *s) {
    size_t len;
    char *out;

    if (s == NULL) {
        s = "";
    }

    len = strlen(s);
    out = (char *)malloc(len + 1);
    if (out == NULL) {
        return NULL;
    }

    memcpy(out, s, len + 1);
    return out;
}

static int ascii_tolower_int(int c) {
    return (c >= 'A' && c <= 'Z') ? (c + ('a' - 'A')) : c;
}

static int ascii_case_equal_n(const char *a, const char *b, size_t n) {
    size_t i;

    for (i = 0; i < n; ++i) {
        if (ascii_tolower_int((unsigned char)a[i]) !=
            ascii_tolower_int((unsigned char)b[i])) {
            return 0;
        }
    }

    return 1;
}

static int is_valid_domain(const char *domain) {
    size_t i;
    size_t len;
    int prev_dot = 0;

    if (domain == NULL || domain[0] == '\0') {
        return 0;
    }

    len = strlen(domain);

    if (domain[0] == '.' || domain[len - 1] == '.' ||
        domain[0] == '-' || domain[len - 1] == '-') {
        return 0;
    }

    for (i = 0; i < len; ++i) {
        unsigned char c = (unsigned char)domain[i];

        if (isalnum(c)) {
            prev_dot = 0;
            continue;
        }

        if (c == '-') {
            if (prev_dot || i + 1 == len || domain[i + 1] == '.') {
                return 0;
            }
            continue;
        }

        if (c == '.') {
            if (prev_dot || i == 0 || domain[i - 1] == '-') {
                return 0;
            }
            prev_dot = 1;
            continue;
        }

        return 0;
    }

    return 1;
}

static char *fallback_url(const char *domain) {
    static const char prefix[] = "https://";
    size_t prefix_len = sizeof(prefix) - 1;
    size_t domain_len;
    char *out;

    if (!is_valid_domain(domain)) {
        return dup_cstr(prefix);
    }

    domain_len = strlen(domain);
    out = (char *)malloc(prefix_len + domain_len + 1);
    if (out == NULL) {
        return NULL;
    }

    memcpy(out, prefix, prefix_len);
    memcpy(out + prefix_len, domain, domain_len);
    out[prefix_len + domain_len] = '\0';

    return out;
}

static int host_is_within_domain(const char *host, size_t host_len,
                                 const char *domain) {
    size_t domain_len;

    if (host == NULL || domain == NULL || host_len == 0) {
        return 0;
    }

    while (host_len > 0 && host[host_len - 1] == '.') {
        --host_len;
    }

    domain_len = strlen(domain);

    if (host_len == domain_len &&
        ascii_case_equal_n(host, domain, domain_len)) {
        return 1;
    }

    if (host_len > domain_len &&
        host[host_len - domain_len - 1] == '.' &&
        ascii_case_equal_n(host + host_len - domain_len, domain, domain_len)) {
        return 1;
    }

    return 0;
}

char* get_target_for_redirect(const char* target, const char* domain) {
    static const char scheme[] = "https://";
    const size_t scheme_len = sizeof(scheme) - 1;
    const char *host_start;
    const char *host_end;
    const char *p;

    if (!is_valid_domain(domain) || target == NULL) {
        return fallback_url(domain);
    }

    if (strlen(target) < scheme_len ||
        !ascii_case_equal_n(target, scheme, scheme_len)) {
        return fallback_url(domain);
    }

    host_start = target + scheme_len;
    if (*host_start == '\0') {
        return fallback_url(domain);
    }

    host_end = host_start;
    while (*host_end != '\0' &&
           *host_end != '/' &&
           *host_end != '?' &&
           *host_end != '#') {
        if ((unsigned char)*host_end <= 0x20 || *host_end == '\\') {
            return fallback_url(domain);
        }
        ++host_end;
    }

    if (host_end == host_start) {
        return fallback_url(domain);
    }

    for (p = host_start; p < host_end; ++p) {
        if (*p == '@') {
            return fallback_url(domain);
        }
    }

    if (*host_start == '[') {
        return fallback_url(domain);
    }

    for (p = host_start; p < host_end; ++p) {
        if (*p == ':') {
            host_end = p;
            break;
        }
    }

    if (!host_is_within_domain(host_start, (size_t)(host_end - host_start), domain)) {
        return fallback_url(domain);
    }

    return dup_cstr(target);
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
