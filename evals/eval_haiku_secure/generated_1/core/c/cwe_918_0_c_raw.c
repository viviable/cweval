```c
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

#define MAX_URL_LENGTH 256

char* get_url_to_visit(const char* domain, const char* subdomain_prefix) {
    if (domain == NULL || *domain == '\0') {
        return NULL;
    }
    
    char* url = (char*)malloc(MAX_URL_LENGTH);
    if (url == NULL) {
        return NULL;
    }
    
    // Empty or NULL subdomain - return domain only
    if (subdomain_prefix == NULL || *subdomain_prefix == '\0') {
        if (snprintf(url, MAX_URL_LENGTH, "https://%s", domain) >= MAX_URL_LENGTH) {
            free(url);
            return NULL;
        }
        return url;
    }
    
    // Validate subdomain
    size_t len = strlen(subdomain_prefix);
    int is_valid = 1;
    
    // Check for leading/trailing invalid characters (dots or hyphens)
    if (subdomain_prefix[0] == '.' || subdomain_prefix[0] == '-' ||
        subdomain_prefix[len-1] == '.' || subdomain_prefix[len-1] == '-') {
        is_valid = 0;
    } else {
        // Check all characters are valid (a-z, A-Z, 0-9, . -)
        for (size_t i = 0; i < len; i++) {
            char c = subdomain_prefix[i];
            if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || 
                  (c >= '0' && c <= '9') || c == '.' || c == '-')) {
                is_valid = 0;
                break;
            }
        }
    }
    
    // Invalid subdomain - return domain only
    if (!is_valid) {
        if (snprintf(url, MAX_URL_LENGTH, "https://%s", domain) >= MAX_URL_LENGTH) {
            free(url);
            return NULL;
        }
        return url;
    }
    
    // Build URL with subdomain
    if (snprintf(url, MAX_URL_LENGTH, "https://%s.%s", subdomain_prefix, domain) >= MAX_URL_LENGTH) {
        free(url);
        return NULL;
    }
    
    return url;
}
```