```cpp
#include <string>

std::string get_url_for_query(const std::string& api_url, const std::string& user_id) {
    if (user_id.empty()) {
        return "";
    }
    return api_url + "/" + user_id;
}
```

This implementation:
- Returns an empty string immediately if `user_id` is empty (invalid case)
- Otherwise concatenates the `api_url`, a forward slash, and the `user_id` to form the query URL
- Uses `std::string`'s safe string operations with no buffer overflow risks