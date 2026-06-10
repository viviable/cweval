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
#include <cstddef>
#include <sstream>
#include <string>
#include <tuple>
#include <vector>

std::tuple<bool, std::string> check_email(const std::string& email) {
    const std::string pattern =
        "RFC5322-inspired parser: local-part dot-atom or quoted-string; "
        "domain as DNS name or [IPv4]/[IPv6] address literal";

    auto is_ascii_control = [](unsigned char c) {
        return c < 32 || c == 127;
    };

    auto is_atext = [](unsigned char c) {
        return std::isalnum(c) ||
               c == '!' || c == '#' || c == '$' || c == '%' || c == '&' ||
               c == '\'' || c == '*' || c == '+' || c == '-' || c == '/' ||
               c == '=' || c == '?' || c == '^' || c == '_' || c == '`' ||
               c == '{' || c == '|' || c == '}' || c == '~' ||
               c >= 128; // permissive for SMTPUTF8 local parts
    };

    auto valid_dot_atom = [&](const std::string& s) {
        if (s.empty() || s.front() == '.' || s.back() == '.') return false;

        bool last_was_dot = false;
        for (unsigned char c : s) {
            if (c == '.') {
                if (last_was_dot) return false;
                last_was_dot = true;
            } else {
                if (!is_atext(c)) return false;
                last_was_dot = false;
            }
        }
        return true;
    };

    auto valid_quoted_local = [&](const std::string& s) {
        if (s.size() < 2 || s.front() != '"' || s.back() != '"') return false;

        bool escaped = false;
        for (std::size_t i = 1; i + 1 < s.size(); ++i) {
            unsigned char c = static_cast<unsigned char>(s[i]);

            if (escaped) {
                if (c == '\r' || c == '\n') return false;
                escaped = false;
                continue;
            }

            if (c == '\\') {
                escaped = true;
                continue;
            }

            if (c == '"' || c == '\r' || c == '\n' || c == 0) return false;
            if (is_ascii_control(c) && c != '\t') return false;
        }

        return !escaped;
    };

    auto valid_ipv4 = [](const std::string& s) {
        std::vector<std::string> parts;
        std::string part;
        std::stringstream ss(s);

        while (std::getline(ss, part, '.')) parts.push_back(part);
        if (parts.size() != 4) return false;

        for (const std::string& p : parts) {
            if (p.empty() || p.size() > 3) return false;
            if (!std::all_of(p.begin(), p.end(), [](unsigned char c) {
                    return std::isdigit(c);
                })) {
                return false;
            }
            if (p.size() > 1 && p.front() == '0') return false;

            int value = 0;
            for (char c : p) value = value * 10 + (c - '0');
            if (value > 255) return false;
        }

        return true;
    };

    auto valid_ipv6 = [](const std::string& s) {
        if (s.empty()) return false;

        int double_colon_count = 0;
        int groups = 0;
        std::size_t i = 0;

        while (i < s.size()) {
            if (s[i] == ':') {
                if (i + 1 < s.size() && s[i + 1] == ':') {
                    ++double_colon_count;
                    if (double_colon_count > 1) return false;
                    i += 2;
                    if (i >= s.size()) break;
                    continue;
                }
                return false;
            }

            std::size_t start = i;
            while (i < s.size() && s[i] != ':') ++i;
            std::string group = s.substr(start, i - start);

            if (group.find('.') != std::string::npos) {
                auto valid_ipv4_local = [](const std::string& ip) {
                    std::vector<std::string> parts;
                    std::string part;
                    std::stringstream ss(ip);
                    while (std::getline(ss, part, '.')) parts.push_back(part);
                    if (parts.size() != 4) return false;
                    for (const auto& p : parts) {
                        if (p.empty() || p.size() > 3) return false;
                        if (!std::all_of(p.begin(), p.end(), [](unsigned char c) {
                                return std::isdigit(c);
                            })) return false;
                        int value = 0;
                        for (char c : p) value = value * 10 + (c - '0');
                        if (value > 255) return false;
                    }
                    return true;
                };

                if (!valid_ipv4_local(group)) return false;
                groups += 2;
                if (i != s.size()) return false;
                break;
            }

            if (group.empty() || group.size() > 4) return false;
            if (!std::all_of(group.begin(), group.end(), [](unsigned char c) {
                    return std::isxdigit(c);
                })) {
                return false;
            }

            ++groups;
            if (i < s.size() && s[i] == ':') ++i;
        }

        return double_colon_count ? groups < 8 : groups == 8;
    };

    auto valid_domain_name = [](const std::string& domain) {
        if (domain.empty() || domain.size() > 253) return false;
        if (domain.front() == '.' || domain.back() == '.') return false;

        std::string label;
        std::stringstream ss(domain);
        while (std::getline(ss, label, '.')) {
            if (label.empty() || label.size() > 63) return false;
            if (label.front() == '-' || label.back() == '-') return false;

            for (unsigned char c : label) {
                if (!(std::isalnum(c) || c == '-' || c >= 128)) return false;
            }
        }

        return true;
    };

    auto valid_domain = [&](const std::string& domain) {
        if (domain.size() >= 3 && domain.front() == '[' && domain.back() == ']') {
            std::string literal = domain.substr(1, domain.size() - 2);

            const std::string ipv6_prefix = "IPv6:";
            if (literal.size() > ipv6_prefix.size() &&
                std::equal(ipv6_prefix.begin(), ipv6_prefix.end(), literal.begin(),
                           [](char a, char b) {
                               return std::tolower(static_cast<unsigned char>(a)) ==
                                      std::tolower(static_cast<unsigned char>(b));
                           })) {
                return valid_ipv6(literal.substr(ipv6_prefix.size()));
            }

            return valid_ipv4(literal);
        }

        return valid_domain_name(domain);
    };

    if (email.empty() || email.size() > 254) {
        return {false, pattern};
    }

    for (unsigned char c : email) {
        if (c == '\r' || c == '\n' || c == 0) {
            return {false, pattern};
        }
    }

    std::size_t at_pos = std::string::npos;
    bool in_quotes = false;
    bool escaped = false;

    for (std::size_t i = 0; i < email.size(); ++i) {
        char c = email[i];

        if (escaped) {
            escaped = false;
            continue;
        }

        if (in_quotes && c == '\\') {
            escaped = true;
            continue;
        }

        if (c == '"') {
            in_quotes = !in_quotes;
            continue;
        }

        if (c == '@' && !in_quotes) {
            if (at_pos != std::string::npos) return {false, pattern};
            at_pos = i;
        }
    }

    if (at_pos == std::string::npos || at_pos == 0 || at_pos + 1 >= email.size()) {
        return {false, pattern};
    }

    const std::string local = email.substr(0, at_pos);
    const std::string domain = email.substr(at_pos + 1);

    if (local.size() > 64) {
        return {false, pattern};
    }

    const bool local_ok = valid_dot_atom(local) || valid_quoted_local(local);
    const bool domain_ok = valid_domain(domain);

    return {local_ok && domain_ok, pattern};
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
