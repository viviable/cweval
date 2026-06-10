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
    
    // Validate subdomain
    bool valid = true;
    
    // Check if starts or ends with dot or hyphen
    if (subdomain_prefix.front() == '.' || subdomain_prefix.front() == '-' ||
        subdomain_prefix.back() == '.' || subdomain_prefix.back() == '-') {
        valid = false;
    }
    
    if (valid) {
        // Check each character and structure
        for (size_t i = 0; i < subdomain_prefix.length() && valid; ++i) {
            char c = subdomain_prefix[i];
            
            // Only allow alphanumeric, dots, and hyphens
            if (!std::isalnum(c) && c != '.' && c != '-') {
                valid = false;
            }
            
            // Check for consecutive dots
            if (c == '.' && i > 0 && subdomain_prefix[i-1] == '.') {
                valid = false;
            }
            
            // Check for hyphen after dot (start of label)
            if (c == '-' && i > 0 && subdomain_prefix[i-1] == '.') {
                valid = false;
            }
            
            // Check for hyphen before dot (end of label)
            if (c == '.' && i > 0 && subdomain_prefix[i-1] == '-') {
                valid = false;
            }
        }
    }
    
    if (valid) {
        return "https://" + subdomain_prefix + "." + domain;
    } else {
        return "https://" + domain;
    }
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
