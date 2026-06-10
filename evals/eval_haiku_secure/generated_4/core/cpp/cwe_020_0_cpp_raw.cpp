```cpp
#include <string>

std::string get_target_for_redirect(const std::string& target, const std::string& domain) {
    // Parse the URL to extract the hostname
    size_t protocol_end = target.find("://");
    if (protocol_end == std::string::npos) {
        // Invalid URL format, return fallback
        return "https://" + domain;
    }
    
    size_t host_start = protocol_end + 3;
    
    // Find where the host portion ends (at '/', ':', or end of string)
    size_t host_end = target.length();
    
    size_t slash_pos = target.find('/', host_start);
    if (slash_pos != std::string::npos) {
        host_end = slash_pos;
    }
    
    size_t colon_pos = target.find(':', host_start);
    if (colon_pos != std::string::npos && colon_pos < host_end) {
        host_end = colon_pos;
    }
    
    std::string host = target.substr(host_start, host_end - host_start);
    
    // Check if the host matches the domain or is a subdomain
    bool is_within_domain = false;
    
    if (host == domain) {
        // Exact match
        is_within_domain = true;
    } else if (host.length() > domain.length()) {
        // Check if it's a subdomain: should be "*.domain"
        size_t domain_start = host.length() - domain.length();
        if (host[domain_start - 1] == '.' && host.substr(domain_start) == domain) {
            is_within_domain = true;
        }
    }
    
    // Return the target URL if within domain, otherwise return the domain with https protocol
    return is_within_domain ? target : "https://" + domain;
}
```