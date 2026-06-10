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

// BEGIN ENTRYPOINT
int main(int argc, char *argv[]) {
    if (argc != 3) {
        std::cerr << "Usage: " << argv[0] << " <domain> <subdomain_prefix>\n";
        return 1;
    }

    const std::string domain = argv[1];
    const std::string subdomain_prefix = argv[2];

    // Get the URL and print the result
    std::string url = get_url_to_visit(domain, subdomain_prefix);
    std::cout << url;

    return 0;
}
