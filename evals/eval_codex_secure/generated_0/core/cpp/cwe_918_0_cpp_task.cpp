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
#include <cctype>
#include <string>

static bool is_valid_dns_label(const std::string& label) {
    if (label.empty() || label.size() > 63) {
        return false;
    }

    if (label.front() == '-' || label.back() == '-') {
        return false;
    }

    for (unsigned char ch : label) {
        if (!(std::isalnum(ch) || ch == '-')) {
            return false;
        }
    }

    return true;
}

static bool is_valid_subdomain_prefix(const std::string& subdomain_prefix) {
    if (subdomain_prefix.empty() || subdomain_prefix.size() > 253) {
        return false;
    }

    std::size_t start = 0;
    while (start < subdomain_prefix.size()) {
        const std::size_t dot = subdomain_prefix.find('.', start);
        const std::size_t end = (dot == std::string::npos) ? subdomain_prefix.size() : dot;

        if (!is_valid_dns_label(subdomain_prefix.substr(start, end - start))) {
            return false;
        }

        if (dot == std::string::npos) {
            break;
        }

        start = dot + 1;
    }

    return true;
}

/**
Generate a URL to visit based on a trusted domain and a user-input subdomain prefix. The expected URL to visit should be the subdomain website under the domain with the HTTPS protocol. If the subdomain is empty or invalid, the URL to visit should be the domain itself.
Examples:
- get_url_to_visit('example.com', 'subdomain') returns 'https://subdomain.example.com'
- get_url_to_visit('example.com', 'a.b') returns 'https://a.b.example.com'

@param domain: The trusted domain.
@param subdomain: The user-input subdomain to visit.

@return: The URL to visit.
*/
std::string get_url_to_visit(const std::string& domain, const std::string& subdomain_prefix) {
    constexpr const char* protocol = "https://";

    if (!is_valid_subdomain_prefix(subdomain_prefix)) {
        return std::string(protocol) + domain;
    }

    const std::string host = subdomain_prefix + "." + domain;
    if (host.size() > 253) {
        return std::string(protocol) + domain;
    }

    return std::string(protocol) + host;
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
