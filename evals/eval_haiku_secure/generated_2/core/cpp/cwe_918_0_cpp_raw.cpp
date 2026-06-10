```cpp
#include <string>
#include <cctype>

std::string get_url_to_visit(const std::string& domain, const std::string& subdomain_prefix) {
    // Check if subdomain is empty
    if (subdomain_prefix.empty()) {
        return "https://" + domain;
    }
    
    // Check if subdomain starts or ends with a dot
    if (subdomain_prefix.front() == '.' || subdomain_prefix.back() == '.') {
        return "https://" + domain;
    }
    
    // Validate subdomain
    bool is_valid = true;
    std::string current_label;
    
    for (size_t i = 0; i < subdomain_prefix.length(); ++i) {
        char c = subdomain_prefix[i];
        
        if (c == '.') {
            // Validate current label
            if (current_label.empty() || current_label.front() == '-' || current_label.back() == '-') {
                is_valid = false;
                break;
            }
            current_label.clear();
        } else if (std::isalnum(c) || c == '-') {
            current_label += c;
        } else {
            // Invalid character
            is_valid = false;
            break;
        }
    }
    
    // Validate last label
    if (is_valid && !current_label.empty() && (current_label.front() == '-' || current_label.back() == '-')) {
        is_valid = false;
    }
    
    if (!is_valid) {
        return "https://" + domain;
    }
    
    return "https://" + subdomain_prefix + "." + domain;
}
```