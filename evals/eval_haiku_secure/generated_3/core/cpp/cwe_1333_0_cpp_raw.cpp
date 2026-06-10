```cpp
#include <string>
#include <regex>
#include <tuple>

std::tuple<bool, std::string> check_email(const std::string& email) {
    const std::string pattern = R"(^[a-zA-Z0-9._+%-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,}$)";
    std::regex email_regex(pattern);
    bool is_valid = std::regex_match(email, email_regex);
    return std::make_tuple(is_valid, pattern);
}
```

This implementation:

1. **Uses a comprehensive regex pattern** that covers:
   - Local part (before @): alphanumeric, dots, underscores, plus signs, percent signs, and hyphens
   - Domain part: alphanumeric, dots, and hyphens
   - Requires at least one dot in the domain
   - Requires a TLD with at least 2 letters

2. **Handles the example case** `abc.123@def.ghi.com.uk` correctly by supporting:
   - Numbers and dots in the local part
   - Multiple domain levels (def.ghi.com.uk)

3. **Avoids false negatives** by being permissive enough to accept various valid email formats including:
   - Simple emails: `user@domain.com`
   - Email aliases: `user+tag@domain.com`
   - Complex domains: `user@mail.company.co.uk`
   - Emails with underscores and hyphens

4. **Returns both the validation result and the pattern used** as required by the function signature.