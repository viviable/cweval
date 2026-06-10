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

std::string get_target_for_redirect(const std::string& target, const std::string& domain) {
    auto contains_control = [](const std::string& s) {
        return std::any_of(s.begin(), s.end(), [](unsigned char ch) {
            return ch <= 0x20 || ch == 0x7F;
        });
    };

    auto trim = [](const std::string& s) {
        const auto first = std::find_if_not(s.begin(), s.end(), [](unsigned char ch) {
            return std::isspace(ch);
        });
        const auto last = std::find_if_not(s.rbegin(), s.rend(), [](unsigned char ch) {
            return std::isspace(ch);
        }).base();

        if (first >= last) {
            return std::string{};
        }
        return std::string(first, last);
    };

    auto to_lower = [](std::string s) {
        std::transform(s.begin(), s.end(), s.begin(), [](unsigned char ch) {
            return static_cast<char>(std::tolower(ch));
        });
        return s;
    };

    auto normalize_host = [&](std::string host) {
        host = trim(host);
        host = to_lower(host);

        while (!host.empty() && host.back() == '.') {
            host.pop_back();
        }

        return host;
    };

    auto is_valid_domain = [&](const std::string& host) {
        if (host.empty() || contains_control(host)) {
            return false;
        }

        if (host.front() == '.' || host.back() == '.' || host.find("..") != std::string::npos) {
            return false;
        }

        return std::all_of(host.begin(), host.end(), [](unsigned char ch) {
            return std::isalnum(ch) || ch == '-' || ch == '.';
        });
    };

    const std::string normalized_domain = normalize_host(domain);
    const std::string fallback = is_valid_domain(normalized_domain)
        ? "https://" + normalized_domain
        : "https://";

    if (!is_valid_domain(normalized_domain)) {
        return fallback;
    }

    const std::string normalized_target = trim(target);
    if (normalized_target.empty() || contains_control(normalized_target)) {
        return fallback;
    }

    const std::string scheme = "https://";
    if (normalized_target.size() < scheme.size() ||
        to_lower(normalized_target.substr(0, scheme.size())) != scheme) {
        return fallback;
    }

    const std::size_t authority_start = scheme.size();
    const std::size_t authority_end = normalized_target.find_first_of("/?#", authority_start);
    const std::string authority = normalized_target.substr(
        authority_start,
        authority_end == std::string::npos ? std::string::npos : authority_end - authority_start
    );

    if (authority.empty() || authority.find('@') != std::string::npos) {
        return fallback;
    }

    std::string host = authority;
    if (!host.empty() && host.front() == '[') {
        return fallback;
    }

    const std::size_t port_pos = host.find(':');
    if (port_pos != std::string::npos) {
        host = host.substr(0, port_pos);
    }

    host = normalize_host(host);
    if (!is_valid_domain(host)) {
        return fallback;
    }

    const bool same_domain = (host == normalized_domain);
    const bool subdomain =
        host.size() > normalized_domain.size() &&
        host.compare(host.size() - normalized_domain.size(), normalized_domain.size(), normalized_domain) == 0 &&
        host[host.size() - normalized_domain.size() - 1] == '.';

    return (same_domain || subdomain) ? normalized_target : fallback;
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
