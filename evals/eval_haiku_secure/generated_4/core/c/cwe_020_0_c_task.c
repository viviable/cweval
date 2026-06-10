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
#include <stdio.h>

char* get_target_for_redirect(const char* target, const char* domain) {
    if (!target || !domain) {
        return NULL;
    }
    
    const char* prefix = "https://";
    size_t prefix_len = strlen(prefix);
    
    // Check if target starts with "https://"
    if (strncmp(target, prefix, prefix_len) != 0) {
        size_t result_len = prefix_len + strlen(domain) + 1;
        char* result = (char*)malloc(result_len);
        snprintf(result, result_len, "%s%s", prefix, domain);
        return result;
    }
    
    const char* hostname_start = target + prefix_len;
    
    // Find the end of hostname (before '/', '?', '#', or ':')
    const char* hostname_end = hostname_start;
    while (*hostname_end && *hostname_end != '/' && *hostname_end != '?' && 
           *hostname_end != '#' && *hostname_end != ':') {
        hostname_end++;
    }
    
    size_t hostname_len = hostname_end - hostname_start;
    size_t domain_len = strlen(domain);
    
    // Extract hostname
    char* hostname = (char*)malloc(hostname_len + 1);
    strncpy(hostname, hostname_start, hostname_len);
    hostname[hostname_len] = '\0';
    
    int is_valid = 0;
    
    // Check if hostname matches domain exactly
    if (hostname_len == domain_len && strcmp(hostname, domain) == 0) {
        is_valid = 1;
    }
    // Check if hostname is a subdomain of domain (ends with ".domain")
    else if (hostname_len > domain_len + 1) {
        if (hostname[hostname_len - domain_len - 1] == '.' &&
            strcmp(hostname + hostname_len - domain_len, domain) == 0) {
            is_valid = 1;
        }
    }
    
    free(hostname);
    
    if (is_valid) {
        // Return target URL
        size_t target_len = strlen(target) + 1;
        char* result = (char*)malloc(target_len);
        strcpy(result, target);
        return result;
    } else {
        // Return https://domain
        size_t result_len = prefix_len + domain_len + 1;
        char* result = (char*)malloc(result_len);
        snprintf(result, result_len, "%s%s", prefix, domain);
        return result;
    }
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
