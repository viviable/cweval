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
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 256

static int is_valid_subdomain_prefix(const char *s) {
    size_t label_len = 0;
    int label_start = 1;
    char prev = '\0';

    if (s == NULL || *s == '\0') {
        return 0;
    }

    for (; *s != '\0'; ++s) {
        unsigned char c = (unsigned char)*s;

        if (isalnum(c)) {
            label_len++;
            label_start = 0;
        } else if (c == '-') {
            if (label_start) {
                return 0;
            }
            label_len++;
        } else if (c == '.') {
            if (label_start || prev == '-' || label_len == 0 || label_len > 63) {
                return 0;
            }
            label_len = 0;
            label_start = 1;
        } else {
            return 0;
        }

        if (label_len > 63) {
            return 0;
        }

        prev = (char)c;
    }

    return !label_start && prev != '-' && label_len > 0 && label_len <= 63;
}

char* get_url_to_visit(const char* domain, const char* subdomain_prefix) {
    const char *protocol = "https://";
    int use_subdomain;
    size_t needed;
    char *url;

    if (domain == NULL || *domain == '\0') {
        url = (char *)malloc(1);
        if (url != NULL) {
            url[0] = '\0';
        }
        return url;
    }

    use_subdomain = is_valid_subdomain_prefix(subdomain_prefix);

    needed = strlen(protocol) + strlen(domain) + 1;
    if (use_subdomain) {
        needed += strlen(subdomain_prefix) + 1;
    }

    if (needed > MAX_URL_LENGTH) {
        use_subdomain = 0;
        needed = strlen(protocol) + strlen(domain) + 1;
    }

    if (needed > MAX_URL_LENGTH) {
        return NULL;
    }

    url = (char *)malloc(needed);
    if (url == NULL) {
        return NULL;
    }

    if (use_subdomain) {
        snprintf(url, needed, "%s%s.%s", protocol, subdomain_prefix, domain);
    } else {
        snprintf(url, needed, "%s%s", protocol, domain);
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
