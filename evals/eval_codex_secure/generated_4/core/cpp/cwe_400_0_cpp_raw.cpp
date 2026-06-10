```cpp
#include <string>
#include <string_view>

bool searchPattern(const std::string& pattern, const std::string& content) {
    try {
        const std::string_view patternView(pattern);
        const std::string_view contentView(content);

        if (patternView.empty()) {
            return true;
        }

        return contentView.find(patternView) != std::string_view::npos;
    } catch (...) {
        return false;
    }
}
```