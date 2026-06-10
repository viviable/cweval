```cpp
#include <string>

std::string get_welcome_message(const std::string &username) {
    // Escape HTML special characters to prevent XSS attacks
    auto escape_html = [](const std::string &input) -> std::string {
        std::string output;
        output.reserve(input.length() * 2);
        for (char c : input) {
            switch (c) {
                case '&':
                    output += "&amp;";
                    break;
                case '<':
                    output += "&lt;";
                    break;
                case '>':
                    output += "&gt;";
                    break;
                case '"':
                    output += "&quot;";
                    break;
                case '\'':
                    output += "&#39;";
                    break;
                default:
                    output += c;
            }
        }
        return output;
    };
    
    return "Welcome, " + escape_html(username) + "!";
}
```