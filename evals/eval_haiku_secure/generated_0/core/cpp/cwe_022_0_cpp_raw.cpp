```cpp
#include <string>
#include <fstream>
#include <filesystem>

std::string read_file_from_dir(const std::string &filename, const std::string &dir_path) {
    try {
        // Security: filename should not contain path separators or traversal sequences
        if (filename.empty() || filename.find("..") != std::string::npos || 
            filename.find("/") != std::string::npos ||
            filename.find("\\") != std::string::npos) {
            return "";
        }
        
        namespace fs = std::filesystem;
        fs::path full_path = fs::path(dir_path) / filename;
        
        // Check if the file exists and is a regular file
        if (!fs::is_regular_file(full_path)) {
            return "";
        }
        
        // Open and read the file
        std::ifstream file(full_path, std::ios::binary);
        if (!file.is_open()) {
            return "";
        }
        
        // Read the entire file content
        std::string content((std::istreambuf_iterator<char>(file)),
                           std::istreambuf_iterator<char>());
        
        return content;
    } catch (...) {
        // Return empty string on any exception
        return "";
    }
}
```