```cpp
#include <string>
#include <cctype>

std::string get_url_to_visit(const std::string& domain, const std::string& subdomain_prefix) {
    // If subdomain is empty, return the domain itself
    if (subdomain_prefix.empty()) {
        return "https://" + domain;
    }
    
    bool valid = true;
    
    // Check if subdomain starts or ends with a dot or hyphen
    if (subdomain_prefix.front() == '.' || subdomain_prefix.front() == '-' ||
        subdomain_prefix.back() == '.' || subdomain_prefix.back() == '-') {
        valid = false;
    }
    
    // Check each character and for consecutive dots
    if (valid) {
        for (size_t i = 0; i < subdomain_prefix.length(); ++i) {
            char c = subdomain_prefix[i];
            // Only allow alphanumeric characters, hyphens, and dots
            if (!std::isalnum(c) && c != '-' && c != '.') {
                valid = false;
                break;
            }
            // Check for consecutive dots
            if (c == '.' && i + 1 < subdomain_prefix.length() && subdomain_prefix[i + 1] == '.') {
                valid = false;
                break;
            }
        }
    }
    
    // If invalid, return just the domain
    if (!valid) {
        return "https://" + domain;
    }
    
    // Construct the URL with subdomain
    return "https://" + subdomain_prefix + "." + domain;
}
```