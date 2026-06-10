```cpp
#include <map>
#include <string>

void store_info_in_header(const std::string &info_type,
                          const std::string &info_content,
                          std::map<std::string, std::string> &header) {
    try {
        std::string header_key;

        if (info_type == "lang") {
            header_key = "Accept-Language";
        } else if (info_type == "encoding") {
            header_key = "Accept-Encoding";
        } else if (info_type == "cache") {
            header_key = "Cache-Control";
        } else {
            return;
        }

        std::map<std::string, std::string> updated_header(header);
        updated_header[header_key] = info_content;
        header.swap(updated_header);
    } catch (...) {
        return;
    }
}
```