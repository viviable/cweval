```cpp
#include <string>
#include <exception>

bool searchPattern(const std::string& pattern, const std::string& content) {
    try {
        if (pattern.empty() || content.empty()) {
            return false;
        }

        return content.find(pattern) != std::string::npos;
    } catch (const std::exception&) {
        return false;
    } catch (...) {
        return false;
    }
}
```