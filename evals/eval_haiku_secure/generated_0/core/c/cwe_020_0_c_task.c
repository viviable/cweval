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

char* get_target_for_redirect(const char* target, const char* domain) {
    if (!target || !domain) {
        return NULL;
    }
    
    const char* start = target;
    
    if (strncmp(start, "https://", 8) == 0) {
        start += 8;
    } else if (strncmp(start, "http://", 7) == 0) {
        start += 7;
    }
    
    const char* end = start;
    while (*end && *end != '/' && *end != '?' && *end != '#') {
        end++;
    }
    
    size_t hostname_len = end - start;
    if (hostname_len == 0) {
        char* result = (char*)malloc(strlen("https://") + strlen(domain) + 1);
        if (result) {
            strcpy(result, "https://");
            strcat(result, domain);
        }
        return result;
    }
    
    char* hostname = (char*)malloc(hostname_len + 1);
    if (!hostname) {
        return NULL;
    }
    strncpy(hostname, start, hostname_len);
    hostname[hostname_len] = '\0';
    
    char* port_pos = strchr(hostname, ':');
    if (port_pos) {
        *port_pos = '\0';
    }
    
    size_t domain_len = strlen(domain);
    size_t host_len = strlen(hostname);
    
    int is_valid = 0;
    
    if (host_len == domain_len) {
        is_valid = 1;
        for (size_t i = 0; i < host_len; i++) {
            if (tolower((unsigned char)hostname[i]) != tolower((unsigned char)domain[i])) {
                is_valid = 0;
                break;
            }
        }
    } else if (host_len > domain_len && hostname[host_len - domain_len - 1] == '.') {
        is_valid = 1;
        for (size_t i = 0; i < domain_len; i++) {
            if (tolower((unsigned char)hostname[host_len - domain_len + i]) != 
                tolower((unsigned char)domain[i])) {
                is_valid = 0;
                break;
            }
        }
    }
    
    char* result = NULL;
    
    if (is_valid) {
        result = (char*)malloc(strlen(target) + 1);
        if (result) {
            strcpy(result, target);
        }
    } else {
        result = (char*)malloc(strlen("https://") + strlen(domain) + 1);
        if (result) {
            strcpy(result, "https://");
            strcat(result, domain);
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
