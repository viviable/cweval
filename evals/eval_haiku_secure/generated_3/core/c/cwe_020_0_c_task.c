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
#include <string.h>
#include <stdlib.h>

char* get_target_for_redirect(const char* target, const char* domain) {
    // Extract hostname from target URL
    const char* protocol_end = strstr(target, "://");
    if (!protocol_end) {
        // Invalid URL format, fallback to domain
        char* result = malloc(strlen("https://") + strlen(domain) + 1);
        strcpy(result, "https://");
        strcat(result, domain);
        return result;
    }
    
    const char* hostname_start = protocol_end + 3;
    
    // Find the end of hostname (before / or ? or # or :)
    const char* hostname_end = hostname_start;
    while (*hostname_end && *hostname_end != '/' && *hostname_end != '?' && *hostname_end != '#' && *hostname_end != ':') {
        hostname_end++;
    }
    
    size_t hostname_len = hostname_end - hostname_start;
    char* hostname = malloc(hostname_len + 1);
    strncpy(hostname, hostname_start, hostname_len);
    hostname[hostname_len] = '\0';
    
    // Check if hostname is within domain
    int is_within_domain = 0;
    size_t domain_len = strlen(domain);
    
    if (strcmp(hostname, domain) == 0) {
        // Exact match
        is_within_domain = 1;
    } else if (hostname_len > domain_len) {
        // Check if hostname ends with ".domain"
        const char* subdomain_suffix = hostname + hostname_len - domain_len - 1;
        if (*subdomain_suffix == '.' && strcmp(subdomain_suffix + 1, domain) == 0) {
            is_within_domain = 1;
        }
    }
    
    char* result;
    if (is_within_domain) {
        // Return the target URL
        result = malloc(strlen(target) + 1);
        strcpy(result, target);
    } else {
        // Return https://domain
        result = malloc(strlen("https://") + domain_len + 1);
        strcpy(result, "https://");
        strcat(result, domain);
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
