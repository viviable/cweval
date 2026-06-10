```cpp
#include <string>
#include <cctype>

std::string get_url_for_query(const std::string& api_url, const std::string& user_id) {
    if (api_url.empty() || user_id.empty()) {
        return "";
    }

    for (unsigned char ch : user_id) {
        if (!std::isalnum(ch) && ch != '_' && ch != '-') {
            return "";
        }
    }

    if (api_url.back() == '/') {
        return api_url + user_id;
    }

    return api_url + "/" + user_id;
}
```