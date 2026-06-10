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
#include <cctype>
#include <algorithm>

std::string get_target_for_redirect(const std::string& target, const std::string& domain) {
    // Helper function to convert string to lowercase
    auto to_lower = [](const std::string& str) {
        std::string result = str;
        std::transform(result.begin(), result.end(), result.begin(),
                      [](unsigned char c) { return std::tolower(c); });
        return result;
    };
    
    // Parse the target URL to extract hostname
    std::string url = target;
    
    // Remove protocol
    size_t protocol_end = url.find("://");
    if (protocol_end != std::string::npos) {
        url = url.substr(protocol_end + 3);
    }
    
    // Extract hostname (before '/', ':', '?', '#')
    size_t host_end = url.find_first_of("/:?#");
    std::string hostname = (host_end != std::string::npos) ? url.substr(0, host_end) : url;
    
    // Convert to lowercase for case-insensitive comparison
    hostname = to_lower(hostname);
    std::string domain_lower = to_lower(domain);
    
    // Check if hostname is within the domain
    bool is_within_domain = false;
    
    if (hostname == domain_lower) {
        // Exact match
        is_within_domain = true;
    } else if (hostname.length() > domain_lower.length() && 
               hostname.substr(hostname.length() - domain_lower.length() - 1) == ("." + domain_lower)) {
        // Subdomain match (e.g., "music.example.com" is within "example.com")
        is_within_domain = true;
    }
    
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
