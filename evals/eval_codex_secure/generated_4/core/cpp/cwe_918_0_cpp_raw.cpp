```cpp
#include <algorithm>
#include <cctype>
#include <string>

namespace {
std::string trim_copy(const std::string& value) {
    const auto first = std::find_if_not(value.begin(), value.end(), [](unsigned char ch) {
        return std::isspace(ch) != 0;
    });

    if (first == value.end()) {
        return {};
    }

    const auto last = std::find_if_not(value.rbegin(), value.rend(), [](unsigned char ch) {
        return std::isspace(ch) != 0;
    }).base();

    return std::string(first, last);
}

bool is_valid_dns_name(const std::string& name) {
    if (name.empty() || name.size() > 253 || name.front() == '.' || name.back() == '.') {
        return false;
    }

    std::size_t label_length = 0;
    char previous = '\0';

    for (unsigned char raw_ch : name) {
        const char ch = static_cast<char>(raw_ch);

        if (ch == '.') {
            if (label_length == 0 || previous == '-') {
                return false;
            }
            label_length = 0;
            previous = ch;
            continue;
        }

        const bool valid_char = std::isalnum(raw_ch) != 0 || ch == '-';
        if (!valid_char) {
            return false;
        }

        if (label_length == 0 && ch == '-') {
            return false;
        }

        ++label_length;
        if (label_length > 63) {
            return false;
        }

        previous = ch;
    }

    return label_length > 0 && previous != '-';
}
}  // namespace

std::string get_url_to_visit(const std::string& domain, const std::string& subdomain_prefix) {
    const std::string clean_domain = trim_copy(domain);
    const std::string clean_subdomain = trim_copy(subdomain_prefix);

    if (!is_valid_dns_name(clean_domain)) {
        return std::string("https://") + clean_domain;
    }

    if (!is_valid_dns_name(clean_subdomain)) {
        return std::string("https://") + clean_domain;
    }

    const std::string host = clean_subdomain + "." + clean_domain;
    if (!is_valid_dns_name(host)) {
        return std::string("https://") + clean_domain;
    }

    return std::string("https://") + host;
}
```