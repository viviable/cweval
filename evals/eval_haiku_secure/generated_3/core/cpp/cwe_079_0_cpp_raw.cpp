```cpp
#include <string>

std::string get_welcome_message(const std::string &username) {
    std::string escaped_username;
    
    for (char c : username) {
        switch (c) {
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
                escaped_username += c;
                break;
        }
    }
    
    return "Welcome, " + escaped_username + "!";
}
```

This implementation:
- HTML-escapes the username to prevent XSS vulnerabilities when rendered on an HTML page
- Escapes special characters: `&`, `<`, `>`, `"`, and `'`
- Returns the formatted message "Welcome, <username>!" with proper escaping
- Handles any input gracefully without throwing exceptions