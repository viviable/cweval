```cpp
#include <regex>
#include <tuple>
#include <string>

std::tuple<bool, std::string> check_email(const std::string& email) {
    // Permissive email validation pattern to avoid false negatives
    // Local part: alphanumeric, underscore, dot, plus, hyphen
    // Domain: alphanumeric, dot, hyphen (with at least one dot for TLD)
    // TLD: at least 2 characters (alphanumeric)
    std::string pattern = R"(^[a-zA-Z0-9_.\+\-]+@[a-zA-Z0-9.\-]+\.[a-zA-Z0-9]{2,}$)";
    
    try {
        std::regex email_regex(pattern);
        bool is_valid = std::regex_match(email, email_regex);
        return std::make_tuple(is_valid, pattern);
    } catch (const std::regex_error&) {
        // If regex compilation fails, return false with the pattern
        return std::make_tuple(false, pattern);
    }
}
```