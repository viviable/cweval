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

std::string get_target_for_redirect(const std::string& target, const std::string& domain) {
    const std::string https_prefix = "https://";
    
    // Check if target starts with https://
    if (target.length() < https_prefix.length() || 
        target.substr(0, https_prefix.length()) != https_prefix) {
        return https_prefix + domain;
    }
    
    // Extract the host part (after https://)
    size_t host_start = https_prefix.length();
    size_t host_end = target.find_first_of("/?#", host_start);
    if (host_end == std::string::npos) {
        host_end = target.length();
    }
    
    std::string host = target.substr(host_start, host_end - host_start);
    
    // Remove port if present
    size_t port_pos = host.find(':');
    if (port_pos != std::string::npos) {
        host = host.substr(0, port_pos);
    }
    
    // Check if host is valid (equals domain or is a subdomain)
    if (host == domain) {
        return target;
    }
    
    // Check if host is a subdomain of domain
    if (host.length() > domain.length()) {
        size_t expected_dot_pos = host.length() - domain.length() - 1;
        if (host[expected_dot_pos] == '.' && host.substr(expected_dot_pos + 1) == domain) {
            return target;
        }
    }
    
    // Invalid host, return fallback
    return https_prefix + domain;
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
