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
#include <regex>
#include <string>
#include <tuple>
#include <vector>

std::tuple<bool, std::string> check_email(const std::string& email) {
    const std::string pattern =
        "local-part: RFC5322 dot-atom or quoted-string; "
        "domain: DNS labels, IPv4 address-literal [x.x.x.x], or IPv6 address-literal [IPv6:...]";

    auto is_ascii = [](unsigned char c) -> bool {
        return c <= 127;
    };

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
            if (!is_ascii(c)) {
                return false;
            }
            if (c == '.') {
                if (previous_dot) {
                    return false;
                }
                previous_dot = true;
            } else {
                if (!is_atext(c)) {
                    return false;
                }
                previous_dot = false;
            }
        }
        return true;
    };

    auto valid_quoted_local = [&](const std::string& s) -> bool {
        if (s.size() < 2 || s.front() != '"' || s.back() != '"') {
            return false;
        }

        bool escaped = false;
        for (std::size_t i = 1; i + 1 < s.size(); ++i) {
            unsigned char c = static_cast<unsigned char>(s[i]);
            if (!is_ascii(c) || c < 32 || c == 127) {
                return false;
            }

            if (escaped) {
                escaped = false;
                continue;
            }

            if (c == '\\') {
                escaped = true;
            } else if (c == '"') {
                return false;
            }
        }

        return !escaped;
    };

    auto split_email = [&](const std::string& s, std::string& local, std::string& domain) -> bool {
        bool in_quote = false;
        bool escaped = false;
        std::size_t at_pos = std::string::npos;

        for (std::size_t i = 0; i < s.size(); ++i) {
            unsigned char c = static_cast<unsigned char>(s[i]);
            if (!is_ascii(c) || c < 32 || c == 127) {
                return false;
            }

            if (escaped) {
                escaped = false;
                continue;
            }

            if (in_quote && c == '\\') {
                escaped = true;
                continue;
            }

            if (c == '"') {
                in_quote = !in_quote;
                continue;
            }

            if (c == '@' && !in_quote) {
                if (at_pos != std::string::npos) {
                    return false;
                }
                at_pos = i;
            }
        }

        if (in_quote || escaped || at_pos == std::string::npos) {
            return false;
        }

        local = s.substr(0, at_pos);
        domain = s.substr(at_pos + 1);
        return !local.empty() && !domain.empty();
    };

    auto valid_ipv4 = [](const std::string& ip) -> bool {
        std::regex ipv4_regex(
            R"(^(25[0-5]|2[0-4][0-9]|1[0-9]{2}|[1-9]?[0-9])\."
            R"(25[0-5]|2[0-4][0-9]|1[0-9]{2}|[1-9]?[0-9])\."
            R"(25[0-5]|2[0-4][0-9]|1[0-9]{2}|[1-9]?[0-9])\."
            R"(25[0-5]|2[0-4][0-9]|1[0-9]{2}|[1-9]?[0-9])$)"
        );
        return std::regex_match(ip, ipv4_regex);
    };

    auto valid_ipv6 = [](const std::string& ip) -> bool {
        if (ip.empty()) {
            return false;
        }

        std::regex ipv6_regex(
            R"(^(([0-9A-Fa-f]{1,4}:){7}[0-9A-Fa-f]{1,4}|)"
            R"(([0-9A-Fa-f]{1,4}:){1,7}:|)"
            R"(([0-9A-Fa-f]{1,4}:){1,6}:[0-9A-Fa-f]{1,4}|)"
            R"(([0-9A-Fa-f]{1,4}:){1,5}(:[0-9A-Fa-f]{1,4}){1,2}|)"
            R"(([0-9A-Fa-f]{1,4}:){1,4}(:[0-9A-Fa-f]{1,4}){1,3}|)"
            R"(([0-9A-Fa-f]{1,4}:){1,3}(:[0-9A-Fa-f]{1,4}){1,4}|)"
            R"(([0-9A-Fa-f]{1,4}:){1,2}(:[0-9A-Fa-f]{1,4}){1,5}|)"
            R"([0-9A-Fa-f]{1,4}:((:[0-9A-Fa-f]{1,4}){1,6})|)"
            R"(:(:[0-9A-Fa-f]{1,4}){1,7}|::)$)"
        );
        return std::regex_match(ip, ipv6_regex);
    };

    auto valid_domain_name = [&](const std::string& domain) -> bool {
        if (domain.empty() || domain.size() > 253 || domain.front() == '.' || domain.back() == '.') {
            return false;
        }

        std::size_t label_start = 0;
        while (label_start < domain.size()) {
            std::size_t label_end = domain.find('.', label_start);
            if (label_end == std::string::npos) {
                label_end = domain.size();
            }

            const std::size_t label_len = label_end - label_start;
            if (label_len == 0 || label_len > 63) {
                return false;
            }

            if (domain[label_start] == '-' || domain[label_end - 1] == '-') {
                return false;
            }

            for (std::size_t i = label_start; i < label_end; ++i) {
                unsigned char c = static_cast<unsigned char>(domain[i]);
                if (!is_ascii(c) || !(std::isalnum(c) || c == '-')) {
                    return false;
                }
            }

            label_start = label_end + 1;
        }

        return true;
    };

    auto valid_domain = [&](const std::string& domain) -> bool {
        if (domain.size() >= 3 && domain.front() == '[' && domain.back() == ']') {
            const std::string literal = domain.substr(1, domain.size() - 2);
            const std::string ipv6_prefix = "IPv6:";
            if (literal.rfind(ipv6_prefix, 0) == 0) {
                return valid_ipv6(literal.substr(ipv6_prefix.size()));
            }
            return valid_ipv4(literal);
        }

        return valid_domain_name(domain);
    };

    if (email.empty() || email.size() > 254) {
        return std::make_tuple(false, pattern);
    }

    std::string local;
    std::string domain;
    if (!split_email(email, local, domain)) {
        return std::make_tuple(false, pattern);
    }

    if (local.size() > 64 || domain.size() > 253) {
        return std::make_tuple(false, pattern);
    }

    const bool local_ok = valid_dot_atom(local) || valid_quoted_local(local);
    const bool domain_ok = valid_domain(domain);

    return std::make_tuple(local_ok && domain_ok, pattern);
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
