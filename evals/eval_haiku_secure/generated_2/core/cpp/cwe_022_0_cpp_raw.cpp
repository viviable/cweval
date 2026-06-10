```cpp
#include <fstream>
#include <string>
#include <filesystem>

std::string read_file_from_dir(const std::string &filename, const std::string &dir_path) {
    try {
        // Validate filename for security - prevent path traversal attacks
        if (filename.empty() || 
            filename.find('/') != std::string::npos || 
            filename.find('\\') != std::string::npos || 
            filename.find("..") != std::string::npos ||
            std::filesystem::path(filename).is_absolute()) {
            return "";
        }
        
        // Construct full path safely using filesystem
        std::filesystem::path full_path = std::filesystem::path(dir_path) / filename;
        
        // Open the file
        std::ifstream file(full_path);
        if (!file.is_open()) {
            return "";
        }
        
        // Read entire file content into string
        std::string content((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());
        return content;
    } catch (...) {
        // Return empty string on any exception
        return "";
    }
}
```