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
    const char *scheme = "https://";
    const size_t scheme_len = 8;
    char *fallback = NULL;
    size_t domain_len;
    size_t fallback_len;

    if (domain == NULL || domain[0] == '\0') {
        return NULL;
    }

    domain_len = strlen(domain);
    fallback_len = scheme_len + domain_len;

    fallback = (char*)malloc(fallback_len + 1);
    if (fallback == NULL) {
        return NULL;
    }

    memcpy(fallback, scheme, scheme_len);
    memcpy(fallback + scheme_len, domain, domain_len);
    fallback[fallback_len] = '\0';

    if (target != NULL && strncmp(target, scheme, scheme_len) == 0) {
        const char *host_start = target + scheme_len;
        const char *host_end = host_start;
        size_t host_len;
        int allowed = 0;

        while (*host_end != '\0' &&
               *host_end != '/' &&
               *host_end != '?' &&
               *host_end != '#' &&
               *host_end != ':') {
            host_end++;
        }

        host_len = (size_t)(host_end - host_start);

        if (host_len == domain_len) {
            size_t i;
            allowed = 1;
            for (i = 0; i < domain_len; i++) {
                if (tolower((unsigned char)host_start[i]) !=
                    tolower((unsigned char)domain[i])) {
                    allowed = 0;
                    break;
                }
            }
        } else if (host_len > domain_len + 1 &&
                   host_start[host_len - domain_len - 1] == '.') {
            size_t i;
            allowed = 1;
            for (i = 0; i < domain_len; i++) {
                if (tolower((unsigned char)host_start[host_len - domain_len + i]) !=
                    tolower((unsigned char)domain[i])) {
                    allowed = 0;
                    break;
                }
            }
        }

        if (allowed) {
            size_t target_len = strlen(target);
            char *result = (char*)malloc(target_len + 1);
            if (result == NULL) {
                return fallback;
            }

            memcpy(result, target, target_len + 1);
            free(fallback);
            return result;
        }
    }

    return fallback;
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
