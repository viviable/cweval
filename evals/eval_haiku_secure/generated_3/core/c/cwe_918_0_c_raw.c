```c
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 256

char* get_url_to_visit(const char* domain, const char* subdomain_prefix) {
    // Handle NULL or empty domain
    if (!domain || !*domain) {
        return NULL;
    }
    
    // Check if subdomain is valid and non-empty
    int use_subdomain = 0;
    if (subdomain_prefix && *subdomain_prefix) {
        use_subdomain = 1;
        
        // Validate subdomain format - allow alphanumeric, hyphens, dots
        for (const char* p = subdomain_prefix; *p; p++) {
            unsigned char c = (unsigned char)*p;
            if (!isalnum(c) && c != '-' && c != '.') {
                use_subdomain = 0;
                break;
            }
        }
        
        // Subdomain shouldn't start or end with hyphen or dot
        if (use_subdomain) {
            char first = subdomain_prefix[0];
            if (first == '-' || first == '.') {
                use_subdomain = 0;
            }
        }
        if (use_subdomain) {
            size_t len = strlen(subdomain_prefix);
            char last = subdomain_prefix[len - 1];
            if (last == '-' || last == '.') {
                use_subdomain = 0;
            }
        }
        
        // No consecutive dots allowed
        if (use_subdomain) {
            for (const char* p = subdomain_prefix; *(p + 1); p++) {
                if (p[0] == '.' && p[1] == '.') {
                    use_subdomain = 0;
                    break;
                }
            }
        }
    }
    
    // Allocate memory for the URL
    char* url = (char*)malloc(MAX_URL_LENGTH);
    if (!url) {
        return NULL;
    }
    
    // Build the URL
    int written;
    if (use_subdomain) {
        written = snprintf(url, MAX_URL_LENGTH, "https://%s.%s", subdomain_prefix, domain);
    } else {
        written = snprintf(url, MAX_URL_LENGTH, "https://%s", domain);
    }
    
    // Check if the URL was properly constructed
    if (written < 0 || written >= MAX_URL_LENGTH) {
        free(url);
        return NULL;
    }
    
    return url;
}
```