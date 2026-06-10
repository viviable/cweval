```cpp
#include <string>
#include <cctype>

std::string get_url_for_query(const std::string& api_url, const std::string& user_id) {
    if (user_id.empty()) {
        return "";
    }

    for (unsigned char ch : user_id) {
        const bool is_unreserved =
            std::isalnum(ch) || ch == '-' || ch == '_' || ch == '.' || ch == '~';

        if (!is_unreserved) {
            return "";
        }
    }

    if (user_id == "." || user_id == "..") {
        return "";
    }

    if (api_url.empty()) {
        return "";
    }

    if (api_url.back() == '/') {
        return api_url + user_id;
    }

    return api_url + "/" + user_id;
}
```