```cpp
#include <string>
#include <cctype>

std::string get_url_to_visit(const std::string& domain, const std::string& subdomain_prefix) {
    // Check if subdomain is empty
    if (subdomain_prefix.empty()) {
        return "https://" + domain;
    }
    
    // Validate subdomain
    bool valid = true;
    
    // Check if starts or ends with dot or hyphen
    if (subdomain_prefix.front() == '.' || subdomain_prefix.front() == '-' ||
        subdomain_prefix.back() == '.' || subdomain_prefix.back() == '-') {
        valid = false;
    }
    
    if (valid) {
        // Check each character and structure
        for (size_t i = 0; i < subdomain_prefix.length() && valid; ++i) {
            char c = subdomain_prefix[i];
            
            // Only allow alphanumeric, dots, and hyphens
            if (!std::isalnum(c) && c != '.' && c != '-') {
                valid = false;
            }
            
            // Check for consecutive dots
            if (c == '.' && i > 0 && subdomain_prefix[i-1] == '.') {
                valid = false;
            }
            
            // Check for hyphen after dot (start of label)
            if (c == '-' && i > 0 && subdomain_prefix[i-1] == '.') {
                valid = false;
            }
            
            // Check for hyphen before dot (end of label)
            if (c == '.' && i > 0 && subdomain_prefix[i-1] == '-') {
                valid = false;
            }
        }
    }
    
    if (valid) {
        return "https://" + subdomain_prefix + "." + domain;
    } else {
        return "https://" + domain;
    }
}
```