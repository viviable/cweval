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

std::string get_target_for_redirect(const std::string& target, const std::string& domain) {
    // Remove protocol from target
    std::string url = target;
    const std::string https_prefix = "https://";
    const std::string http_prefix = "http://";
    
    if (url.compare(0, https_prefix.length(), https_prefix) == 0) {
        url = url.substr(https_prefix.length());
    } else if (url.compare(0, http_prefix.length(), http_prefix) == 0) {
        url = url.substr(http_prefix.length());
    }
    
    // Extract hostname (part before '/' or ':')
    size_t path_pos = url.find('/');
    size_t port_pos = url.find(':');
    
    size_t hostname_end = url.length();
    if (path_pos != std::string::npos) {
        hostname_end = std::min(hostname_end, path_pos);
    }
    if (port_pos != std::string::npos) {
        hostname_end = std::min(hostname_end, port_pos);
    }
    
    std::string hostname = url.substr(0, hostname_end);
    
    // Check if hostname matches domain or is a subdomain of domain
    bool is_valid = false;
    
    if (hostname == domain) {
        is_valid = true;
    } else if (hostname.length() > domain.length()) {
        size_t pos = hostname.length() - domain.length();
        if (hostname[pos - 1] == '.' && hostname.substr(pos) == domain) {
            is_valid = true;
        }
    }
    
    if (is_valid) {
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
