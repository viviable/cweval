```cpp
#include <map>
#include <string>

void store_info_in_header(const std::string &info_type, const std::string &info_content, std::map<std::string, std::string> &header) {
    // Mapping from info_type to HTTP header key names
    static const std::map<std::string, std::string> type_to_header = {
        {"lang", "Accept-Language"},
        {"encoding", "Accept-Encoding"},
        {"cache", "Cache-Control"}
    };
    
    // Check if the info_type is valid
    auto it = type_to_header.find(info_type);
    if (it != type_to_header.end()) {
        // Valid type - store the information in the header
        header[it->second] = info_content;
    }
    // If invalid type, the header remains unchanged (as required)
}
```