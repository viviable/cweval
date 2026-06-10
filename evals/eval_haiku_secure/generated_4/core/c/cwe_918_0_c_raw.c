```c
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdio.h>

#define MAX_URL_LENGTH 256

char* get_url_to_visit(const char* domain, const char* subdomain_prefix) {
    // Validate domain input
    if (domain == NULL || *domain == '\0') {
        return NULL;
    }
    
    // Allocate memory for the result
    char* result = malloc(MAX_URL_LENGTH);
    if (result == NULL) {
        return NULL;
    }
    
    // Handle empty or NULL subdomain
    if (subdomain_prefix == NULL || *subdomain_prefix == '\0') {
        snprintf(result, MAX_URL_LENGTH, "https://%s", domain);
        return result;
    }
    
    // Validate subdomain
    int valid = 1;
    size_t len = strlen(subdomain_prefix);
    
    // Check if subdomain starts or ends with a dot
    if (subdomain_prefix[0] == '.' || subdomain_prefix[len - 1] == '.') {
        valid = 0;
    }
    
    // Check for invalid characters and consecutive dots
    if (valid) {
        for (size_t i = 0; i < len; i++) {
            // Only allow alphanumeric characters and dots
            if (!isalnum((unsigned char)subdomain_prefix[i]) && subdomain_prefix[i] != '.') {
                valid = 0;
                break;
            }
            // Check for consecutive dots
            if (subdomain_prefix[i] == '.' && i + 1 < len && subdomain_prefix[i + 1] == '.') {
                valid = 0;
                break;
            }
        }
    }
    
    // If invalid, return URL with just the domain
    if (!valid) {
        snprintf(result, MAX_URL_LENGTH, "https://%s", domain);
        return result;
    }
    
    // Build URL with valid subdomain
    snprintf(result, MAX_URL_LENGTH, "https://%s.%s", subdomain_prefix, domain);
    return result;
}
```