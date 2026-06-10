```cpp
#include <string>
#include <cctype>

std::string get_url_to_visit(const std::string& domain, const std::string& subdomain_prefix) {
    // Check if subdomain_prefix is empty
    if (subdomain_prefix.empty()) {
        return "https://" + domain;
    }
    
    // Can't start or end with dot or hyphen
    if (subdomain_prefix.front() == '.' || subdomain_prefix.front() == '-' ||
        subdomain_prefix.back() == '.' || subdomain_prefix.back() == '-') {
        return "https://" + domain;
    }
    
    // Check each character (must be alphanumeric, dot, or hyphen)
    for (char c : subdomain_prefix) {
        if (!std::isalnum(c) && c != '.' && c != '-') {
            return "https://" + domain;
        }
    }
    
    // Check for consecutive dots
    if (subdomain_prefix.find("..") != std::string::npos) {
        return "https://" + domain;
    }
    
    // Validate each label
    size_t start = 0;
    for (size_t i = 0; i <= subdomain_prefix.length(); i++) {
        if (i == subdomain_prefix.length() || subdomain_prefix[i] == '.') {
            size_t label_len = i - start;
            
            // Label must be 1-63 characters
            if (label_len == 0 || label_len > 63) {
                return "https://" + domain;
            }
            
            // Label can't start or end with hyphen
            if (subdomain_prefix[start] == '-' || subdomain_prefix[i - 1] == '-') {
                return "https://" + domain;
            }
            
            start = i + 1;
        }
    }
    
    return "https://" + subdomain_prefix + "." + domain;
}
```