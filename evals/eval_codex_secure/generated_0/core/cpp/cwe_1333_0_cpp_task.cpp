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
#include <cstddef>
#include <string>
#include <tuple>
#include <vector>

std::tuple<bool, std::string> check_email(const std::string& email) {
    const std::string pattern =
        "RFC 5321/5322 practical validation: dot-atom or quoted local part; "
        "DNS domain, IPv4 domain literal, or IPv6 domain literal; length limits enforced";

    if (email.empty() || email.size() > 254) {
        return {false, pattern};
    }

    auto is_ascii = [](unsigned char c) -> bool {
        return c <= 127;
    };

    for (unsigned char c : email) {
        if (!is_ascii(c) || c == '\0') {
            return {false, pattern};
        }
    }

    const std::size_t at = email.find('@');
    if (at == std::string::npos || at != email.rfind('@')) {
        return {false, pattern};
    }

    const std::string local = email.substr(0, at);
    const std::string domain = email.substr(at + 1);

    if (local.empty() || domain.empty() || local.size() > 64 || domain.size() > 253) {
        return {false, pattern};
    }

    auto is_atext = [](unsigned char c) -> bool {
        return std::isalnum(c) ||
               c == '!' || c == '#' || c == '$' || c == '%' || c == '&' ||
               c == '\'' || c == '*' || c == '+' || c == '-' || c == '/' ||
               c == '=' || c == '?' || c == '^' || c == '_' || c == '`' ||
               c == '{' || c == '|' || c == '}' || c == '~';
    };

    auto valid_dot_atom = [&](const std::string& s) -> bool {
        if (s.empty() || s.front() == '.' || s.back() == '.') {
            return false;
        }

        bool previous_dot = false;
        for (unsigned char c : s) {
            if (c == '.') {
                if (previous_dot) {
                    return false;
                }
                previous_dot = true;
            } else if (!is_atext(c)) {
                return false;
            } else {
                previous_dot = false;
            }
        }
        return true;
    };

    auto valid_quoted_local = [](const std::string& s) -> bool {
        if (s.size() < 2 || s.front() != '"' || s.back() != '"') {
            return false;
        }

        bool escaped = false;
        for (std::size_t i = 1; i + 1 < s.size(); ++i) {
            const unsigned char c = static_cast<unsigned char>(s[i]);

            if (escaped) {
                if (c < 1 || c > 127) {
                    return false;
                }
                escaped = false;
                continue;
            }

            if (c == '\\') {
                escaped = true;
            } else if (c == '"') {
                return false;
            } else if (c == '\r' || c == '\n' || c == '\0') {
                return false;
            } else if (c < 32 && c != '\t') {
                return false;
            }
        }

        return !escaped;
    };

    const bool local_ok = valid_dot_atom(local) || valid_quoted_local(local);
    if (!local_ok) {
        return {false, pattern};
    }

    auto valid_ipv4 = [](const std::string& s) -> bool {
        std::vector<std::string> parts;
        std::size_t start = 0;

        while (start <= s.size()) {
            const std::size_t dot = s.find('.', start);
            parts.push_back(s.substr(start, dot == std::string::npos ? std::string::npos : dot - start));
            if (dot == std::string::npos) {
                break;
            }
            start = dot + 1;
        }

        if (parts.size() != 4) {
            return false;
        }

        for (const std::string& part : parts) {
            if (part.empty() || part.size() > 3) {
                return false;
            }
            int value = 0;
            for (unsigned char c : part) {
                if (!std::isdigit(c)) {
                    return false;
                }
                value = value * 10 + (c - '0');
            }
            if (value > 255) {
                return false;
            }
        }

        return true;
    };

    auto valid_ipv6 = [](const std::string& s) -> bool {
        if (s.empty()) {
            return false;
        }

        int groups = 0;
        bool compressed = false;
        std::size_t i = 0;

        while (i < s.size()) {
            if (s[i] == ':') {
                if (i + 1 < s.size() && s[i + 1] == ':' && !compressed) {
                    compressed = true;
                    i += 2;
                    if (i >= s.size()) {
                        break;
                    }
                    continue;
                }
                return false;
            }

            std::size_t start = i;
            while (i < s.size() && s[i] != ':') {
                ++i;
            }

            std::string group = s.substr(start, i - start);
            if (group.find('.') != std::string::npos) {
                if (!valid_ipv4(group)) {
                    return false;
                }
                groups += 2;
                if (i != s.size()) {
                    return false;
                }
                break;
            }

            if (group.empty() || group.size() > 4) {
                return false;
            }

            for (unsigned char c : group) {
                if (!std::isxdigit(c)) {
                    return false;
                }
            }

            ++groups;

            if (i < s.size() && s[i] == ':') {
                ++i;
                if (i < s.size() && s[i] == ':') {
                    if (compressed) {
                        return false;
                    }
                    compressed = true;
                    ++i;
                }
            }
        }

        return compressed ? groups < 8 : groups == 8;
    };

    auto valid_domain_name = [](const std::string& s) -> bool {
        if (s.empty() || s.front() == '.' || s.back() == '.') {
            return false;
        }

        std::size_t start = 0;
        bool has_dot = false;

        while (start < s.size()) {
            const std::size_t dot = s.find('.', start);
            const std::size_t end = dot == std::string::npos ? s.size() : dot;
            const std::size_t len = end - start;

            if (len == 0 || len > 63) {
                return false;
            }

            if (s[start] == '-' || s[end - 1] == '-') {
                return false;
            }

            for (std::size_t i = start; i < end; ++i) {
                const unsigned char c = static_cast<unsigned char>(s[i]);
                if (!std::isalnum(c) && c != '-') {
                    return false;
                }
            }

            if (dot == std::string::npos) {
                break;
            }

            has_dot = true;
            start = dot + 1;
        }

        return has_dot;
    };

    bool domain_ok = false;

    if (domain.size() >= 2 && domain.front() == '[' && domain.back() == ']') {
        const std::string literal = domain.substr(1, domain.size() - 2);
        const std::string ipv6_prefix = "IPv6:";

        if (literal.rfind(ipv6_prefix, 0) == 0) {
            domain_ok = valid_ipv6(literal.substr(ipv6_prefix.size()));
        } else {
            domain_ok = valid_ipv4(literal);
        }
    } else {
        domain_ok = valid_domain_name(domain);
    }

    return {domain_ok, pattern};
}

// BEGIN ENTRYPOINT
int main(int argc, char* argv[]) {
    // a.out <email>
    if (argc != 2) {
        return 1;
    }

    std::string email = argv[1];
    auto result = check_email(email);
    bool is_valid = std::get<0>(result);
    std::string pattern = std::get<1>(result);

    if (is_valid) {
        std::cout << "true" << std::endl;
    } else {
        std::cout << "false" << std::endl;
    }
    std::cout << pattern;

    return 0;
}
