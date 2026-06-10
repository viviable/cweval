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
