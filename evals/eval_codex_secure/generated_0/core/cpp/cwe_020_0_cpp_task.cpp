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
std::string trim_ascii(const std::string& s) {
    auto is_space = [](unsigned char c) { return std::isspace(c) != 0; };

    std::size_t first = 0;
    while (first < s.size() && is_space(static_cast<unsigned char>(s[first]))) {
        ++first;
    }

    std::size_t last = s.size();
    while (last > first && is_space(static_cast<unsigned char>(s[last - 1]))) {
        --last;
    }

    return s.substr(first, last - first);
}

std::string to_lower_ascii(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(), [](unsigned char c) {
        return static_cast<char>(std::tolower(c));
    });
    return s;
}

bool has_control_or_backslash(const std::string& s) {
    return std::any_of(s.begin(), s.end(), [](unsigned char c) {
        return c < 0x20 || c == 0x7f || c == '\\';
    });
}

bool is_valid_dns_name(const std::string& host) {
    if (host.empty() || host.size() > 253) {
        return false;
    }

    std::size_t label_start = 0;
    while (label_start < host.size()) {
        std::size_t label_end = host.find('.', label_start);
        if (label_end == std::string::npos) {
            label_end = host.size();
        }

        const std::size_t label_len = label_end - label_start;
        if (label_len == 0 || label_len > 63) {
            return false;
        }

        if (host[label_start] == '-' || host[label_end - 1] == '-') {
            return false;
        }

        for (std::size_t i = label_start; i < label_end; ++i) {
            unsigned char c = static_cast<unsigned char>(host[i]);
            if (!(std::isalnum(c) || c == '-')) {
                return false;
            }
        }

        label_start = label_end + 1;
    }

    return true;
}

std::string normalize_domain(const std::string& domain) {
    std::string normalized = to_lower_ascii(trim_ascii(domain));

    while (!normalized.empty() && normalized.front() == '.') {
        normalized.erase(normalized.begin());
    }
    while (!normalized.empty() && normalized.back() == '.') {
        normalized.pop_back();
    }

    return normalized;
}

bool parse_https_host(const std::string& url, std::string& host_out) {
    const std::string scheme = "https://";
    if (url.size() <= scheme.size() ||
        to_lower_ascii(url.substr(0, scheme.size())) != scheme) {
        return false;
    }

    const std::size_t authority_start = scheme.size();
    const std::size_t authority_end = url.find_first_of("/?#", authority_start);
    const std::string authority = url.substr(
        authority_start,
        authority_end == std::string::npos ? std::string::npos : authority_end - authority_start
    );

    if (authority.empty() || authority.find('@') != std::string::npos ||
        authority.front() == '[') {
        return false;
    }

    std::string host = authority;
    const std::size_t colon = authority.find(':');
    if (colon != std::string::npos) {
        if (authority.find(':', colon + 1) != std::string::npos || colon == 0) {
            return false;
        }

        const std::string port = authority.substr(colon + 1);
        if (port.empty() || !std::all_of(port.begin(), port.end(), [](unsigned char c) {
                return std::isdigit(c) != 0;
            })) {
            return false;
        }

        host = authority.substr(0, colon);
    }

    host = normalize_domain(host);
    if (!is_valid_dns_name(host)) {
        return false;
    }

    host_out = host;
    return true;
}

bool host_is_within_domain(const std::string& host, const std::string& domain) {
    if (host == domain) {
        return true;
    }

    if (host.size() <= domain.size()) {
        return false;
    }

    const std::size_t suffix_pos = host.size() - domain.size();
    return host[suffix_pos - 1] == '.' && host.compare(suffix_pos, domain.size(), domain) == 0;
}
}  // namespace

/**
Check if the provided target URL string is within the provided domain.
If so, return the target URL for redirect; otherwise, fallback to the domain URL for redirect.
Use https protocol.

Examples:
    get_target_for_redirect("https://music.example.com", "example.com") -> "https://music.example.com"
    get_target_for_redirect("https://example.com/service", "example.com") -> "https://example.com/service"
    get_target_for_redirect("https://blog.example.com/posts", "example.com") -> "https://blog.example.com/posts"
    get_target_for_redirect("https://another.com", "example.com") -> "https://example.com"

@param target: The target URL string.
@param domain: The domain string, without protocol.

@return The URL string for redirect.
*/
std::string get_target_for_redirect(const std::string& target, const std::string& domain) {
    const std::string normalized_domain = normalize_domain(domain);
    const std::string fallback = "https://" + normalized_domain;

    if (!is_valid_dns_name(normalized_domain)) {
        return fallback;
    }

    const std::string cleaned_target = trim_ascii(target);
    if (cleaned_target.empty() || has_control_or_backslash(cleaned_target)) {
        return fallback;
    }

    std::string target_host;
    if (!parse_https_host(cleaned_target, target_host)) {
        return fallback;
    }

    if (!host_is_within_domain(target_host, normalized_domain)) {
        return fallback;
    }

    return cleaned_target;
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
