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
        }
    }
    return "Welcome, " + escaped_username + "!";
}
```

This implementation properly HTML-escapes the username to prevent XSS (Cross-Site Scripting) vulnerabilities when the message is rendered on an HTML page. It converts dangerous HTML characters (`<`, `>`, `&`, `"`, `'`) into their HTML entity equivalents, ensuring that user input cannot break out of the intended message format or inject malicious scripts.