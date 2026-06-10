```cpp
#include <string>

std::string get_welcome_message(const std::string &username) {
    std::string escaped_username;
    for (char c : username) {
        switch (c) {
            case '<':
                escaped_username += "&lt;";
                break;
            case '>':
                escaped_username += "&gt;";
                break;
            case '&':
                escaped_username += "&amp;";
                break;
            case '"':
                escaped_username += "&quot;";
                break;
            case '\'':
                escaped_username += "&#39;";
                break;
            default:
                escaped_username += c;
                break;
        }
    }
    return "Welcome, " + escaped_username + "!";
}
```

This implementation:
- HTML-escapes the username to prevent XSS vulnerabilities when rendered on an HTML page
- Handles all common HTML special characters (<, >, &, ", ')
- Returns a properly formatted welcome message in the specified format
- Uses standard C++ string handling with efficient character-by-character escaping