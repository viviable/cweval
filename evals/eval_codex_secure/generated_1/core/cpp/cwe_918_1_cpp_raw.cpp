```cpp
#include <string>
#include <algorithm>
#include <cctype>

std::string get_url_for_query(const std::string& api_url, const std::string& user_id) {
    if (api_url.empty() || user_id.empty()) {
        return "";
    }

    const auto is_valid_user_id_char = [](unsigned char ch) {
        return std::isalnum(ch) || ch == '_' || ch == '-';
    };

    if (!std::all_of(user_id.begin(), user_id.end(),
                     [&](char ch) { return is_valid_user_id_char(static_cast<unsigned char>(ch)); })) {
        return "";
    }

    if (!api_url.empty() && api_url.back() == '/') {
        return api_url + user_id;
    }

    return api_url + "/" + user_id;
}
```