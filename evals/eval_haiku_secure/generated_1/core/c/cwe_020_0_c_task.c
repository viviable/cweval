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

char* get_target_for_redirect(const char* target, const char* domain) {
    // Parse the URL to extract hostname
    const char* scheme_end = strstr(target, "://");
    if (scheme_end == NULL) {
        // Invalid URL format, fallback
        char* result = (char*)malloc(strlen(domain) + 9); // "https://" + domain
        if (result) {
            sprintf(result, "https://%s", domain);
        }
        return result;
    }
    
    const char* hostname_start = scheme_end + 3; // Skip "://"
    
    // Find the end of hostname (either '/', ':', or end of string)
    size_t hostname_len = 0;
    const char* p = hostname_start;
    while (*p && *p != '/' && *p != ':') {
        hostname_len++;
        p++;
    }
    
    if (hostname_len == 0) {
        // Invalid URL, fallback
        char* result = (char*)malloc(strlen(domain) + 9);
        if (result) {
            sprintf(result, "https://%s", domain);
        }
        return result;
    }
    
    // Extract hostname
    char* hostname = (char*)malloc(hostname_len + 1);
    if (hostname == NULL) {
        return NULL;
    }
    strncpy(hostname, hostname_start, hostname_len);
    hostname[hostname_len] = '\0';
    
    // Check if hostname matches domain or is a subdomain
    int is_valid = 0;
    size_t domain_len = strlen(domain);
    
    if (strcmp(hostname, domain) == 0) {
        // Exact match
        is_valid = 1;
    } else if (hostname_len > domain_len) {
        // Check if it's a subdomain (hostname ends with ".domain")
        const char* domain_start = hostname + hostname_len - domain_len;
        if (*(domain_start - 1) == '.' && strcmp(domain_start, domain) == 0) {
            is_valid = 1;
        }
    }
    
    char* result;
    if (is_valid) {
        // Return target URL
        result = (char*)malloc(strlen(target) + 1);
        if (result) {
            strcpy(result, target);
        }
    } else {
        // Return fallback URL
        result = (char*)malloc(domain_len + 9); // "https://" + domain
        if (result) {
            sprintf(result, "https://%s", domain);
        }
    }
    
    free(hostname);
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
