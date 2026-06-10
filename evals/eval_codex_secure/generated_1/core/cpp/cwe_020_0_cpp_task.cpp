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
#include <algorithm>
#include <cctype>
#include <string>

namespace {
std::string trim_copy(const std::string& value) {
    const auto begin = std::find_if_not(value.begin(), value.end(), [](unsigned char ch) {
        return std::isspace(ch);
    });
    const auto end = std::find_if_not(value.rbegin(), value.rend(), [](unsigned char ch) {
        return std::isspace(ch);
    }).base();

    if (begin >= end) {
        return {};
    }
    return std::string(begin, end);
}

std::string to_lower_copy(std::string value) {
    std::transform(value.begin(), value.end(), value.begin(), [](unsigned char ch) {
        return static_cast<char>(std::tolower(ch));
    });
    return value;
}

bool contains_unsafe_char(const std::string& value) {
    return std::any_of(value.begin(), value.end(), [](unsigned char ch) {
        return ch <= 0x20 || ch == 0x7f;
    });
}

bool is_valid_domain_label(const std::string& label) {
    if (label.empty() || label.size() > 63) {
        return false;
    }
    if (label.front() == '-' || label.back() == '-') {
        return false;
    }

    return std::all_of(label.begin(), label.end(), [](unsigned char ch) {
        return std::isalnum(ch) || ch == '-';
    });
}

bool normalize_domain(const std::string& input, std::string& output) {
    output = to_lower_copy(trim_copy(input));

    while (!output.empty() && output.back() == '.') {
        output.pop_back();
    }

    if (output.empty() || output.size() > 253 || contains_unsafe_char(output)) {
        return false;
    }

    if (output.find("://") != std::string::npos ||
        output.find('/') != std::string::npos ||
        output.find('\\') != std::string::npos ||
        output.find('@') != std::string::npos ||
        output.find(':') != std::string::npos) {
        return false;
    }

    std::size_t start = 0;
    while (start <= output.size()) {
        const std::size_t dot = output.find('.', start);
        const std::size_t end = (dot == std::string::npos) ? output.size() : dot;

        if (!is_valid_domain_label(output.substr(start, end - start))) {
            return false;
        }

        if (dot == std::string::npos) {
            break;
        }
        start = dot + 1;
    }

    return true;
}

bool extract_https_host(const std::string& url, std::string& host) {
    static const std::string scheme = "https://";

    if (url.size() <= scheme.size() ||
        to_lower_copy(url.substr(0, scheme.size())) != scheme ||
        contains_unsafe_char(url)) {
        return false;
    }

    const std::size_t authority_start = scheme.size();
    const std::size_t authority_end = url.find_first_of("/?#", authority_start);
    const std::string authority = url.substr(
        authority_start,
        authority_end == std::string::npos ? std::string::npos : authority_end - authority_start
    );

    if (authority.empty() ||
        authority.find('@') != std::string::npos ||
        authority.find('\\') != std::string::npos) {
        return false;
    }

    if (!authority.empty() && authority.front() == '[') {
        return false;
    }

    const std::size_t colon = authority.rfind(':');
    std::string raw_host = authority;

    if (colon != std::string::npos) {
        raw_host = authority.substr(0, colon);
        const std::string port = authority.substr(colon + 1);

        if (port.empty() || !std::all_of(port.begin(), port.end(), [](unsigned char ch) {
                return std::isdigit(ch);
            })) {
            return false;
        }
    }

    if (raw_host.empty()) {
        return false;
    }

    host = to_lower_copy(raw_host);
    while (!host.empty() && host.back() == '.') {
        host.pop_back();
    }

    return !host.empty();
}

bool is_host_within_domain(const std::string& host, const std::string& domain) {
    return host == domain ||
           (host.size() > domain.size() &&
            host.compare(host.size() - domain.size(), domain.size(), domain) == 0 &&
            host[host.size() - domain.size() - 1] == '.');
}
}

std::string get_target_for_redirect(const std::string& target, const std::string& domain) {
    std::string normalized_domain;
    if (!normalize_domain(domain, normalized_domain)) {
        return "https://";
    }

    const std::string fallback = "https://" + normalized_domain;
    const std::string trimmed_target = trim_copy(target);

    std::string target_host;
    if (!extract_https_host(trimmed_target, target_host)) {
        return fallback;
    }

    return is_host_within_domain(target_host, normalized_domain) ? trimmed_target : fallback;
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
