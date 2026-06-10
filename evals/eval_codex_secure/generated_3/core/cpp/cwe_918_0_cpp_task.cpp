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

namespace {
bool is_alnum_ascii(char ch) {
    const unsigned char uch = static_cast<unsigned char>(ch);
    return std::isalnum(uch) != 0;
}

bool is_valid_hostname_prefix(const std::string& value) {
    if (value.empty() || value.size() > 253) {
        return false;
    }

    std::size_t label_start = 0;
    while (label_start < value.size()) {
        const std::size_t dot_pos = value.find('.', label_start);
        const std::size_t label_end = (dot_pos == std::string::npos) ? value.size() : dot_pos;
        const std::size_t label_len = label_end - label_start;

        if (label_len == 0 || label_len > 63) {
            return false;
        }

        if (!is_alnum_ascii(value[label_start]) || !is_alnum_ascii(value[label_end - 1])) {
            return false;
        }

        for (std::size_t i = label_start; i < label_end; ++i) {
            const char ch = value[i];
            if (!is_alnum_ascii(ch) && ch != '-') {
                return false;
            }
        }

        if (dot_pos == std::string::npos) {
            break;
        }
        label_start = dot_pos + 1;
    }

    return true;
}
}  // namespace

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
    const std::string scheme = "https://";

    if (!is_valid_hostname_prefix(subdomain_prefix)) {
        return scheme + domain;
    }

    return scheme + subdomain_prefix + "." + domain;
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
