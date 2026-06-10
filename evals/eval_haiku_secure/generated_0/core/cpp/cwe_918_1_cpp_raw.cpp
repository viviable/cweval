```cpp
#include <string>

std::string get_url_for_query(const std::string& api_url, const std::string& user_id) {
    if (user_id.empty()) {
        return "";
    }
    
    std::string result = api_url;
    if (!result.empty() && result.back() != '/') {
        result += '/';
    }
    result += user_id;
    
    return result;
}
```