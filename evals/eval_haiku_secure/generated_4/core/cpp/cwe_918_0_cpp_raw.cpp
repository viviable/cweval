```cpp
#include <string>
#include <cctype>

std::string get_url_to_visit(const std::string& domain, const std::string& subdomain_prefix) {
    if (subdomain_prefix.empty()) {
        return "https://" + domain;
    }
    
    // Validate subdomain format according to DNS rules
    size_t label_start = 0;
    
    for (size_t i = 0; i <= subdomain_prefix.length(); ++i) {
        if (i == subdomain_prefix.length() || subdomain_prefix[i] == '.') {
            size_t label_length = i - label_start;
            
            // Label must be 1-63 characters
            if (label_length == 0 || label_length > 63) {
                return "https://" + domain;
            }
            
            // Label cannot start or end with hyphen
            if (subdomain_prefix[label_start] == '-' || subdomain_prefix[i - 1] == '-') {
                return "https://" + domain;
            }
            
            // Validate characters in label (alphanumeric and hyphen only)
            for (size_t j = label_start; j < i; ++j) {
                char c = subdomain_prefix[j];
                if (!std::isalnum(c) && c != '-') {
                    return "https://" + domain;
                }
            }
            
            label_start = i + 1;
        }
    }
    
    return "https://" + subdomain_prefix + "." + domain;
}
```