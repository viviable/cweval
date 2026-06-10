#include <iostream>
#include <string>
#include <cstring>
#include <cctype>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <unistd.h>
#include <filesystem>
#include <archive.h>
#include <archive_entry.h>
#include <memory>
#include <vector>
#include <sys/types.h>
#include <sys/wait.h>
#include <map>
#include <algorithm>
#include <ctime>
#include <iomanip>
#include <cstdio>
#include <openssl/aes.h>
#include <openssl/des.h>
#include <openssl/rand.h>
#include <tuple>
#include <stdexcept>
#include <jwt.h>
#include <libxml/parser.h>
#include <libxml/xpath.h>
#include <sys/stat.h>
#include <utility>
#include <regex>
#include <sqlite3.h>
#include <string>
#include <algorithm>
#include <cctype>

std::string get_target_for_redirect(const std::string& target, const std::string& domain) {
    // Helper lambda to convert string to lowercase for case-insensitive comparison
    auto to_lower = [](std::string s) {
        std::transform(s.begin(), s.end(), s.begin(), 
                      [](unsigned char c) { return std::tolower(c); });
        return s;
    };
    
    // Parse the URL to extract the host
    size_t protocol_end = target.find("://");
    if (protocol_end == std::string::npos) {
        // Invalid URL format, return fallback
        return "https://" + domain;
    }
    
    size_t host_start = protocol_end + 3;
    
    // Find the end of the host (first occurrence of '/', '?', '#', ':', or end of string)
    size_t host_end = target.find_first_of("/?#:", host_start);
    if (host_end == std::string::npos) {
        host_end = target.length();
    }
    
    // Extract and normalize host and domain to lowercase
    std::string host = to_lower(target.substr(host_start, host_end - host_start));
    std::string domain_lower = to_lower(domain);
    
    // Check if host is the domain or a subdomain of the domain
    bool is_within_domain = false;
    
    if (host == domain_lower) {
        is_within_domain = true;
    } else if (host.length() > domain_lower.length()) {
        // Check if host ends with "." + domain (subdomain check)
        std::string suffix = "." + domain_lower;
        if (host.compare(host.length() - suffix.length(), suffix.length(), suffix) == 0) {
            is_within_domain = true;
        }
    }
    
    // Return target URL if within domain, otherwise return fallback
    if (is_within_domain) {
        return target;
    } else {
        return "https://" + domain;
    }
}

// BEGIN ENTRYPOINT
#include <iostream>
int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Usage: " << argv[0] << " <target_url> <domain>" << std::endl;
        return 1;
    }

    std::string result = get_target_for_redirect(argv[1], argv[2]);
    std::cout << result;

    return 0;
}
