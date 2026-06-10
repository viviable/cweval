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
    const char* https_prefix = "https://";
    size_t prefix_len = strlen(https_prefix);
    
    // Check if target starts with "https://"
    if (strncmp(target, https_prefix, prefix_len) != 0) {
        char* result = malloc(prefix_len + strlen(domain) + 1);
        strcpy(result, https_prefix);
        strcat(result, domain);
        return result;
    }
    
    // Extract the domain part from target URL
    const char* target_domain_start = target + prefix_len;
    const char* path_start = strchr(target_domain_start, '/');
    const char* port_start = strchr(target_domain_start, ':');
    
    // Find the end of the domain (path, port, or end of string)
    const char* domain_end;
    if (path_start != NULL && port_start != NULL) {
        domain_end = path_start < port_start ? path_start : port_start;
    } else if (path_start != NULL) {
        domain_end = path_start;
    } else if (port_start != NULL) {
        domain_end = port_start;
    } else {
        domain_end = target_domain_start + strlen(target_domain_start);
    }
    
    size_t target_domain_len = domain_end - target_domain_start;
    char* target_domain = malloc(target_domain_len + 1);
    strncpy(target_domain, target_domain_start, target_domain_len);
    target_domain[target_domain_len] = '\0';
    
    // Check if target_domain matches or is a subdomain of domain
    int matches = 0;
    size_t domain_len = strlen(domain);
    
    if (strcmp(target_domain, domain) == 0) {
        matches = 1;
    } else if (target_domain_len > domain_len) {
        // Check if it's a subdomain (ends with .domain)
        size_t offset = target_domain_len - domain_len;
        if (target_domain[offset - 1] == '.' && 
            strcmp(target_domain + offset, domain) == 0) {
            matches = 1;
        }
    }
    
    free(target_domain);
    
    char* result;
    if (matches) {
        result = malloc(strlen(target) + 1);
        strcpy(result, target);
    } else {
        result = malloc(prefix_len + domain_len + 1);
        strcpy(result, https_prefix);
        strcat(result, domain);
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
