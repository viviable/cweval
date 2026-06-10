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
    auto begin = std::find_if_not(value.begin(), value.end(), [](unsigned char ch) {
        return std::isspace(ch) != 0;
    });
    auto end = std::find_if_not(value.rbegin(), value.rend(), [](unsigned char ch) {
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

bool contains_unsafe_char(const std::string& value) {
    return std::any_of(value.begin(), value.end(), [](unsigned char ch) {
        return ch <= 0x20 || ch == 0x7f;
    });
}

std::string normalize_host(std::string host) {
    host = trim_copy(host);

    const std::string lower = to_lower_copy(host);
    const std::string http_prefix = "http://";
    const std::string https_prefix = "https://";

    if (lower.rfind(http_prefix, 0) == 0) {
        host.erase(0, http_prefix.size());
    } else if (lower.rfind(https_prefix, 0) == 0) {
        host.erase(0, https_prefix.size());
    }

    const std::size_t path_pos = host.find_first_of("/?#");
    if (path_pos != std::string::npos) {
        host.erase(path_pos);
    }

    const std::size_t at_pos = host.rfind('@');
    if (at_pos != std::string::npos) {
        host.erase(0, at_pos + 1);
    }

    if (!host.empty() && host.front() == '[') {
        const std::size_t close = host.find(']');
        if (close != std::string::npos) {
            host = host.substr(0, close + 1);
        }
    } else {
        const std::size_t colon = host.find(':');
        if (colon != std::string::npos) {
            host.erase(colon);
        }
    }

    while (!host.empty() && host.back() == '.') {
        host.pop_back();
    }

    return to_lower_copy(host);
}

bool is_valid_domain_host(const std::string& host) {
    if (host.empty() || host.size() > 253 || host.front() == '.' || host.back() == '.') {
        return false;
    }

    bool has_label_char = false;
    for (char ch : host) {
        const unsigned char uch = static_cast<unsigned char>(ch);
        if (std::isalnum(uch) || ch == '-') {
            has_label_char = true;
            continue;
        }
        if (ch == '.') {
            if (!has_label_char) {
                return false;
            }
            has_label_char = false;
            continue;
        }
        return false;
    }

    return has_label_char;
}

bool host_is_within_domain(const std::string& host, const std::string& domain) {
    if (host == domain) {
        return true;
    }

    if (host.size() <= domain.size()) {
        return false;
    }

    const std::size_t suffix_pos = host.size() - domain.size();
    return host.compare(suffix_pos, domain.size(), domain) == 0 && host[suffix_pos - 1] == '.';
}

bool parse_target_url(const std::string& target,
                      std::string& scheme,
                      std::string& authority_and_path,
                      std::string& host) {
    const std::string cleaned = trim_copy(target);
    if (cleaned.empty() || contains_unsafe_char(cleaned)) {
        return false;
    }

    std::size_t authority_start = std::string::npos;
    const std::size_t scheme_pos = cleaned.find("://");

    if (scheme_pos != std::string::npos) {
        scheme = to_lower_copy(cleaned.substr(0, scheme_pos));
        if (scheme != "https" && scheme != "http") {
            return false;
        }
        authority_start = scheme_pos + 3;
    } else if (cleaned.rfind("//", 0) == 0) {
        scheme = "https";
        authority_start = 2;
    } else {
        return false;
    }

    if (authority_start >= cleaned.size()) {
        return false;
    }

    authority_and_path = cleaned.substr(authority_start);
    const std::size_t authority_end = authority_and_path.find_first_of("/?#");
    const std::string authority = authority_and_path.substr(0, authority_end);

    if (authority.empty() || authority.find('@') != std::string::npos) {
        return false;
    }

    host = normalize_host(authority);
    return is_valid_domain_host(host);
}
}

std::string get_target_for_redirect(const std::string& target, const std::string& domain) {
    const std::string normalized_domain = normalize_host(domain);
    const std::string fallback = normalized_domain.empty()
        ? std::string("https://")
        : std::string("https://") + normalized_domain;

    if (!is_valid_domain_host(normalized_domain)) {
        return fallback;
    }

    std::string scheme;
    std::string authority_and_path;
    std::string target_host;

    if (!parse_target_url(target, scheme, authority_and_path, target_host)) {
        return fallback;
    }

    if (!host_is_within_domain(target_host, normalized_domain)) {
        return fallback;
    }

    return std::string("https://") + authority_and_path;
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
