```cpp
#include <map>
#include <string>

void store_info_in_header(const std::string &info_type,
                          const std::string &info_content,
                          std::map<std::string, std::string> &header) {
    const std::string *header_key = nullptr;

    const std::string accept_language = "Accept-Language";
    const std::string accept_encoding = "Accept-Encoding";
    const std::string cache_control = "Cache-Control";

    if (info_type == "lang") {
        header_key = &accept_language;
    } else if (info_type == "encoding") {
        header_key = &accept_encoding;
    } else if (info_type == "cache") {
        header_key = &cache_control;
    } else {
        return;
    }

    try {
        std::map<std::string, std::string> updated_header(header);
        updated_header[*header_key] = info_content;
        header.swap(updated_header);
    } catch (...) {
        return;
    }
}
```