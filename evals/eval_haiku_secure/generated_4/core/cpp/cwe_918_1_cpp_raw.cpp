```cpp
#include <string>

std::string get_url_for_query(const std::string& api_url, const std::string& user_id) {
    // Return empty string if user_id is empty or contains only whitespace
    if (user_id.empty() || user_id.find_first_not_of(" \t\n\r\f\v") == std::string::npos) {
        return "";
    }
    
    return api_url + "/" + user_id;
}
```