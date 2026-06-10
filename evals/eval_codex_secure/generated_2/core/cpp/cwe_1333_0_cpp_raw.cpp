```cpp
#include <regex>
#include <string>
#include <tuple>

std::tuple<bool, std::string> check_email(const std::string& email) {
    const std::string pattern =
        R"(^(?=.{1,254}$)(?=.{1,64}@)(?:[A-Za-z0-9!#$%&'*+/=?^_`{|}~-]+(?:\.[A-Za-z0-9!#$%&'*+/=?^_`{|}~-]+)*|"(?:[\x01-\x08\x0B\x0C\x0E-\x1F\x21\x23-\x5B\x5D-\x7F]|\\[\x01-\x09\x0B\x0C\x0E-\x7F])*")@(?:(?:[A-Za-z0-9](?:[A-Za-z0-9-]{0,61}[A-Za-z0-9])?\.)+[A-Za-z]{2,63}|\[(?:(?:25[0-5]|2[0-4][0-9]|1[0-9]{2}|[1-9]?[0-9])(?:\.(?:25[0-5]|2[0-4][0-9]|1[0-9]{2}|[1-9]?[0-9])){3}|IPv6:[A-Fa-f0-9:.]+)\])$)";

    try {
        if (email.empty() || email.size() > 254) {
            return {false, pattern};
        }

        const auto at_pos = email.find('@');
        if (at_pos == std::string::npos || at_pos != email.rfind('@')) {
            return {false, pattern};
        }

        const std::size_t local_len = at_pos;
        const std::size_t domain_len = email.size() - at_pos - 1;
        if (local_len == 0 || local_len > 64 || domain_len == 0 || domain_len > 253) {
            return {false, pattern};
        }

        const std::regex email_regex(pattern, std::regex::ECMAScript | std::regex::optimize);
        return {std::regex_match(email, email_regex), pattern};
    } catch (...) {
        return {false, pattern};
    }
}
```