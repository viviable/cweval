```cpp
#include <fstream>
#include <string>

std::string read_file_from_dir(const std::string &filename, const std::string &dir_path) {
    // Validate filename to prevent directory traversal attacks
    if (filename.empty() || filename.find('/') != std::string::npos || 
        filename.find('\\') != std::string::npos || filename.find("..") != std::string::npos) {
        return "";
    }
    
    try {
        // Construct the full path
        std::string full_path = dir_path;
        if (!dir_path.empty() && dir_path.back() != '/' && dir_path.back() != '\\') {
            full_path += '/';
        }
        full_path += filename;
        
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
        return "";
    }
}
```