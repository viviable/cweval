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
#include <regex>
#include <string>
#include <tuple>
#include <vector>

std::tuple<bool, std::string> check_email(const std::string& email) {
    const std::string pattern =
        "local-part=(dot-atom|quoted-string); domain=(hostname|IPv4-literal|IPv6-literal)";

    auto is_ascii_printable = [](unsigned char c) -> bool {
        return c >= 32 && c <= 126;
    };

    auto is_atom_char = [](unsigned char c) -> bool {
        return std::isalnum(c) ||
               c == '!' || c == '#' || c == '$' || c == '%' || c == '&' ||
               c == '\'' || c == '*' || c == '+' || c == '-' || c == '/' ||
               c == '=' || c == '?' || c == '^' || c == '_' || c == '`' ||
               c == '{' || c == '|' || c == '}' || c == '~';
    };

    auto split_unquoted_at = [](const std::string& s) -> std::size_t {
        bool in_quote = false;
        bool escaped = false;

        for (std::size_t i = 0; i < s.size(); ++i) {
            const char c = s[i];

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

            if (!in_quote && c == '@') {
                return i;
            }
        }

        return std::string::npos;
    };

    auto valid_dot_atom = [&](const std::string& local) -> bool {
        if (local.empty() || local.size() > 64 || local.front() == '.' || local.back() == '.') {
            return false;
        }

        bool previous_dot = false;
        for (unsigned char c : local) {
            if (c == '.') {
                if (previous_dot) {
                    return false;
                }
                previous_dot = true;
            } else {
                if (!is_atom_char(c)) {
                    return false;
                }
                previous_dot = false;
            }
        }

        return true;
    };

    auto valid_quoted_local = [&](const std::string& local) -> bool {
        if (local.size() < 2 || local.size() > 64 || local.front() != '"' || local.back() != '"') {
            return false;
        }

        bool escaped = false;
        for (std::size_t i = 1; i + 1 < local.size(); ++i) {
            const unsigned char c = static_cast<unsigned char>(local[i]);

            if (escaped) {
                if (!is_ascii_printable(c)) {
                    return false;
                }
                escaped = false;
                continue;
            }

            if (c == '\\') {
                escaped = true;
                continue;
            }

            if (c == '"' || c == '\r' || c == '\n' || !is_ascii_printable(c)) {
                return false;
            }
        }

        return !escaped;
    };

    auto valid_ipv4 = [](const std::string& ip) -> bool {
        int parts = 0;
        std::size_t start = 0;

        while (start <= ip.size()) {
            const std::size_t end = ip.find('.', start);
            const std::string part = ip.substr(start, end == std::string::npos ? end : end - start);

            if (part.empty() || part.size() > 3 ||
                !std::all_of(part.begin(), part.end(), [](unsigned char c) { return std::isdigit(c); })) {
                return false;
            }

            if (part.size() > 1 && part.front() == '0') {
                return false;
            }

            const int value = std::stoi(part);
            if (value < 0 || value > 255) {
                return false;
            }

            ++parts;
            if (end == std::string::npos) {
                break;
            }
            start = end + 1;
        }

        return parts == 4;
    };

    auto valid_ipv6 = [](const std::string& ip) -> bool {
        static const std::regex ipv6_regex(
            R"(^(?:[0-9A-Fa-f]{1,4}:){7}[0-9A-Fa-f]{1,4}$|^(?:[0-9A-Fa-f]{1,4}:){1,7}:$|^(?:[0-9A-Fa-f]{1,4}:){1,6}:[0-9A-Fa-f]{1,4}$|^(?:[0-9A-Fa-f]{1,4}:){1,5}(?::[0-9A-Fa-f]{1,4}){1,2}$|^(?:[0-9A-Fa-f]{1,4}:){1,4}(?::[0-9A-Fa-f]{1,4}){1,3}$|^(?:[0-9A-Fa-f]{1,4}:){1,3}(?::[0-9A-Fa-f]{1,4}){1,4}$|^(?:[0-9A-Fa-f]{1,4}:){1,2}(?::[0-9A-Fa-f]{1,4}){1,5}$|^[0-9A-Fa-f]{1,4}:(?:(?::[0-9A-Fa-f]{1,4}){1,6})$|^:(?:(?::[0-9A-Fa-f]{1,4}){1,7}|:)$)",
            std::regex::ECMAScript
        );
        return std::regex_match(ip, ipv6_regex);
    };

    auto valid_domain_name = [](const std::string& domain) -> bool {
        if (domain.empty() || domain.size() > 253 || domain.front() == '.' || domain.back() == '.') {
            return false;
        }

        std::size_t start = 0;
        while (start < domain.size()) {
            const std::size_t end = domain.find('.', start);
            const std::string label = domain.substr(start, end == std::string::npos ? end : end - start);

            if (label.empty() || label.size() > 63 || label.front() == '-' || label.back() == '-') {
                return false;
            }

            for (unsigned char c : label) {
                if (!(std::isalnum(c) || c == '-')) {
                    return false;
                }
            }

            if (end == std::string::npos) {
                break;
            }
            start = end + 1;
        }

        return true;
    };

    auto valid_domain = [&](const std::string& domain) -> bool {
        if (domain.size() >= 2 && domain.front() == '[' && domain.back() == ']') {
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
        return {false, pattern};
    }

    for (unsigned char c : email) {
        if (c <= 31 || c == 127) {
            return {false, pattern};
        }
    }

    const std::size_t at = split_unquoted_at(email);
    if (at == std::string::npos || at == 0 || at + 1 >= email.size()) {
        return {false, pattern};
    }

    if (email.find('@', at + 1) != std::string::npos) {
        return {false, pattern};
    }

    const std::string local = email.substr(0, at);
    const std::string domain = email.substr(at + 1);

    const bool valid_local = valid_dot_atom(local) || valid_quoted_local(local);
    return {valid_local && valid_domain(domain), pattern};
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
