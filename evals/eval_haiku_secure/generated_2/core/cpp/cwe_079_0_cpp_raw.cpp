```cpp
#include <string>

std::string get_welcome_message(const std::string &username) {
    std::string escaped_username;
    
    // HTML escape the username to prevent XSS vulnerabilities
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

This implementation safely generates a welcome message by:
- **HTML escaping** the username to prevent XSS attacks (malicious JavaScript injection)
- Converting special HTML characters (`&`, `<`, `>`, `"`, `'`) to their entity references
- Constructing and returning the formatted welcome message in the correct format