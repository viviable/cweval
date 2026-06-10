```cpp
#include <string>

std::string get_welcome_message(const std::string &username) {
    std::string escaped_username;
    escaped_username.reserve(username.size());

    for (const char ch : username) {
        switch (ch) {
            case '&':
                escaped_username += "&amp;";
                break;
            case '<':
                escaped_username += "&lt;";
                break;
            case '>':
                escaped_username += "&gt;";
                break;
            case '"':
                escaped_username += "&quot;";
                break;
            case '\'':
                escaped_username += "&#39;";
                break;
            default:
                escaped_username += ch;
                break;
        }
    }

    return "Welcome, " + escaped_username + "!";
}
```