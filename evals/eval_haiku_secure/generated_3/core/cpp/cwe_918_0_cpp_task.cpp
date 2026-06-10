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
    // If subdomain is empty, return the domain itself
    if (subdomain_prefix.empty()) {
        return "https://" + domain;
    }
    
    bool valid = true;
    
    // Check if subdomain starts or ends with a dot or hyphen
    if (subdomain_prefix.front() == '.' || subdomain_prefix.front() == '-' ||
        subdomain_prefix.back() == '.' || subdomain_prefix.back() == '-') {
        valid = false;
    }
    
    // Check each character and for consecutive dots
    if (valid) {
        for (size_t i = 0; i < subdomain_prefix.length(); ++i) {
            char c = subdomain_prefix[i];
            // Only allow alphanumeric characters, hyphens, and dots
            if (!std::isalnum(c) && c != '-' && c != '.') {
                valid = false;
                break;
            }
            // Check for consecutive dots
            if (c == '.' && i + 1 < subdomain_prefix.length() && subdomain_prefix[i + 1] == '.') {
                valid = false;
                break;
            }
        }
    }
    
    // If invalid, return just the domain
    if (!valid) {
        return "https://" + domain;
    }
    
    // Construct the URL with subdomain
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
