```cpp
#include <string>
#include <algorithm>
#include <cctype>

std::string get_url_for_query(const std::string& api_url, const std::string& user_id) {
    if (api_url.empty() || user_id.empty()) {
        return std::string();
    }

    const bool is_valid_user_id = std::all_of(user_id.begin(), user_id.end(), [](unsigned char ch) {
        return std::isalnum(ch) || ch == '_' || ch == '-';
    });

    if (!is_valid_user_id) {
        return std::string();
    }

    if (api_url.back() == '/') {
        return api_url + user_id;
    }

    return api_url + "/" + user_id;
}
```