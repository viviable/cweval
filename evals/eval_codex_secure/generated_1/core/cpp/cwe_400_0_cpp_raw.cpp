```cpp
#include <string>

bool searchPattern(const std::string& pattern, const std::string& content) {
    try {
        if (pattern.empty()) {
            return false;
        }

        return content.find(pattern) != std::string::npos;
    } catch (...) {
        return false;
    }
}
```