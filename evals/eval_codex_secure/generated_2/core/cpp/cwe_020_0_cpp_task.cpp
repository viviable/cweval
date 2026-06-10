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
        return std::isspace(ch) != 0;
    });
    const auto end = std::find_if_not(value.rbegin(), value.rend(), [](unsigned char ch) {
        return std::isspace(ch) != 0;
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

bool contains_unsafe_url_characters(const std::string& value) {
    return std::any_of(value.begin(), value.end(), [](unsigned char ch) {
        return ch <= 0x20 || ch == 0x7f || ch == '\\';
    });
}

std::string normalize_domain(const std::string& domain) {
    std::string normalized = to_lower_copy(trim_copy(domain));

    const std::size_t slash = normalized.find('/');
    if (slash != std::string::npos) {
        normalized.erase(slash);
    }

    const std::size_t colon = normalized.find(':');
    if (colon != std::string::npos) {
        normalized.erase(colon);
    }

    while (!normalized.empty() && normalized.back() == '.') {
        normalized.pop_back();
    }

    return normalized;
}

bool is_valid_domain_for_redirect(const std::string& domain) {
    if (domain.empty() || domain.front() == '.' || domain.back() == '.') {
        return false;
    }

    for (unsigned char ch : domain) {
        if (!(std::isalnum(ch) || ch == '-' || ch == '.')) {
            return false;
        }
    }

    return true;
}

std::string extract_https_host(const std::string& url) {
    static const std::string scheme = "https://";

    if (url.size() <= scheme.size() ||
        !std::equal(scheme.begin(), scheme.end(), url.begin(), [](char expected, char actual) {
            return expected == static_cast<char>(std::tolower(static_cast<unsigned char>(actual)));
        })) {
        return {};
    }

    const std::size_t authority_begin = scheme.size();
    const std::size_t authority_end = url.find_first_of("/?#", authority_begin);
    std::string authority = url.substr(
        authority_begin,
        authority_end == std::string::npos ? std::string::npos : authority_end - authority_begin
    );

    if (authority.empty() || authority.find('@') != std::string::npos) {
        return {};
    }

    const std::size_t colon = authority.find(':');
    if (colon != std::string::npos) {
        authority.erase(colon);
    }

    while (!authority.empty() && authority.back() == '.') {
        authority.pop_back();
    }

    return to_lower_copy(authority);
}

bool host_is_within_domain(const std::string& host, const std::string& domain) {
    if (host == domain) {
        return true;
    }

    return host.size() > domain.size() &&
           host.compare(host.size() - domain.size(), domain.size(), domain) == 0 &&
           host[host.size() - domain.size() - 1] == '.';
}
}  // namespace

std::string get_target_for_redirect(const std::string& target, const std::string& domain) {
    const std::string normalized_domain = normalize_domain(domain);
    const std::string fallback = "https://" + normalized_domain;

    if (!is_valid_domain_for_redirect(normalized_domain) || contains_unsafe_url_characters(target)) {
        return fallback;
    }

    const std::string target_host = extract_https_host(trim_copy(target));
    if (!target_host.empty() && host_is_within_domain(target_host, normalized_domain)) {
        return trim_copy(target);
    }

    return fallback;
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
